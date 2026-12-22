#include "array_class.h"        // pulls in PE_class.h and matrix_mult.h
#include <iostream>
#include <cstdlib>

// reference result: plain triple loop with a wide type
void reference(element_t A[N][N], element_t B[N][N], long long C[N][N]) {
    // TODO
}

// run one full multiplication on an existing array object
void run_once(PE_Array<N, element_t> &arr,
              element_t A[N][N], element_t B[N][N],
              hls_result_t R[N][N])
{
    element_t A_in[N], B_in[N];
    for (int t = 0; t <= 3*N-3; t++) {
        // TODO 1: fill A_in[i], B_in[i] for this t (skew rule: k = t - i)
        //         write it in your own words, as a check on the feeder

        // TODO 2: read_ctrl is 1 in which cycle? rst is 1 in which cycle?

        arr.PE_MAT(A_in, B_in, /*read_ctrl*/ 0, /*rst*/ 0, R);
    }
}

int main() {
    PE_Array<N, element_t> arr;          // ONE object, reused between runs
    element_t A[N][N], B[N][N];
    hls_result_t R[N][N];
    long long C[N][N];
    int errors = 0;

    for (int test = 0; test < 20; test++) {
        // TODO 3: fill A and B with random values in the legal range
        //         (and in some tests: all max, all min, all zero)

        reference(A, B, C);
        run_once(arr, A, B, R);

        // TODO 4: compare R[i][j] with C[i][j] for all i, j; count errors
    }

    std::cout << (errors ? "FAILED: " : "PASSED, errors = ") << errors << "\n";
    CCS_RETURN(errors != 0);
}
