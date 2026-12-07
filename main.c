#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "load.h"

int main() {
    //нициализация генератора случайных чисел текущим временем
    srand(time(NULL));

    int X, Y;
    printf("Enter range X and Y: ");
    scanf("%d %d", &X, &Y);

    int choice;
    while (1) {
        printf("\nMenu:\n1 - Array M (11)\n2 - Matrix S (4x11)\n3 - Exit\nChoice: ");
        scanf("%d", &choice);
        
        if (choice == 3) break;
        
        if (choice == 1) {
            int M[11];
            printf("Generated array M:\n");
            for (int i = 0; i < 11; i++) {
                // rand() % 101 дает число от 0 до 100. мниус 50
                M[i] = rand() % 101 - 50; 
                printf("%d ", M[i]);
            }
            printf("\n");
            load_and_run_array(M, 11, X, Y);
            
        } else if (choice == 2) {
            int rows = 4, cols = 11;
            int **S = (int**)malloc(rows * sizeof(int*));
            printf("Generated matrix S (4x11):\n");
            
            for (int i = 0; i < rows; i++) {
                S[i] = (int*)malloc(cols * sizeof(int));
                for (int j = 0; j < cols; j++) {
                    S[i][j] = rand() % 101 - 50; // Генерация от -50 до 50
                    printf("%4d ", S[i][j]);     // %4d для красивого выравнивания
                }
                printf("\n");
            }
            load_and_run_matrix(S, rows, cols, X, Y);
            
            for (int i = 0; i < rows; i++) free(S[i]);
            free(S);
        } else {
            printf("Invalid choice\n");
        }
    }
    return 0;
}