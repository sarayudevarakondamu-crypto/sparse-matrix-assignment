#include <stdio.h>
#include "sparse_utils.h"

void printAll() {
    printf("\n--- Original Text ---\n");
    for(int i = 0; i < lineCount; i++)
        printf("[%d] %s\n", i, lines[i]);

    printf("\n--- Vocabulary Index ---\n");
    for(int i = 0; i < wordCount; i++)
        printf("%d: %s\t", i, words[i]);

    printf("\n\n--- Full Matrix (Frequencies) ---\n");
    for(int i = 0; i < lineCount; i++) {
        for(int j = 0; j < wordCount; j++) {
            if(matrix[i][j] == 0) printf(". ");
            else printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

void sparseRepresentation() {
    int sparse[MAX_LINES * MAX_WORDS][3];
    int k = 0;

    for(int i = 0; i < lineCount; i++) {
        for(int j = 0; j < wordCount; j++) {
            if(matrix[i][j] != 0) {
                sparse[k][0] = i;
                sparse[k][1] = j;
                sparse[k][2] = matrix[i][j];
                k++;
            }
        }
    }

    printf("\n--- Array-Based Sparse Representation ---\n");
    printf("Row\tColumn\tValue\tWord\n");

    for(int i = 0; i < k; i++) {
        int col = sparse[i][1];
        printf("%d\t%d\t%d\t%s\n",
               sparse[i][0],
               sparse[i][1],
               sparse[i][2],
               words[col]);
    }

    int fullMemory = lineCount * wordCount * sizeof(int);
    int sparseMemory = k * 3 * sizeof(int);

    printf("\n--- Memory Comparison ---\n");
    printf("Full matrix memory = %d bytes\n", fullMemory);
    printf("Sparse representation memory = %d bytes\n", sparseMemory);
    printf("Non-zero values stored = %d\n", k);

    float saved = ((float)(fullMemory - sparseMemory) / fullMemory) * 100;
    printf("Memory saved = %.2f%%\n", saved);
}

int main() {
    buildMatrix();

    printAll();

    sparseRepresentation();

    return 0;
}