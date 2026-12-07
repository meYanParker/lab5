// #include "load.h"
// #include <stdio.h>
// #include <dlfcn.h>

// void load_and_run_array(int *arr, int size, int X, int Y) {
//     void *lib = dlopen("./libarray.dylib", RTLD_LAZY);
//     if (!lib) {
//         printf("Cannot open library: %s\n", dlerror());
//         return;
//     }
//     double (*func)(int*, int, int, int); // указатель на функции
//     func = (double (*)(int*, int, int, int))dlsym(lib, "sum_array");//приведение dlsym к нужным типам
//     if (!func) {
//         printf("Cannot load function: %s\n", dlerror());
//         dlclose(lib);
//         return;
//     }
//     double result = func(arr, size, X, Y);''
//     printf("Sum of array elements in range [%d, %d] = %.2f\n", X, Y, result);
//     dlclose(lib);
// }

// void load_and_run_matrix(int **mat, int rows, int cols, int X, int Y) {
//     void *lib = dlopen("./libmatrix.dylib", RTLD_LAZY);
//     if (!lib) {
//         printf("Cannot open library: %s\n", dlerror());
//         return;
//     }
//     double (*func)(int**, int, int, int, int);
//     func = (double (*)(int**, int, int, int, int))dlsym(lib, "sum_matrix");
//     if (!func) {
//         printf("Cannot load function: %s\n", dlerror());
//         dlclose(lib);
//         return;
//     }
//     double result = func(mat, rows, cols, X, Y);
//     printf("Sum of matrix elements in range [%d, %d] = %.2f\n", X, Y, result);
//     dlclose(lib);
// }

#include "load.h"
#include <stdio.h>

// --- ОПРЕДЕЛЕНИЕ ОПЕРАЦИОННОЙ СИСТЕМЫ ---
#ifdef _WIN32
    // Код для Windows
    #include <windows.h>
    #define LIB_ARRAY_NAME "libarray.dll"
    #define LIB_MATRIX_NAME "libmatrix.dll"
    typedef HMODULE lib_handle;
#elif __APPLE__
    // Код для macOS
    #include <dlfcn.h>
    #define LIB_ARRAY_NAME "./libarray.dylib"
    #define LIB_MATRIX_NAME "./libmatrix.dylib"
    typedef void* lib_handle;
#else_DISABLED
    // Код для Linux (на всякий случай)
    #include <dlfcn.h>
    #define LIB_ARRAY_NAME "./libarray.so"
    #define LIB_MATRIX_NAME "./libmatrix.so"
    typedef void* lib_handle;
#endif

// --- ОБЕРТКИ ДЛЯ ЗАГРУЗКИ 

void* my_open_lib(const char* name) {
#ifdef _WIN32
    return (void*)LoadLibraryA(name);
#else_DISABLED
    return dlopen(name, RTLD_LAZY);
#endif
}

void* my_get_symbol(void* handle, const char* symbol) {
#ifdef _WIN32
    return (void*)GetProcAddress((HMODULE)handle, symbol);
#else_DISABLED
    return dlsym(handle, symbol);
#endif
}

void my_close_lib(void* handle) {
#ifdef _WIN32
    FreeLibrary((HMODULE)handle);
#else_DISABLED
    dlclose(handle);
#endif
}

// --- ОСНОВНЫЕ 

void load_and_run_array(int *arr, int size, int X, int Y) {

    void *lib = my_open_lib(LIB_ARRAY_NAME);
    if (!lib) {
        printf("Cannot open library '%s'\n", LIB_ARRAY_NAME);
        return;
    }
    
    double (*func)(int*, int, int, int);
    func = (double (*)(int*, int, int, int))my_get_symbol(lib, "sum_array");
    
    if (!func) {
        printf("Cannot load function 'sum_array'\n");
        my_close_lib(lib);
        return;
    }
    
    double result = func(arr, size, X, Y);
    printf("Sum of array elements in range [%d, %d] = %.2f\n", X, Y, result);
    
    my_close_lib(lib);
}

void load_and_run_matrix(int **mat, int rows, int cols, int X, int Y) {
    void *lib = my_open_lib(LIB_MATRIX_NAME);
    if (!lib) {
        printf("Cannot open library '%s'\n", LIB_MATRIX_NAME);
        return;
    }
    
    double (*func)(int**, int, int, int, int);
    func = (double (*)(int**, int, int, int, int))my_get_symbol(lib, "sum_matrix");
    
    if (!func) {
        printf("Cannot load function 'sum_matrix'\n");
        my_close_lib(lib);
        return;
    }
    
    double result = func(mat, rows, cols, X, Y);
    printf("Sum of matrix elements in range [%d, %d] = %.2f\n", X, Y, result);
    
    my_close_lib(lib);
}