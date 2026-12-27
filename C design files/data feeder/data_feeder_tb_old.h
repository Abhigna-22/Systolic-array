#include "matrix_mult.h"
// #include the file that defines data_feeder
#include <iostream>

int main() {
    element_t A[N][N], B[N][N];
    element_t A_in[N], B_in[N];
    int errors = 0;

    // unique, nonzero values (keep them inside the element_t range!)
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++) {
            A[i][j] = /* TODO: unique nonzero value */;
            B[i][j] = /* TODO: unique nonzero value */;
        }

    for (int t = 0; t <= 3*N-3; t++) {
        data_feeder<N, element_t>(A, B, t, A_in, B_in);

        for (int i = 0; i < N; i++) {
            // TODO 1: before row i starts (t < i): A_in[i] and B_in[i] must be 0
            // TODO 2: while active (i <= t < i+N): must equal the element
            //         at position (t - i) of row i of A / column i of B
            //         (write the expected value by hand-thinking, not by
            //          copying the feeder's formula)
            // TODO 3: after the row is done (t >= i+N): must be 0 again
        }
    }

    // TODO 4: also check the SEQUENCE: for each row i, collect the nonzero
    //         values fed over all t; they should equal row i of A in order.
    //         Same for columns of B. Also, row i's first value appears at t = i.

    std::cout << (errors ? "FAILED: " : "PASSED, errors = ") << errors << "\n";
    CCS_RETURN(errors != 0);
}
