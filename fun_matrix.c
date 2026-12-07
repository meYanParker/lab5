#include "fun_matrix.h"
double sum_matrix(int **mat, int rows, int cols, int X, int Y) {
    double sum = 0.0;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (mat[i][j] >= X && mat[i][j] <= Y) {
                sum += mat[i][j];
            }
        }
    }
    return sum;
}