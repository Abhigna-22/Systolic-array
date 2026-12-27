#ifndef __DATA_FEEDER_H__
#define __DATA_FEEDER_H__


#include "matrix_mult.h"
// Feeder: decides what enters the array's edges in cycle t

template<int N, typename element_t>
void data_feeder(/* inputs: the matrices A, B and the cycle t */
                    element_t A[N][N], element_t B[N][N], counter_t t,
                    // output
                    element_t A_in[N], element_t B_in[N] )
                    
{
    int k=0;
    #pragma hls_unroll
    for (int i = 0; i < N; i++) //org
    //for (int i = N; i >=0; i--)
    {
        // TODO: k = ?
        k=t-i;  //i=0, t=0-> k=0
        // TODO: if k is in the valid range -> A_in[i] = ... else 0
        if(k>=0 && k<N) {   
            A_in[i]=A[i][k];    //A[0][0]=1 WORKS
            B_in[i]=B[k][i]; }  //B[0][0]=1 BUT BIN[0] IS 0
        else {
            A_in[i]=0;
            B_in[i]=0;
        }
        
    }
}
#endif
