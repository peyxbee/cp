#include <stdio.h>
#include <stdlib.h>
#include "matrix.h"

static void fill_matrix(int A[ROWS][COLS])
{
    int i, j;

    for (i = 0; i < ROWS; i++)
    {
        for (j = 0; j < COLS; j++)
        {
            A[i][j] = rand() % 101 - 50;
        }
    }
}

static void print_matrix(int A[ROWS][COLS])
{
    int i, j;

    printf("\nMatrix A:\n");

    for (i = 0; i < ROWS; i++)
    {
        for (j = 0; j < COLS; j++)
        {
            printf("%4d", A[i][j]);
        }

        printf("\n");
    }
}

static int find_max_negative_matrix(
    int A[ROWS][COLS], int *result)
{
    int i, j;
    int found = 0;

    for (i = 0; i < ROWS; i++)
    {
        for (j = 0; j < COLS; j++)
        {
            if (A[i][j] < 0 &&
                (!found || A[i][j] > *result))
            {
                *result = A[i][j];
                found = 1;
            }
        }
    }

    return found;
}

int matrix_run(int *result)
{
    int A[ROWS][COLS];

    fill_matrix(A);
    print_matrix(A);

    if (!find_max_negative_matrix(A, result))
    {
        printf("No negative elements in matrix A.\n");
        return 0;
    }

    printf("Maximum negative element of A: %d\n",
           *result);

    return 1;
}