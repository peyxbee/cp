#include <stdio.h>
#include <string.h>
#include "str_io.h"

int string_read(char *buf, size_t size)
{
    char *dot;

    if (fgets(buf, (int)size, stdin) == NULL)
    {
        return 0;
    }

    dot = strchr(buf, '.');

    if (dot == NULL)
    {
        return 0;
    }

    *dot = '\0';

    return 1;
}

void string_print(const char *title, const char *buf)
{
    printf("%s: %s\n", title, buf);
}