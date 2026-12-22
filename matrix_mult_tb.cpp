// TODO: Add your name and student number here
//NAME:             ABHIGNA H.G 
//STUDENT NUMBER:     154889753

// TODO: Include some IO library to print into file
#include <iostream>
#include <fstream>
#include <ac_assert.h>
#include <cstdlib>
#include <climits>
// This library must be included to use the macros below
#include "mc_scverify.h"
#include "matrix_mult.h"



//OBSERVATIONS-THIS DESIGN DOES NOT HANDLE OVERFLOW
//==============================================================================
//FUNCTIONS
//==============================================================================
    
//print the matrix
template <typename T>
    void print_matrix(
        const char* name,
        T M[N][N],
        std::ofstream& MyFile)
    {
        MyFile << name << std::endl;

        for(int i = 0; i < N; i++)
        {
            for(int j = 0; j < N; j++)
            {
                MyFile << M[i][j] << " ";
            }
            MyFile << std::endl;
        }

        MyFile << std::endl;
    }

    //VERIFY RESULT 
    bool verify_results(
        hls_result_t C_dut[N][N],
        hls_result_t C_g_r[N][N],
        int transpose,
        std::ofstream &MyFile
    )
    {
        bool error = false;

        for(int i = 0; i < N; i++) {
            for(int j = 0; j < N; j++) {

                if(C_dut[i][j] != C_g_r[i][j]) {

                    error = true;

                    std::cout
                        << "ERROR T=" << transpose
                        << " [" << i << "][" << j << "]"
                        << " DUT=" << C_dut[i][j]
                        << " GOLD=" << C_g_r[i][j]
                        << std::endl;

                    MyFile
                        << "ERROR T=" << transpose
                        << " [" << i << "][" << j << "]"
                        << " DUT=" << C_dut[i][j]
                        << " GOLD=" << C_g_r[i][j]
                        << std::endl;
                }
            }
        }

        return error;
    }
    //RUN 1 COMPLETE TEST
    bool run_test(
        element_t A[N][N],
        element_t B[N][N],
        hls_result_t C_dut[N][N],
        hls_result_t C_g_r[N][N],
        std::ofstream &MyFile,
        const char* test_name
    )
    {
        bool error = false;

        MyFile << "\n========================\n";
        MyFile << test_name << std::endl;
        MyFile << "========================\n";

        for(int transpose = 0; transpose < 4; transpose++)
        {
            std::cout
                << "\nTesting "
                << test_name
                << " transpose="
                << transpose
                << std::endl;

            CCS_DESIGN(systolic_top)(
                A,
                B,
                C_dut,
                transpose
            );

            matrixMult(
                A,
                B,
                C_g_r,
                transpose
            );
            print_matrix("INPUT A", A, MyFile);
            print_matrix("INPUT B", B, MyFile);
            print_matrix("DUT OUTPUT", C_dut, MyFile);
            print_matrix("GOLDEN OUTPUT", C_g_r, MyFile);
            
            error |= verify_results(
                C_dut,
                C_g_r,
                transpose,
                MyFile
            );
            
        }

        return error;
    }

//TEST PATTERN GENERATOR
void generate_pattern_data(
    element_t A[N][N],
    element_t B[N][N]
)
{
    for(int i = 0; i < N; i++) {
        for(int j = 0; j < N; j++) {

            A[i][j] = i + j;
            B[i][j] = i - j;
        }
    }
}

//RANDOM TEST PATTERN GENERATOR
void generate_random_data(
    element_t A[N][N],
    element_t B[N][N]
)
{
    for(int i = 0; i < N; i++) {
        for(int j = 0; j < N; j++) {

            A[i][j] = rand() % 20 - 10;
            B[i][j] = rand() % 20 - 10;
        }
    }
}

//Zero Matrix Corner Case

void generate_zero_data(
    element_t A[N][N],
    element_t B[N][N]
)
{
    for(int i = 0; i < N; i++) {
        for(int j = 0; j < N; j++) {

            A[i][j] = 0;
            B[i][j] = 0;
        }
    }
}

//Identity Matrix Corner Case I*A 

void generate_Identiry_Random_data(
    element_t A[N][N],
    element_t B[N][N]
)
{
    for(int i = 0; i < N; i++) {
        for(int j = 0; j < N; j++) {
            if (i==j){
                A[i][j] = 1;
            }
            else {
                A[i][j] = 0;
            }
            B[i][j] = rand() % 20 - 10;
        }
    }
}
//All 1's test cases
void generate_all_ones_data(
    element_t A[N][N],
    element_t B[N][N]
)
{
    for(int i=0;i<N;i++) {
        for(int j=0;j<N;j++) {

            A[i][j] = 1;
            B[i][j] = 1;
        }
    }
}

//Negative numbers test cases
void generate_negative_data(
    element_t A[N][N],
    element_t B[N][N]
)
{
    for(int i=0;i<N;i++) {
        for(int j=0;j<N;j++) {

            A[i][j] = -(i+j);
            B[i][j] = -(i-j);
        }
    }
}

//Positive X Negative mix
void generate_mixed_sign_data(
    element_t A[N][N],
    element_t B[N][N]
)
{
    for(int i=0;i<N;i++) {
        for(int j=0;j<N;j++) {

            A[i][j] = (i%2) ? -5 : 5;

            B[i][j] = (j%2) ? -3 : 3;
        }
    }
}

//Diagonal Matrix
void generate_diagonal_data(
    element_t A[N][N],
    element_t B[N][N]
)
{
    for(int i=0;i<N;i++) {
        for(int j=0;j<N;j++) {

            A[i][j] = 0;
            B[i][j] = i+j;
        }

        A[i][i] = i+1;
    }
}

//Maximum Practical Values
void maximum_vaue_test(
    element_t A[N][N],
    element_t B[N][N]
)
{
    for(int i=0;i<N;i++) {
        for(int j=0;j<N;j++) {

            A[i][j] = INT_MAX;
            B[i][j] = INT_MAX;
        }

        A[i][i] = i+1;
    }
}

//Sparse matrix test
void generate_sparse_data(
    element_t A[N][N],
    element_t B[N][N]
)
{
    for(int i=0;i<N;i++) {
        for(int j=0;j<N;j++) {

            A[i][j] = 0;
            B[i][j] = 0;
        }
    }

    A[0][0] = 5;
    B[0][0] = 7;
}
//Transpose AT=A matrix test
void generate_transpose_test(
    element_t A[N][N],
    element_t B[N][N]
)
{
    for(int i=0;i<N;i++) {
        for(int j=0;j<N;j++) {

            A[i][j] = i*10 + j;

            B[i][j] = 1;
        }
    }
}
//MAIN BLOCK
CCS_MAIN(int argc, char *argv[]) // The Catapult testbench should always be invoked with this macro
{
    // Use this variable as a return value from the testbench (0 indicates passing the testbench, 1 failing it)
    int ret = 0; // Will be set to 1 if the test fails

    // Define matrix dimension N as a compile-time constant (required for static HLS arrays)
    //const int N = 3; 

    // TODO: Create variables to be passed to the design
    element_t A[N][N];
    element_t B[N][N];
    
    hls_result_t C_dut[N][N];
    hls_result_t C_g_r[N][N];
    
    //int transpose; // Control variable for matrix multiplication mode

    // -Open output file named "matrix_mult_output.txt" for writing in the project directory
    std::ofstream MyFile("matrix_mult_output.txt");
    if (!MyFile.is_open()) {
        std::cerr << "Error: Could not open output file!" << std::endl;
        return 1;
    }

    // Verification loop
   

    //MyFile << "=== Matrix Multiplication HLS Testbench Log ===" << std::endl;
    //==============================================================
    // PATTERN TEST CASES
    //==============================================================
    bool overall_error = false;
    bool test_error=false;
    //bool error = false;

    generate_pattern_data(A,B);

    test_error = run_test(
                A,B,
                C_dut,C_g_r,
                MyFile,
                "PATTERN TEST");

    overall_error |= test_error;

   
    MyFile << "\nPATTERN TEST : "
       << (test_error ? "FAIL" : "PASS")
       << std::endl;

    std::cout << "\nPATTERN TEST : "
          << (test_error ? "FAIL" : "PASS")
          << std::endl;
    //==============================================================
    // RANDOM TEST CASES
    //==============================================================
    
    test_error = false;
    generate_random_data(A,B);

    test_error = run_test(
            A,B,
            C_dut,C_g_r,
            MyFile,
            "RANDOM TEST");

    MyFile << "\nRANDOM TEST : "
       << (test_error ? "FAIL" : "PASS")
       << std::endl;
       
    std::cout << "\nRANDOM TEST : "
          << (test_error ? "FAIL" : "PASS")
          << std::endl;

    //==============================================================
    // CORNER CASES
    //==============================================================
    
        //============================================================== 
        //ZERO DATA TEST
        //============================================================== 
            test_error = false;
            generate_zero_data(A,B);

            test_error = run_test(
                    A,B,
                    C_dut,C_g_r,
                    MyFile,
                    "ZERO MATRIX TEST");

            
            MyFile << "\nZero Data Test : "
            << (test_error ? "FAIL" : "PASS")
            << std::endl;
            
            std::cout << "\nZero Data Test : "
                << (test_error ? "FAIL" : "PASS")
                << std::endl;
        //==============================================================  
        //IDENTITY MATRIX TEST I*B
        //============================================================== 
            test_error = false;
            generate_Identiry_Random_data(A,B);

            test_error = run_test(
                    A,B,
                    C_dut,C_g_r,
                    MyFile,
                    "IDENTITY MATRIX I*B TEST");

          

            MyFile << "\nI*B Test : "
            << (test_error ? "FAIL" : "PASS")
            << std::endl;
            
            std::cout << "\nI*B Test : "
                << (test_error ? "FAIL" : "PASS")
                << std::endl;
            
        //==============================================================
        //ALL 1's MATRIX TEST 
        //==============================================================

            test_error = false;
            generate_all_ones_data(A,B);

            test_error = run_test(
                    A,B,
                    C_dut,C_g_r,
                    MyFile,
                    "ALL 1's TEST");

           

            MyFile << "\nALL 1's Test : "
            << (test_error ? "FAIL" : "PASS")
            << std::endl;
            
            std::cout << "\nALL 1's Test : "
                << (test_error ? "FAIL" : "PASS")
                << std::endl;

        //==============================================================
        //NEGATIVE NUMBER MATRIX TEST 
        //==============================================================

            test_error = false;
            generate_negative_data(A,B);

            test_error = run_test(
                    A,B,
                    C_dut,C_g_r,
                    MyFile,
                    "Negative TEST");

            

            MyFile << "\nNegative Test : "
            << (test_error ? "FAIL" : "PASS")
            << std::endl;
            
            std::cout << "\nNegative Test : "
                << (test_error ? "FAIL" : "PASS")
                << std::endl;

        //==============================================================
        //POSITIVE X NEGATIVE NUMBER MATRIX TEST 
        //==============================================================

            test_error = false;
            generate_mixed_sign_data(A,B);

            test_error = run_test(
                    A,B,
                    C_dut,C_g_r,
                    MyFile,
                    "Positive x Negative TEST");

            MyFile << "\nPositive x Negative Test : "
            << (test_error ? "FAIL" : "PASS")
            << std::endl;
            
            std::cout << "\nPositive x Negative Test : "
                << (test_error ? "FAIL" : "PASS")
                << std::endl;
                
        //==============================================================
        //DIAGONAL MATRIX TEST 
        //==============================================================

            test_error = false;
            generate_diagonal_data(A,B);

            test_error = run_test(
                    A,B,
                    C_dut,C_g_r,
                    MyFile,
                    "Diagonal TEST");

            MyFile << "\nDiagonal Test : "
            << (test_error ? "FAIL" : "PASS")
            << std::endl;
            
            std::cout << "\nDiagonal Test : "
                << (test_error ? "FAIL" : "PASS")
                << std::endl;
        
        //==============================================================
        //MAXIMUM TEST 
        //==============================================================

            test_error = false;
            maximum_vaue_test(A,B);

            test_error = run_test(
                    A,B,
                    C_dut,C_g_r,
                    MyFile,
                    "Maximum TEST");

            MyFile << "\nMaximum Test : "
            << (test_error ? "FAIL" : "PASS")
            << std::endl;
            
            std::cout << "\nMaximum Test : "
                << (test_error ? "FAIL" : "PASS")
                << std::endl;
        
        //==============================================================
        //SPARSE MATRIX TEST 
        //==============================================================

            test_error = false;
            generate_sparse_data(A,B);

            test_error = run_test(
                    A,B,
                    C_dut,C_g_r,
                    MyFile,
                    "Sparse TEST");

            MyFile << "\nSparse Test : "
            << (test_error ? "FAIL" : "PASS")
            << std::endl;
            
            std::cout << "\nSparse Test : "
                << (test_error ? "FAIL" : "PASS")
                << std::endl;
        
        //==============================================================
        //TRANSPOSE MATRIX TEST 
        //==============================================================

            test_error = false;
            generate_transpose_test(A,B);

            test_error = run_test(
                    A,B,
                    C_dut,C_g_r,
                    MyFile,
                    "Transpose TEST");

            MyFile << "\nTranspose Test : "
            << (test_error ? "FAIL" : "PASS")
            << std::endl;
            
            std::cout << "\nTranspose Test : "
                << (test_error ? "FAIL" : "PASS")
                << std::endl;
                
    //==============================================================
    //OVERALL RESULT
    //==============================================================

    std::cout << "\n====================================\n";
    std::cout << "FINAL RESULT : "
          << (overall_error ? "FAIL" : "PASS")
          << std::endl;

    MyFile << "\n====================================\n";
    MyFile << "FINAL RESULT : "
       << (overall_error ? "FAIL" : "PASS")
       << std::endl;

    //==============================================================
    //CLOSE FILE
    //==============================================================

    // -Close the output file at the end
    MyFile.close();

    // -Give the testbench appropriate return value using Catapult macro
    CCS_RETURN(ret);

    













}
    