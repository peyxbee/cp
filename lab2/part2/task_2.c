#include <stdio.h>
#include "str_io.h"

void uppercase_russian(char *s)
{
    unsigned char *p = (unsigned char *)s;

    while (*p != '\0')
    {
        /* Russian letters from a to p */
        if (p[0] == 0xD0 &&
            p[1] >= 0xB0 && p[1] <= 0xBF)
        {
            p[1] -= 0x20;
        }

        /* Russian letters from r to ya */
        else if (p[0] == 0xD1 &&
                 p[1] >= 0x80 && p[1] <= 0x8F)
        {
            p[0] = 0xD0;
            p[1] += 0x20;
        }

        /* Russian letter yo */
        else if (p[0] == 0xD1 && p[1] == 0x91)
        {
            p[0] = 0xD0;
            p[1] = 0x81;
        }

        p++;
    }
}

int main(void)
{
    char s[STR_MAX];

    printf("Enter a string ending with a dot: ");

    if (!string_read(s, sizeof(s)))
    {
        printf("Input error: expected a dot.\n");
        return 1;
    }

    uppercase_russian(s);

    string_print("Result", s);

    return 0;
}