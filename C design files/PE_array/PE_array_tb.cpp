#include "matrix_mult.h"
#include "data_feeder.h"
#include "PE_array_top.h"
#include <iostream>
#include <iomanip>
#include "mc_scverify.h"

// print any N x N matrix of ac_int values (T = element_t or hls_result_t)
template<typename T>
void print_matrix(const char *title, T M[N][N])
{
    std::cout << title << ":\n";
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++)
            std::cout << std::setw(7) << M[i][j].to_int();
        std::cout << "\n";
    }
    std::cout << "\n";
}

CCS_MAIN(int argc, char **argv)
{
    element_t    A[N][N], B[N][N];
    element_t    A_in[N], B_in[N];
    hls_result_t result[N][N];
    long long    C[N][N];                       // reference product, wide type

    // inputs: small nonzero values with different A and B
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++) {
            A[i][j] = (i*N + j) % 31 + 1;
            B[i][j] = ((i + 2*j) % 7) + 1;      // different from A, so a mix-up shows
        }

    // run one full multiplication: 3N-2 cycles
    for (int t = 0; t <= 3*N-3; t++) {
        ac_int<1,false> acc_rst   = (t == 0);
        ac_int<1,false> read_ctrl = (t == 3*N-3);

        data_feeder<N,element_t>(A,B,t,A_in,B_in);
        CCS_DESIGN(PE_array_top)(A_in, B_in, read_ctrl, acc_rst, result);
    }

    // reference: plain triple loop
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++) {
            C[i][j] = 0;
            for (int k = 0; k < N; k++) C[i][j] += (long long)A[i][k].to_int() * B[k][j].to_int();
        }

    print_matrix<element_t>("Matrix A", A);
    print_matrix<element_t>("Matrix B", B);
    print_matrix<hls_result_t>("Array result", result);

    std::cout << "Reference product:\n";
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) std::cout << std::setw(7) << C[i][j];
        std::cout << "\n";
    }

    CCS_RETURN(0);
}