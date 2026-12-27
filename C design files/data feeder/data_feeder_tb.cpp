#include "matrix_mult.h"      // types (element_t, hls_result_t), constants (N, WIDTH)
#include "data_feeder_top.h"           // declaration of the design under test: 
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

    // one line per cycle
    for (int t = 0; t <= 3*N-3; t++) {
        data_feeder_top(A, B, t, A_in, B_in);

        std::cout << std::setw(2) << t << " |       ";
        for (int i = 0; i < N; i++) std::cout << std::setw(4) << A_in[i].to_int();
        std::cout << " |       ";
        for (int i = 0; i < N; i++) std::cout << std::setw(4) << B_in[i].to_int();
        std::cout << "\n";
    }
}

