#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <stdbool.h>

#define SIZE 9
#define SUBGRID_SIZE 3
#define NUM_THREADS 11

// Parameter passing structure
typedef struct {
    int row;
    int column;
} parameters;

// Global variables
int sudoku[SIZE][SIZE];
int result[NUM_THREADS] = {0};

// Function prototypes
void *checkRows(void *param);
void *checkColumns(void *param);
void *checkSubgrid(void *param);
bool isValidSet(int arr[], int size);
void readSudoku();
void printSudoku();

int main() {
    pthread_t threads[NUM_THREADS];
    parameters *data[NUM_THREADS];
    
    printf("Enter Sudoku board (9 rows, 9 numbers per row):\n");
    readSudoku();
    
    printf("\nEntered board:\n");
    printSudoku();
    
    // Thread 0: Check rows
    data[0] = (parameters *) malloc(sizeof(parameters));
    data[0]->row = 0;
    data[0]->column = 0;
    pthread_create(&threads[0], NULL, checkRows, data[0]);
    
    // Thread 1: Check columns
    data[1] = (parameters *) malloc(sizeof(parameters));
    data[1]->row = 0;
    data[1]->column = 0;
    pthread_create(&threads[1], NULL, checkColumns, data[1]);
    
    // Threads 2-10: Check 9 subgrids
    int threadIndex = 2;
    for (int i = 0; i < SUBGRID_SIZE; i++) {
        for (int j = 0; j < SUBGRID_SIZE; j++) {
            data[threadIndex] = (parameters *) malloc(sizeof(parameters));
            data[threadIndex]->row = i * SUBGRID_SIZE;
            data[threadIndex]->column = j * SUBGRID_SIZE;
            pthread_create(&threads[threadIndex], NULL, 
                          checkSubgrid, data[threadIndex]);
            threadIndex++;
        }
    }
    
    // Wait for all threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }
    
    // Free memory
    for (int i = 0; i < NUM_THREADS; i++) {
        free(data[i]);
    }
    
    // Print results
    printf("\n--- Thread Results ---\n");
    printf("Thread 0 (Rows): %s\n", result[0] ? "Valid" : "Invalid");
    printf("Thread 1 (Columns): %s\n", result[1] ? "Valid" : "Invalid");
    for (int i = 2; i < NUM_THREADS; i++) {
        int row = ((i-2) / 3) * 3;
        int col = ((i-2) % 3) * 3;
        printf("Thread %d (Subgrid %d,%d): %s\n", 
               i, row, col, result[i] ? "Valid" : "Invalid");
    }
    
    // Check final result
    bool isValid = true;
    for (int i = 0; i < NUM_THREADS; i++) {
        if (result[i] == 0) {
            isValid = false;
            break;
        }
    }
    
    printf("\n=========================\n");
    if (isValid) {
        printf("Result: Valid solution\n");
    } else {
        printf("Result: Invalid solution\n");
    }
    printf("=========================\n");
    
    return 0;
}

// Thread function to check rows
void *checkRows(void *param) {
    for (int row = 0; row < SIZE; row++) {
        bool seen[SIZE + 1] = {false};
        for (int col = 0; col < SIZE; col++) {
            int num = sudoku[row][col];
            if (num < 1 || num > SIZE || seen[num]) {
                result[0] = 0;
                pthread_exit(NULL);
            }
            seen[num] = true;
        }
    }
    result[0] = 1;
    pthread_exit(NULL);
}

// Thread function to check columns
void *checkColumns(void *param) {
    for (int col = 0; col < SIZE; col++) {
        bool seen[SIZE + 1] = {false};
        for (int row = 0; row < SIZE; row++) {
            int num = sudoku[row][col];
            if (num < 1 || num > SIZE || seen[num]) {
                result[1] = 0;
                pthread_exit(NULL);
            }
            seen[num] = true;
        }
    }
    result[1] = 1;
    pthread_exit(NULL);
}

// Thread function to check subgrid
void *checkSubgrid(void *param) {
    parameters *data = (parameters *) param;
    int startRow = data->row;
    int startCol = data->column;
    
    // Calculate thread index
    int threadIndex = (startRow / SUBGRID_SIZE) * SUBGRID_SIZE + 
                      (startCol / SUBGRID_SIZE) + 2;
    
    bool seen[SIZE + 1] = {false};
    
    for (int i = 0; i < SUBGRID_SIZE; i++) {
        for (int j = 0; j < SUBGRID_SIZE; j++) {
            int num = sudoku[startRow + i][startCol + j];
            if (num < 1 || num > SIZE || seen[num]) {
                result[threadIndex] = 0;
                pthread_exit(NULL);
            }
            seen[num] = true;
        }
    }
    
    result[threadIndex] = 1;
    pthread_exit(NULL);
}

// Helper function to validate a set
bool isValidSet(int arr[], int size) {
    bool seen[SIZE + 1] = {false};
    
    for (int i = 0; i < size; i++) {
        if (arr[i] < 1 || arr[i] > SIZE) {
            return false;
        }
        if (seen[arr[i]]) {
            return false;
        }
        seen[arr[i]] = true;
    }
    return true;
}

// Read Sudoku board
void readSudoku() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (scanf("%d", &sudoku[i][j]) != 1) {
                printf("Error: Invalid input!\n");
                exit(1);
            }
        }
    }
}

// Print Sudoku board
void printSudoku() {
    for (int i = 0; i < SIZE; i++) {
        if (i % SUBGRID_SIZE == 0 && i != 0) {
            printf("------+-------+------\n");
        }
        for (int j = 0; j < SIZE; j++) {
            if (j % SUBGRID_SIZE == 0 && j != 0) {
                printf("| ");
            }
            printf("%d ", sudoku[i][j]);
        }
        printf("\n");
    }
}