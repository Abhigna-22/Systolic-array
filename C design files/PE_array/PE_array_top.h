#ifndef __PE_ARRAY_TOP_H__
#define __PE_ARRAY_TOP_H__
#include "matrix_mult.h"
#include "array_class.h"

void PE_array_top(element_t A[N],
                element_t B[N], 
                ac_int<1,false>read_ctrl,
                ac_int<1,false> acc_rst, 
                hls_result_t result[N][N]
            );
#endif