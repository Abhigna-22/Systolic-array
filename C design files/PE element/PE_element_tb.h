#include "matrix_mult.h"// also pulls in matrix_mult.h
#include "PE_top.h"
// TODO: Include some IO library to print into file
#include <iostream>
#include <fstream>
#include <ac_assert.h>
#include <cstdlib>
#include <climits>
#include <iomanip>
// This library must be included to use the macros below
#include "mc_scverify.h"

// ---- reference model: plain wide types, independent of the DUT ----
struct Expected {
    long long acc  = 0;        // expected accumulator
    int       prev_row = 0;    // what dout_row should show next
    int       prev_col = 0;    // what dout_col should show next

    // golden ref model
    long long golden_PE(int a,int b, int read, int rst,  int &a_out, int &b_out){
    if(rst) {
        acc=0;
        prev_col=0;
        prev_row=0;
    }

    acc+=a*b;
    
    a_out=prev_row;
    prev_row=a;

    b_out=prev_col;
    prev_col=b;

    if(read) return(acc);
    else return(0);
}
    
};

static int res_errors = 0;
static int row_errors=0;
static int col_errors=0;


// One clock cycle: drive inputs, call the PE, compare against the reference
// One clock cycle: drive inputs, call the PE, compare against the reference
void cycle(Expected &ref, int a, int b, int read, int rst)
{
    static int cyc = 0;                    // cycle counter, kept between calls
    static const bool VERBOSE = true;      // false = print only failing cycles

    int a_out, b_out;
    hls_result_t res;
    element_t out_row, out_col;

    // reference first, then the DUT (same inputs)
    long long result_g = ref.golden_PE(a, b, read, rst, a_out, b_out);
    PE_top(a, b, read, rst, res, out_row, out_col);

    // compare
    bool res_ok = (result_g == res.to_int64());
    bool row_ok = (a_out    == out_row.to_int());
    bool col_ok = (b_out    == out_col.to_int());
    bool ok = res_ok && row_ok && col_ok;

    if (!res_ok) res_errors++;
    if (!row_ok) row_errors++;
    if (!col_ok) col_errors++;

    // header, once
    if (cyc == 0 && VERBOSE)
    std::cout << std::setw(3) << "cyc" << " | "
              << std::setw(4) << "a" << " " << std::setw(4) << "b" << " "
              << std::setw(2) << "rd" << " " << std::setw(3) << "rst" << " | "
              << std::setw(13) << "res exp/dut" << " | "
              << std::setw(9)  << "row e/d"     << " | "
              << std::setw(9)  << "col e/d"     << " | ok?\n";


    // one line per cycle
    if (VERBOSE || !ok) {
        std::cout << std::setw(3) << cyc << " | "
                  << std::setw(4) << a << " " << std::setw(4) << b << " "
                  << std::setw(2) << read << " " << std::setw(3) << rst << " | "
                  << std::setw(6) << result_g << "/" << std::setw(6) << res.to_int64() << " | "
                  << std::setw(4) << a_out << "/" << std::setw(4) << out_row.to_int() << " | "
                  << std::setw(4) << b_out << "/" << std::setw(4) << out_col.to_int() << " | "
                  << (ok ? "ok" : "FAIL") << "\n";
    }
    cyc++;
}


int main() {
    // Proc_ele<element_t> dut;
    Expected ref;
    
    // Test 1: reset to known state
    //   TODO: one cycle with rst=1, then check outputs are 0
    cycle(ref, 0,0,0, 1);
    // Test 2: accumulation, at most N nonzero products, then read
    //   TODO
    cycle(ref, 1,1,1, 0); 
    cycle(ref, 2,2,1, 0);
    cycle(ref, 3,3,1, 0);
    cycle(ref, 4,4,1, 0);
    cycle(ref, 5,5,1, 0);
    
    // testingif the output row and col values are correct
    cycle(ref, 5,1,1, 0); 
    cycle(ref, 4,2,1, 0);
    cycle(ref, 1,3,1, 0);
    cycle(ref, 3,4,1, 0);
    cycle(ref, 2,5,1, 0);

    // Test 3: delays, a few different operand values in a row (your case 9)
    //   TODO

    // Test 4: read_ctrl gating, result must be 0 when read_ctrl=0
    //   TODO

    // Test 5: signed corner cases, min*min, max*min, N times (worst-case width)
    //   TODO

    // Test 6: reset after accumulating, clears acc and operand registers
    //   TODO

    std::cout << (res_errors ? "FAILED: " : "PASSED, res_errors = ") << res_errors << "\n";
    std::cout << (row_errors ? "FAILED: " : "PASSED, row_errors = ") << row_errors << "\n";
    std::cout << (col_errors ? "FAILED: " : "PASSED, col_errors = ") << col_errors << "\n";

    CCS_RETURN((res_errors+row_errors+col_errors) != 0);
}
