#include <stdio.h>
#include "array_io.h"

int input_array(int a[], int n, const char *name)
{
    int i;

    printf("Enter %d elements of array %s:\n", n, name);

    for (i = 0; i < n; i++)
    {
        printf("%s[%d] = ", name, i);

        if (scanf("%d", &a[i]) != 1)
        {
            printf("Input error: expected an integer.\n");
            return 0;
        }
    }

    return 1;
}

void print_array(const int a[], int n, const char *name)
{
    int i;

    printf("%s: ", name);

    for (i = 0; i < n; i++)
    {
        printf("%d ", a[i]);
    }

    printf("\n");
}