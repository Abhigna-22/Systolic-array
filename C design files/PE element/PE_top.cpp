#include "PE_class.h"
#include "matrix_mult.h"
#include "PE_top.h"
#pragma hls_design top
void PE_top(element_t a, element_t b,ac_int<1,false>  read, ac_int<1,false> acc_rst,
            hls_result_t &res, element_t &out_row, element_t &out_col){

static Proc_ele<element_t> PE_ELEMENT;
PE_ELEMENT.PE(a, b, read, acc_rst, res, out_row, out_col);

}
