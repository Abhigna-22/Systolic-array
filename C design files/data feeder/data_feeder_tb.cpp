#include "matrix_mult.h"      // types (element_t, hls_result_t), constants (N, WIDTH)
#include "data_feeder_top.h"           // declaration of the design under test: 
// #include "data_feeder.h" 
#include <iostream>
#include <iomanip>
#include <cstdlib>
// This library must be included to use the macros below
#include "mc_scverify.h"

#include <iomanip>
void print_matrix(const char *title, element_t M[N][N])
{
    std::cout << title << ":\n";
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++)
            std::cout << std::setw(4) << M[i][j].to_int();
        std::cout << "\n";
    }
    std::cout << "\n";
}

CCS_MAIN(int argc,char **argv){
    element_t A[N][N],B[N][N];
    element_t A_in[N],B_in[N];
    // fill with values that show where each element comes from
    // (the % keeps them inside the 6-bit range for larger N)
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++) {
            A[i][j] = (i*N + j) % 31 + 1;
            B[i][j] = (i*N + j) % 31 + 1;
        }
    
    print_matrix("Matrix A", A);

    
    print_matrix("Matrix B", B);
    // header
    std::cout << " t | A_in: ";
    for (int i = 0; i < N; i++) std::cout << std::setw(4) << ("r" + std::to_string(i));
    std::cout << " | B_in: ";
    for (int i = 0; i < N; i++) std::cout << std::setw(4) << ("c" + std::to_string(i));
    std::cout << "\n";
    
    // Storage
    int seqA[N][N], seqB[N][N];     // values seen so far, per row of A / column of B
    int cntA[N] = {0}, cntB[N] = {0};
    int firstA[N], firstB[N];       // cycle of the first nonzero value
    for (int i = 0; i < N; i++) { firstA[i] = -1; firstB[i] = -1; }


    // one line per cycle
    for (int t = 0; t <= 3*N-3; t++) {
        CCS_DESIGN(data_feeder_top)(A, B, t, A_in, B_in);
        // data_feeder<N,element_t>(A,B,t,A_in,B_in);

        std::cout << std::setw(2) << t << " |       ";
        for (int i = 0; i < N; i++) std::cout << std::setw(4) << A_in[i].to_int();
        std::cout << " |       ";
        for (int i = 0; i < N; i++) std::cout << std::setw(4) << B_in[i].to_int();
        std::cout << "\n";

        // Collect the datapoints
        for (int i = 0; i < N; i++) {
            if (A_in[i] != 0) {
                if (cntA[i] == 0) firstA[i] = t;          // remember when the row started
                seqA[i][cntA[i]++] = A_in[i].to_int();
            }
            if (B_in[i] != 0) {
                if (cntB[i] == 0) firstB[i] = t;
                seqB[i][cntB[i]++] = B_in[i].to_int();
            }
        }
    }


    int errors = 0;
    for (int i = 0; i < N; i++) {
        if (cntA[i] != N || firstA[i] != i) {
            errors++; std::cout << "Error: row " << i << " of A: count/start wrong\n";
        }
        if (cntB[i] != N || firstB[i] != i) {
            errors++; std::cout << "Error: column " << i << " of B: count/start wrong\n";
        }
        for (int k = 0; k < N; k++) {
            if (seqA[i][k] != A[i][k].to_int()) { errors++; std::cout << "Error: A row " << i << " element " << k << "\n"; }
            if (seqB[i][k] != B[k][i].to_int()) { errors++; std::cout << "Error: B column " << i << " element " << k << "\n"; }
        }
    }

        if (errors == 0) std::cout << "PASSED: feeder pattern is correct\n";
        else             std::cout << "Error: FAILED with " << errors << " errors\n";

        CCS_RETURN(errors != 0);
}

