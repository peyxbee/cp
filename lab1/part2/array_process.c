#include "array_process.h"

int get_unique_elements(const int m[], int n, int result[])
{
    int i, j;
    int count;
    int result_size = 0;

    for (i = 0; i < n; i++)
    {
        count = 0;

        for (j = 0; j < n; j++)
        {
            if (m[i] == m[j])
            {
                count++;
            }
        }

        if (count == 1)
        {
            result[result_size] = m[i];
            result_size++;
        }
    }

    return result_size;
}

int is_increasing(const int a[], int n)
{
    int i;

    for (i = 1; i < n; i++)
    {
        if (a[i] <= a[i - 1])
        {
            return 0;
        }
    }

    return 1;
}