#include <stdio.h>
#include <stdlib.h>
#include "array.h"

static void fill_array(int B[SIZE])
{
    int i;

    for (i = 0; i < SIZE; i++)
    {
        B[i] = rand() % 101 - 50;
    }
}

static void print_array(int B[SIZE])
{
    int i;

    printf("\nArray B:\n");

    for (i = 0; i < SIZE; i++)
    {
        printf("%4d", B[i]);

        if ((i + 1) % 10 == 0 || i == SIZE - 1)
        {
            printf("\n");
        }
    }
}

static int find_max_negative_array(
    int B[SIZE], int *result)
{
    int i;
    int found = 0;

    for (i = 0; i < SIZE; i++)
    {
        if (B[i] < 0 &&
            (!found || B[i] > *result))
        {
            *result = B[i];
            found = 1;
        }
    }

    return found;
}

int array_run(int *result)
{
    int B[SIZE];

    fill_array(B);
    print_array(B);

    if (!find_max_negative_array(B, result))
    {
        printf("No negative elements in array B.\n");
        return 0;
    }

    printf("Maximum negative element of B: %d\n",
           *result);

    return 1;
}