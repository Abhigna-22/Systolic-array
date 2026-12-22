#include "PE_class.h"          // also pulls in matrix_mult.h
#include <iostream>

// ---- reference model: plain wide types, independent of the DUT ----
struct Expected {
    long long acc  = 0;        // expected accumulator
    int       prev_row = 0;    // what dout_row should show next
    int       prev_col = 0;    // what dout_col should show next
};

static int errors = 0;

// One clock cycle: drive inputs, call the PE, compare against the reference
void cycle(Proc_ele<element_t> &dut, Expected &ref,
           int a, int b, int read, int rst)
{
    hls_result_t res;
    element_t    out_row, out_col;

    // TODO 1: update 'ref' BEFORE comparing, in the same order the PE does it.
    //         Think about: reset, delay outputs, MAC, read.

    dut.PE(a, b, read, rst, res, out_row, out_col);

    // TODO 2: compare res, out_row, out_col with the reference.
    //         Count mismatches in 'errors' and print which cycle and value.
}

int main() {
    Proc_ele<element_t> dut;
    Expected ref;

    // Test 1: reset to known state
    //   TODO: one cycle with rst=1, then check outputs are 0

    // Test 2: accumulation, at most N nonzero products, then read
    //   TODO

    // Test 3: delays, a few different operand values in a row (your case 9)
    //   TODO

    // Test 4: read_ctrl gating, result must be 0 when read_ctrl=0
    //   TODO

    // Test 5: signed corner cases, min*min, max*min, N times (worst-case width)
    //   TODO

    // Test 6: reset after accumulating, clears acc and operand registers
    //   TODO

    std::cout << (errors ? "FAILED: " : "PASSED, errors = ") << errors << "\n";
    CCS_RETURN(errors != 0);
}
