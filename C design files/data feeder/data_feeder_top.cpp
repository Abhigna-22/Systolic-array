#include "data_feeder.h"
#include "data_feeder_top.h"
#include "matrix_mult.h"

#pragma hls_design top
void data_feeder_top(/* inputs: the matrices A, B and the cycle t */
                    element_t A[N][N], element_t B[N][N], counter_t t,
                    // output
                    element_t A_in[N], element_t B_in[N] ){

                        data_feeder<N,element_t>(A,B,t,A_in,B_in);
                    }
