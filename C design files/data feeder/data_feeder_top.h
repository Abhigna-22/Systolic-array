#ifndef __DATA_FEEDER_TOP_H__
#define __DATA_FEEDER_TOP_H__


#include "matrix_mult.h"
void data_feeder_top(/* inputs: the matrices A, B and the cycle t */
                    element_t A[N][N], element_t B[N][N], counter_t t,
                    // output
                    element_t A_in[N], element_t B_in[N] );
#endif

