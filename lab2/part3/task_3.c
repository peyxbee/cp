#include <stdio.h>
#include <ctype.h>
#include "str_io.h"

unsigned int utf8_next(const unsigned char **p)
{
    unsigned int code;
    int extra;
    unsigned char first = **p;

    (*p)++;

    if (first < 0x80)
    {
        return first;
    }

    if ((first & 0xE0) == 0xC0)
    {
        code = first & 0x1F;
        extra = 1;
    }
    else if ((first & 0xF0) == 0xE0)
    {
        code = first & 0x0F;
        extra = 2;
    }
    else if ((first & 0xF8) == 0xF0)
    {
        code = first & 0x07;
        extra = 3;
    }
    else
    {
        return first;
    }

    while (extra > 0 && (**p & 0xC0) == 0x80)
    {
        code = (code << 6) | (**p & 0x3F);
        (*p)++;
        extra--;
    }

    return code;
}

unsigned int lowercase(unsigned int c)
{
    if (c >= 'A' && c <= 'Z')
    {
        return c + 32;
    }

    if (c >= 0x0410 && c <= 0x042F)
    {
        return c + 32;
    }

    if (c == 0x0401)
    {
        return 0x0451;
    }

    return c;
}

int is_ignored(unsigned int c)
{
    if (c < 128 && (isspace((int)c) || ispunct((int)c)))
    {
        return 1;
    }

    if (c == 0x00AB || c == 0x00BB || c == 0x00A0)
    {
        return 1;
    }

    if (c >= 0x2000 && c <= 0x206F)
    {
        return 1;
    }

    return 0;
}

int is_palindrome(const char *s)
{
    unsigned int symbols[STR_MAX];
    const unsigned char *p = (const unsigned char *)s;

    int length = 0;
    int i;
    unsigned int c;

    while (*p != '\0')
    {
        c = utf8_next(&p);

        if (!is_ignored(c))
        {
            symbols[length] = lowercase(c);
            length++;
        }
    }

    for (i = 0; i < length / 2; i++)
    {
        if (symbols[i] != symbols[length - 1 - i])
        {
            return 0;
        }
    }

    return 1;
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

    string_print("Source string", s);

    if (is_palindrome(s))
    {
        printf("The string is a palindrome.\n");
    }
    else
    {
        printf("The string is not a palindrome.\n");
    }

    return 0;
}