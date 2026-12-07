#include "fun_array.h"

double sum_array(int *arr, int size, int X, int Y)
{
    double sum = 0.0;
    for (int i = 0; i < size; i++)
    {
        if (arr[i] >= X && arr[i] <= Y){
            sum += arr[i];
        }
    }
    return sum;
    
}