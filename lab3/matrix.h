#ifndef MATRIX_H
#define MATRIX_H

#define ROWS 7
#define COLS 8

#ifdef _WIN32
__declspec(dllexport)
#endif

int matrix_run(int *result);

#endif