#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "dloader.h"

#ifdef _WIN32
#define MATRIX_LIB ".\\libmatrix.dll"
#define ARRAY_LIB  ".\\libarray.dll"
#else
#define MATRIX_LIB "./libmatrix.so"
#define ARRAY_LIB  "./libarray.so"
#endif

int main(void)
{
    int choice;
    int matrix_max = 0, array_max = 0;
    int matrix_found = 0, array_found = 0;

    srand((unsigned int)time(NULL));

    for (;;)
    {
        printf("\n1. Matrix A (7x8)\n");
        printf("2. Array B (76)\n");
        printf("3. Exit\n");
        printf("Choose: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Input error.\n");
            return 1;
        }

        if (choice == 3)
            break;

        if (choice == 1)
        {
            matrix_found =
                (dloader_run(MATRIX_LIB, "matrix_run",
                             &matrix_max) == 1);
        }
        else if (choice == 2)
        {
            array_found =
                (dloader_run(ARRAY_LIB, "array_run",
                             &array_max) == 1);
        }
        else
        {
            printf("Unknown menu item.\n");
            continue;
        }

        if (matrix_found && array_found)
        {
            printf("Sum of maximum negative elements: %d + (%d) = %d\n",
                   matrix_max, array_max,
                   matrix_max + array_max);
        }
        else
        {
            printf("Both negative maxima are required to calculate the sum.\n");
        }
    }

    return 0;
}