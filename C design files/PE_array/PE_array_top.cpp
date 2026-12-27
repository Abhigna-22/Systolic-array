#include "matrix_mult.h"
#include "PE_array_top.h"

#pragma hls_design top
void PE_array_top(element_t A[N],
                element_t B[N], 
                ac_int<1,false>read_ctrl,
                ac_int<1,false> acc_rst, 
                hls_result_t result[N][N]
            ){
                 static PE_Array<N, element_t> Array;      // 1. the object, with its registers kept between calls

                Array.PE_MAT(A, B, read_ctrl, acc_rst, result);   // 2. one clock cycle of the whole array
            }