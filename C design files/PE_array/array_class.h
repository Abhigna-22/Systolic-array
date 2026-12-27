#ifndef __ARRAY_CLASS__
#define __ARRAY_CLASS__

#include "matrix_mult.h"
#include "PE_class.h"

template<int N,typename element_t>
class PE_Array{
    private:
        //declaring a private Proc element
        Proc_ele<element_t> PEs[N][N];
    public:
    
    // PE(element_t din_row, element_t din_col, ac_int<1,false> read_ctrl, ac_int<1,false> acc_rst,
    //         hls_result_t &result, element_t &dout_row, element_t &dout_col)

    void PE_MAT(element_t A[N],
                element_t B[N], 
                ac_int<1,false>read_ctrl,
                ac_int<1,false> acc_rst, 
                hls_result_t result[N][N])
    {
        
        element_t wire_row[N][N+1];

        
        element_t wire_col[N+1][N];

        #pragma hls_unroll
        //Assigning the input ports to PE array
        WIRES:for (int j=0;j<N;j++){     
                wire_row[j][0]=A[j];
                wire_col[0][j]=B[j];
        }
       

        // sitching all the PE elements together using wires
        #pragma hls_unroll
        for(int i=0;i<N;i++){           // row 
            #pragma hls_unroll
            for (int j=0;j<N;j++){      // col
                // PE calls
                    PEs[i][j].PE(
                                //Input
                                wire_row[i][j],        // din_row
                                wire_col[i][j],        // din_col
                                read_ctrl,             // read_ctrl 
                                acc_rst,                   // acc_rst

                                //output
                                result[i][j],           // result 
                                wire_row[i][j+1],       // dout_row 
                                wire_col[i+1][j]        // dout_col
                            ); 
                    
            }
        }
    }
};   
#endif
