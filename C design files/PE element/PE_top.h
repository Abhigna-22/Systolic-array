#ifndef __PE_TOP_H__
#define __PE_TOP_H__
#include "matrix_mult.h"
void PE_top(element_t a, element_t b, ac_int<1,false> read, ac_int<1,false> acc_rst,
            hls_result_t &res, element_t &out_row, element_t &out_col);
#endif
