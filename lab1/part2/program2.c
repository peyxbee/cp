#include <stdio.h>
#include "array_io.h"
#include "array_process.h"

int main(void)
{
    int M[25];
    int result[25];
    int result_size;

    if (!input_array(M, 25, "M"))
    {
        return 1;
    }

    result_size = get_unique_elements(M, 25, result);

    print_array(M, 25, "Original array M");
    print_array(result, result_size, "Unique elements");

    printf("Number of unique elements: %d\n", result_size);

    return 0;
}