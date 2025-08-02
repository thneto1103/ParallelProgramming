#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define SIZE 10  // Define matrix size (can be modified)

// Structure to pass arguments to thread function
typedef struct {
    int row;
    int col;
} ThreadArgs;

int A[SIZE][SIZE], B[SIZE][SIZE], C[SIZE][SIZE];  // Matrices

// Function to multiply a single element
void *multiply_element(void *arg) {
    ThreadArgs *args = (ThreadArgs *)arg;
    int row = args->row;
    int col = args->col;

    C[row][col] = 0;
    for (int k = 0; k < SIZE; k++) {
        C[row][col] += A[row][k] * B[k][col];
    }

    free(arg); // Free allocated memory for arguments
    pthread_exit(NULL);
}

// Function to initialize matrices with random values
void initialize_matrices() {
    srand(time(0)); // Seed for reproducibility
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            A[i][j] = rand() % 10;
            B[i][j] = rand() % 10;
        }
    }
}

// Function to print a matrix
void print_matrix(int matrix[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

// Main function
int main() {
    pthread_t threads[SIZE][SIZE];

    initialize_matrices();

    printf("Matrix A:\n");
    print_matrix(A);
    printf("\nMatrix B:\n");
    print_matrix(B);

    // Create threads for each element of C
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            ThreadArgs *args = (ThreadArgs *)malloc(sizeof(ThreadArgs));
            args->row = i;
            args->col = j;
            pthread_create(&threads[i][j], NULL, multiply_element, (void *)args);
        }
    }

    // Join threads
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            pthread_join(threads[i][j], NULL);
        }
    }

    printf("\nResult Matrix C (A x B):\n");
    print_matrix(C);

    return 0;
}
