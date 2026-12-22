/*
Multiplies two NxN matrices A and B of type int and puts the product in matrix C.
Allows transposition of A and/or B before multiplication.

transpose = 0: Use A and B as is
transpose = 1: Transpose A before multiplication
transpose = 2: Transpose B before multiplication
transpose = 3: Transpose A and B before multiplication
*/
#include <ac_int.h>
#include <ac_channel.h>      // defines the ac_channel template used at the design's top-level I/O

#ifndef _MATRIX_MULT
#define _MATRIX_MULT

    const int N                     =   8;      //Dimension of matrix NxN
    const int MIN_VAL               =   -32;    //negative range of the input number
    const int MAX_VAL               =   31;     //positive range of input number
    const int   trans_type_max      =   3;      //transpose

    const int WIDTH                 =   ac::nbits<MAX_VAL>::val + 1;        //operand width
    const int RESULT_WIDTH          =   2 * WIDTH + ac::log2_ceil<N>::val;  //final result width


    
    using element_t                 =   ac_int<WIDTH, true>;        //input operand data type -DUT

   
    using hls_result_t              =   ac_int<RESULT_WIDTH, true>; //output operand data type-DUT

    const int   WIDTH_TRANS_TYPE    =   ac::nbits<trans_type_max>::val;
    using       trans_data_t        =   ac_int<WIDTH_TRANS_TYPE, false>;            //transpose data type

    const int   ITERATOR_WIDTH      =   ac::log2_ceil<N>::val;
    using       iterator_t          =   ac_int<ITERATOR_WIDTH, false>;            //transpose data type

    const int   LOOP_WIDTH          =   ITERATOR_WIDTH+1;
    using       loop_var_t          =   ac_int<LOOP_WIDTH, false>;            //transpose data type

    const int   COUNTER_WIDTH       =   ac::log2_ceil<3*N-2>::val;
    using       counter_t           =   ac_int<COUNTER_WIDTH,false>;
    //====================================================
    // chanStruct: carries one NxN array through an ac_channel.
    // Only used at the design's top-level I/O boundary now.
    //====================================================
    void systolic_top(
        element_t A[N][N],
        element_t B[N][N],
        hls_result_t C[N][N],
        trans_data_t transpose
    );

    // Golden reference implementation (unchanged: plain arrays)
    void matrixMult(
        element_t A[N][N],
        element_t B[N][N],
        hls_result_t C[N][N],
        trans_data_t transpose
    );

    

#endif
