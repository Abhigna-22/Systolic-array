#ifndef __PE_CLASS__
#define __PE_CLASS__
#include "matrix_mult.h"

template<typename element_t> //typename-is the datatype name and element_t is the
                                    //carrier thich assigns the type during array instantiation 
class Proc_ele{
    private:
    //registers
    hls_result_t ACC_r;
    element_t stored_row_r;
    element_t stored_col_r;
    public:
        //multiply function Doubtful is it creates two registers in the wire and PE class
    void PE(element_t       din_row, 
            element_t       din_col, 
            ac_int<1,false> read_ctrl, 
            ac_int<1,false> rst,
            hls_result_t    &result, 
            element_t       &dout_row, 
            element_t       &dout_col){
                
                
                //clear register
                if(rst) {
                    ACC_r=0;
                    stored_row_r=0;
                    stored_col_r=0;
                }

                step_delay_col(din_col, dout_col); //column delay
                step_delay_row(din_row, dout_row); //row delay

                //MAC op
                ACC_r+=din_row*din_col;

                //read element
                if(read_ctrl) result=get_result();
                else result=0;


                
            }
    //delay pass
    void step_delay_row(element_t in, element_t &out){
        out=stored_row_r;
        stored_row_r=in;
    }
    void step_delay_col(element_t in, element_t &out){
        out=stored_col_r;
        stored_col_r=in;
    }
    
    hls_result_t get_result() const{return ACC_r; } //read only view of a private memeber  
};
#endif
