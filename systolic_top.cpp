#include "matrix_mult.h"
#include "PE_class.h"
#include "array_class.h"
#include <ac_assert.h>
#include <iostream>
#include "data_feeder.h"

// Top level: one call = one whole matrix multiplication
void systolic_top(element_t din_A[N][N], element_t din_B[N][N], hls_result_t dout_res[N][N], trans_data_t transpose)
{
    // TODO: where does the PE_Array object live so its registers persist?
    element_t A_in[N];
    element_t B_in[N];
    // TODO: reset step (how and when?)
    ac_int<1,false> read_ctrl=0;
    ac_int<1,false> rst=0;

    // declaration of systolic array class
    PE_Array<N,element_t> systolic;
    for (counter_t t = 0; t <= 3*N-3; t++) {
        // TODO: call data_feeder for this t
        data_feeder<N,element_t>(din_A, din_B, t, A_in, B_in);

        // TODO: read_ctrl is 1 only in which cycle?
        if (t==3*N-3)   read_ctrl=1;
        else read_ctrl=0;

        if (t==0) rst=1;
        else rst=0;
        // TODO: call PE_MAT
        systolic.PE_MAT(A_in,
                        B_in, 
                        read_ctrl,
                        rst, 
                        dout_res);
    }

    // TODO: result is already in the result matrix, or do you need to copy it?
    
};
