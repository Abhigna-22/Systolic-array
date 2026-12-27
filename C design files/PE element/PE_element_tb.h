#include "matrix_mult.h"      // types (element_t, hls_result_t), constants (N, WIDTH)
#include "PE_top.h"           // declaration of the design under test: PE_top(...)
#include <iostream>
#include <iomanip>
#include <cstdlib>
// This library must be included to use the macros below
#include "mc_scverify.h"

// Catapult's transcript shows lines that start with "Error:" in red.
// Every output line is indented by the same width so the table stays aligned.
static const char *PAD   = "       ";   // 7 spaces = width of "Error: "
static const char *ERR   = "Error: ";

// ---- value range of the operand type, derived from the design's own WIDTH ----
static const int MIN_V = -(1 << (WIDTH - 1));      // e.g. -32 for 6 bits
static const int MAX_V =  (1 << (WIDTH - 1)) - 1;  // e.g.  31 for 6 bits

// ---- reference model: plain wide types, independent of the DUT ----
struct Expected {
    long long acc      = 0;    // expected accumulator
    int       prev_row = 0;    // what dout_row should show next
    int       prev_col = 0;    // what dout_col should show next

    // Same order of events as the PE: reset, delay outputs, MAC, read
    long long golden_PE(int a, int b, int read, int rst, int &a_out, int &b_out) {
        if (rst) {
            acc      = 0;
            prev_row = 0;
            prev_col = 0;
        }

        a_out    = prev_row;     // outputs show the previous operands
        prev_row = a;
        b_out    = prev_col;
        prev_col = b;

        acc += (long long)a * b; // multiply-accumulate with this cycle's inputs

        return read ? acc : 0;   // result is 0 unless read is asserted
    }
};

static int res_errors = 0;
static int row_errors = 0;
static int col_errors = 0;

static int  cyc     = 0;         // cycle counter, restarted for every test
static bool VERBOSE = true;      // false = print only failing cycles

// Start a new test: restart the counter, print a title and the table header
void start_test(const char *title, bool verbose = true)
{
    cyc     = 0;
    VERBOSE = verbose;
    std::cout << "\n==== " << title << " ====\n";
    if (VERBOSE) {
        std::cout << PAD
                  << std::setw(3)  << "cyc" << " | "
                  << std::setw(4)  << "a" << " " << std::setw(4) << "b" << " "
                  << std::setw(2)  << "rd" << " " << std::setw(3) << "rst" << " | "
                  << std::setw(13) << "res exp/dut" << " | "
                  << std::setw(9)  << "row e/d"     << " | "
                  << std::setw(9)  << "col e/d"     << " | ok?\n";
    }
}

// One clock cycle: drive inputs, call the PE, compare against the reference
void cycle(Expected &ref, int a, int b, int read, int rst)
{
    int           a_out, b_out;
    hls_result_t  res;
    element_t     out_row, out_col;

    // reference first, then the DUT (same inputs)
    long long result_g = ref.golden_PE(a, b, read, rst, a_out, b_out);
    CCS_DESIGN(PE_top)(a, b, read, rst, res, out_row, out_col);

    // compare
    bool res_ok = (result_g == res.to_int64());
    bool row_ok = (a_out    == out_row.to_int());
    bool col_ok = (b_out    == out_col.to_int());
    bool ok     = res_ok && row_ok && col_ok;

    if (!res_ok) res_errors++;
    if (!row_ok) row_errors++;
    if (!col_ok) col_errors++;

    // one line per cycle
    if (VERBOSE || !ok) {
        std::cout << (ok ? PAD : ERR)                 // failing lines start with "Error: "
                  << std::setw(3) << cyc << " | "
                  << std::setw(4) << a << " " << std::setw(4) << b << " "
                  << std::setw(2) << read << " " << std::setw(3) << rst << " | "
                  << std::setw(6) << result_g << "/" << std::setw(6) << res.to_int64() << " | "
                  << std::setw(4) << a_out << "/" << std::setw(4) << out_row.to_int() << " | "
                  << std::setw(4) << b_out << "/" << std::setw(4) << out_col.to_int() << " | "
                  << (ok ? "ok" : "FAIL") << "\n";
    }
    cyc++;
}

// Print one line of the final summary; a failure starts with "Error: " so it shows in red
static void summary(const char *name, int errors)
{
    if (errors) std::cout << ERR << "FAILED: " << name << " errors = " << errors << "\n";
    else        std::cout << PAD << "PASSED: " << name << " errors = 0\n";
}

CCS_MAIN(int argc, char **argv)
{
    Expected ref;
    srand(1);                    // fixed seed: the same random test every run

    // Test 1: reset to a known state (everything must be 0)
    start_test("Test 1: reset");
    cycle(ref, 0, 0, 0, 1);

    // Test 2: accumulation (a == b), at most N nonzero products, read every cycle
    start_test("Test 2: accumulation");
    cycle(ref, 0, 0, 0, 1);
    cycle(ref, 1, 1, 1, 0);
    cycle(ref, 2, 2, 1, 0);
    cycle(ref, 3, 3, 1, 0);
    cycle(ref, 4, 4, 1, 0);
    cycle(ref, 5, 5, 1, 0);

    // Test 3: different a and b, so row and column outputs can be told apart
    start_test("Test 3: row/col delays with different a and b");
    cycle(ref, 0, 0, 0, 1);
    cycle(ref,  5,  1, 1, 0);
    cycle(ref,  4,  2, 1, 0);
    cycle(ref,  1, -3, 1, 0);
    cycle(ref, -3,  4, 1, 0);
    cycle(ref,  2, -5, 1, 0);

    // Test 4: read gating, result must be 0 while read = 0
    //         (the accumulator keeps counting), then show the whole sum
    start_test("Test 4: read gating");
    cycle(ref, 0, 0, 0, 1);
    cycle(ref,  3,  4, 0, 0);
    cycle(ref, -2,  5, 0, 0);
    cycle(ref,  6, -1, 0, 0);
    cycle(ref,  1,  1, 1, 0);    // read: includes ALL earlier products

    // Test 5: reset after accumulating clears the accumulator and operand registers.
    //         The reset cycle's own product is still accumulated by the PE.
    start_test("Test 5: reset after accumulating");
    cycle(ref, 7, 7, 1, 0);      // some accumulated state first
    cycle(ref, 5, 3, 1, 1);      // reset with nonzero inputs and read
    cycle(ref, 2, 2, 1, 0);
    cycle(ref, 1, 4, 1, 0);

    // Test 6: random cycles, checked against the reference every cycle
    start_test("Test 6: random", false);       // false = print only failures
    cycle(ref, 0, 0, 0, 1);
    for (int i = 0; i < 2000; i++) {
        int a    = MIN_V + rand() % (1 << WIDTH);   // full signed range of element_t
        int b    = MIN_V + rand() % (1 << WIDTH);
        int read = (rand() % 4  == 0);              // read about 25% of the cycles
        int rst  = (rand() % 10 == 0);              // reset about 10% of the cycles
        cycle(ref, a, b, read, rst);
    }

    // Test 7: corner cases, N products in a row = the worst case for the accumulator width
    start_test("Test 7a: MIN x MIN, N times (largest positive sum)");
    cycle(ref, 0, 0, 0, 1);
    for (int i = 0; i < N; i++) cycle(ref, MIN_V, MIN_V, 1, 0);

    start_test("Test 7b: MAX x MAX, N times");
    cycle(ref, 0, 0, 0, 1);
    for (int i = 0; i < N; i++) cycle(ref, MAX_V, MAX_V, 1, 0);

    start_test("Test 7c: MAX x MIN, N times (largest negative sum)");
    cycle(ref, 0, 0, 0, 1);
    for (int i = 0; i < N; i++) cycle(ref, MAX_V, MIN_V, 1, 0);

    // ---- summary ----
    std::cout << "\n";
    summary("result", res_errors);
    summary("row   ", row_errors);
    summary("col   ", col_errors);

    CCS_RETURN((res_errors + row_errors + col_errors) != 0);
}
