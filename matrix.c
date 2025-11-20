#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define MAX 20

int matA[MAX][MAX]; 
int matB[MAX][MAX]; 

int matSumResult[MAX][MAX];
int matDiffResult[MAX][MAX]; 
int matProductResult[MAX][MAX]; 

//int MAX;
typedef struct {
    int row_start;
    int row_end;
    int col_start;
    int col_end;
}ThreadArgs;

void fillMatrix(int matrix[MAX][MAX]) {
    for(int i = 0; i<MAX; i++) {
        for(int j = 0; j<MAX; j++) {
            matrix[i][j] = rand()%10+1;
        }
    }
}

void printMatrix(int matrix[MAX][MAX]) {
    for(int i = 0; i<MAX; i++) {
        for(int j = 0; j<MAX; j++) {
            printf("%5d", matrix[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

// Fetches the appropriate coordinates from the argument, and sets
// the cell of matSumResult at the coordinates to the sum of the
// values at the coordinates of matA and matB.
void* computeSum(void* args) { // pass in the number of the ith thread
  ThreadArgs* targs = (ThreadArgs*) args;
  int i;
  int j;
  for( i=targs->row_start;i<targs->row_end;i++){
    for(j=targs->col_start;j<targs->col_end;j++){
      matSumResult[i][j] = matA[i][j] + matB[i][j];
    }
  }
    free(args);
    return NULL;
}

// Fetches the appropriate coordinates from the argument, and sets
// the cell of matSumResult at the coordinates to the difference of the
// values at the coordinates of matA and matB.
void* computeDiff(void* args) { // pass in the number of the ith thread
  ThreadArgs* targs = (ThreadArgs*) args;
  int i;
  int j;
  for( i=targs->row_start;i<targs->row_end;i++){
    for(j=targs->col_start;j<targs->col_end;j++){
      matDiffResult[i][j] = matA[i][j] - matB[i][j];
    }
  }
    free(args);
    return NULL;
}

// Fetches the appropriate coordinates from the argument, and sets
// the cell of matSumResult at the coordinates to the inner product
// of matA and matB.
void* computeProduct(void* args) { // pass in the number of the ith thread
    ThreadArgs* targs = (ThreadArgs*) args;
    int i;
    int j;
    int k;
    for( i=targs->row_start;i<targs->row_end;i++){
      for(j=targs->col_start;j<targs->col_end;j++){
        int sum =0;
        for(int k =0; k<MAX;k++){
          sum+=matA[i][k] * matB[k][j];
        }
        matProductResult[i][j] = sum;
        
      }
    }
    free(args);
    return NULL;
}

// Spawn a thread to fill each cell in each result matrix.
// How many threads will you spawn?
int main(int argc, char* argv[]) {
    srand(time(0));  // Seed random number generator

    // 0. Get the matrix size from command line
    if (argc < 2) {
        printf("Usage: %s <matrix-size>\n", argv[0]);
        return 1;
    }
    //MAX = atoi(argv[1]);
    //if (MAX > 20) MAX = 20;  // Limit size to max array dimension

    // 1. Fill matrices with random numbers
    fillMatrix(matA);
    fillMatrix(matB);

    // 2. Print initial matrices
    printf("Matrix A:\n");
    printMatrix(matA);
    printf("Matrix B:\n");
    printMatrix(matB);

    // 3. Number of threads to use
    int num_threads = 10;

    // 4. Create pthread arrays for each operation
    pthread_t sumThreads[num_threads];
    pthread_t diffThreads[num_threads];
    pthread_t prodThreads[num_threads];

    // Determine row ranges for each thread (divide MAX rows among threads)
    int rows_per_thread = MAX / num_threads;
    int extra_rows = MAX % num_threads; // Handle remainder

    int current_row = 0;
    for (int t = 0; t < num_threads; t++) {
        // Calculate rows assigned to this thread
        int start = current_row;
        int end = start + rows_per_thread;
        if (t < extra_rows) end++;  // Distribute leftover rows

        // Allocate and fill ThreadArgs
        ThreadArgs* argsSum = (ThreadArgs*) malloc(sizeof(ThreadArgs));
        argsSum->row_start = start;
        argsSum->row_end = end;
        argsSum->col_start = 0;
        argsSum->col_end = MAX;

        ThreadArgs* argsDiff = (ThreadArgs*) malloc(sizeof(ThreadArgs));
        argsDiff->row_start = start;
        argsDiff->row_end = end;
        argsDiff->col_start = 0;
        argsDiff->col_end = MAX;

        ThreadArgs* argsProd = (ThreadArgs*) malloc(sizeof(ThreadArgs));
        argsProd->row_start = start;
        argsProd->row_end = end;
        argsProd->col_start = 0;
        argsProd->col_end = MAX;

        // Spawn threads for each operation
        pthread_create(&sumThreads[t], NULL, computeSum, argsSum);
        pthread_create(&diffThreads[t], NULL, computeDiff, argsDiff);
        pthread_create(&prodThreads[t], NULL, computeProduct, argsProd);

        current_row = end;
    }

    // 5. Wait for all threads to finish
    for (int t = 0; t < num_threads; t++) {
        pthread_join(sumThreads[t], NULL);
        pthread_join(diffThreads[t], NULL);
        pthread_join(prodThreads[t], NULL);
    }

    // 6. Print results
    printf("Sum:\n");
    printMatrix(matSumResult);

    printf("Difference:\n");
    printMatrix(matDiffResult);

    printf("Product:\n");
    printMatrix(matProductResult);

    return 0;
}