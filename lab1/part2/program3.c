#include <stdio.h>
#include "array_io.h"
#include "array_process.h"

int main(void)
{
    int A[20];

    if (!input_array(A, 20, "A"))
    {
        return 1;
    }

    print_array(A, 20, "Array A");

    if (is_increasing(A, 20))
    {
        printf("Array A is strictly increasing.\n");
    }
    else
    {
        printf("Array A is not strictly increasing.\n");
    }

    return 0;
}