/* 
 * trans.c - Matrix transpose B = A^T
 *
 * Each transpose function must have a prototype of the form:
 * void trans(int M, int N, int A[N][M], int B[M][N]);
 *
 * A transpose function is evaluated by counting the number of misses
 * on a 1KB direct mapped cache with a block size of 32 bytes.
 */ 
#include <stdio.h>
#include "cachelab.h"
void transpose32_32(int M , int N , int A[N][M] , int B[M][N]){
    int a0,a1,a2,a3,a4,a5,a6,a7;
    int block_num = 0;
    int start_i,start_j;
    while(block_num<16){
    start_i = (block_num/4)*8;
    start_j = (block_num%4)*8;
    for(int i = 0 ; i < 8 ; i++ ){
        a0 = A[start_i+i][start_j+0];
        a1 = A[start_i+i][start_j+1];
        a2 = A[start_i+i][start_j+2];
        a3 = A[start_i+i][start_j+3];
        a4 = A[start_i+i][start_j+4];
        a5 = A[start_i+i][start_j+5];
        a6 = A[start_i+i][start_j+6];
        a7 = A[start_i+i][start_j+7];
        B[start_j+0][start_i+i] = a0;
        B[start_j+1][start_i+i] = a1;
        B[start_j+2][start_i+i] = a2;
        B[start_j+3][start_i+i] = a3;
        B[start_j+4][start_i+i] = a4;
        B[start_j+5][start_i+i] = a5;
        B[start_j+6][start_i+i] = a6;
        B[start_j+7][start_i+i] = a7;
    }

    block_num++;
    }
}


void transpose64_64(int M , int N , int A[N][M] , int B[M][N]){
    int a0,a1,a2,a3,a4,a5,a6,a7;
    int block_num = 0;
    int start_i,start_j;
    int i;
    while(block_num<64){
    start_i = (block_num/8)*8;
    start_j = (block_num%8)*8;
    
    for(i=0 ; i <4 ; i ++){
        a0 = A[start_i+i][start_j+0];
        a1 = A[start_i+i][start_j+1];
        a2 = A[start_i+i][start_j+2];
        a3 = A[start_i+i][start_j+3];
        
        a4 = A[start_i+i][start_j+4];
        a5 = A[start_i+i][start_j+5];
        a6 = A[start_i+i][start_j+6];
        a7 = A[start_i+i][start_j+7];
        B[start_j][start_i+i] = a0;
        B[start_j+1][start_i+i] = a1;
        B[start_j+2][start_i+i] = a2;
        B[start_j+3][start_i+i] = a3;
       
        B[start_j][start_i+4+i] = a4;
        B[start_j+1][start_i+4+i] = a5;
        B[start_j+2][start_i+4+i] = a6;
        B[start_j+3][start_i+4+i] = a7;

    }
    for(i = 0 ; i < 4 ; i++){
        a0 = A[start_i+4][start_j+i];
        a1 = A[start_i+5][start_j+i];
        a2 = A[start_i+6][start_j+i];
        a3 = A[start_i+7][start_j+i];

        a4 = B[start_j+i][start_i+4];
        a5 = B[start_j+i][start_i+5];
        a6 = B[start_j+i][start_i+6];
        a7 = B[start_j+i][start_i+7];
        B[start_j+i][start_i+4] = a0;
        B[start_j+i][start_i+5] = a1;
        B[start_j+i][start_i+6] = a2;
        B[start_j+i][start_i+7] = a3;

        B[start_j+i+4][start_i] = a4;
        B[start_j+i+4][start_i+1] = a5;
        B[start_j+i+4][start_i+2] = a6;
        B[start_j+i+4][start_i+3] = a7;
        
    }
    for(i=0 ; i<4 ; i++){
        a0 = A[start_i+4][start_j+4+i];
        a1 = A[start_i+5][start_j+4+i];
        a2 = A[start_i+6][start_j+4+i];
        a3 = A[start_i+7][start_j+4+i];
        B[start_j+4+i][start_i+4] = a0;
        B[start_j+4+i][start_i+5] = a1;
        B[start_j+4+i][start_i+6] = a2;
        B[start_j+4+i][start_i+7] = a3;
    }
    block_num++;
    }
}

void transpose61_67(int M , int N , int A[N][M] , int B[M][N]){
    int r0, c0, r, c;
    for (r0 = 0; r0 < N; r0 += 16) {
        for (c0 = 0; c0 < M; c0 += 16) {
            for (r = r0; r < r0 + 16 && r < N; r++) {
                for (c = c0; c < c0 + 16 && c < M; c++) {
                    B[c][r] = A[r][c];
                }
            }
        }
    }
}


int is_transpose(int M, int N, int A[N][M], int B[M][N]);

/* 
 * transpose_submit - This is the solution transpose function that you
 *     will be graded on for Part B of the assignment. Do not change
 *     the description string "Transpose submission", as the driver
 *     searches for that string to identify the transpose function to
 *     be graded. 
 */
char transpose_submit_desc[] = "Transpose submission";
void transpose_submit(int M, int N, int A[N][M], int B[M][N])
{
    if (M == 32 && N == 32) {
        transpose32_32(M, N, A, B);
    } else if (M == 64 && N == 64) {
        transpose64_64(M, N, A, B);
    } else {
        transpose61_67(M, N, A, B);
    }


}

/* 
 * You can define additional transpose functions below. We've defined
 * a simple one below to help you get started. 
 */ 

/* 
 * trans - A simple baseline transpose function, not optimized for the cache.
 */
char trans_desc[] = "Simple row-wise scan transpose";
void trans(int M, int N, int A[N][M], int B[M][N])
{
    int i, j, tmp;

    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            tmp = A[i][j];
            B[j][i] = tmp;
        }
    }    

}

/*
 * registerFunctions - This function registers your transpose
 *     functions with the driver.  At runtime, the driver will
 *     evaluate each of the registered functions and summarize their
 *     performance. This is a handy way to experiment with different
 *     transpose strategies.
 */
void registerFunctions()
{
    /* Register your solution function */
    registerTransFunction(transpose_submit, transpose_submit_desc); 

    /* Register any additional transpose functions */
    registerTransFunction(trans, trans_desc); 

}

/* 
 * is_transpose - This helper function checks if B is the transpose of
 *     A. You can check the correctness of your transpose by calling
 *     it before returning from the transpose function.
 */
int is_transpose(int M, int N, int A[N][M], int B[M][N])
{
    int i, j;

    for (i = 0; i < N; i++) {
        for (j = 0; j < M; ++j) {
            if (A[i][j] != B[j][i]) {
                return 0;
            }
        }
    }
    return 1;
}

