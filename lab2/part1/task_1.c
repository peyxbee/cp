#include <stdio.h>

long long gcd(long long a, long long b)
{
    long long r = 0;

    while (b != 0)
    {
        r = a % b;
        a = b;
        b = r;
    }

    return a;
}

int main(void)
{
    int M, N;
    long long a, b, divisor;

    printf("Enter numerator M: ");
    if (scanf("%d", &M) != 1)
    {
        return 1;
    }

    printf("Enter denominator N: ");
    if (scanf("%d", &N) != 1 || N == 0)
    {
        printf("Invalid denominator.\n");
        return 1;
    }

    a = M;
    b = N;

    if (a < 0)
        a = -a;

    if (b < 0)
        b = -b;

    divisor = gcd(a, b);

    a = M / divisor;
    b = N / divisor;

    if (b < 0)
    {
        a = -a;
        b = -b;
    }

    printf("Original fraction: %d/%d\n", M, N);
    printf("GCD = %lld\n", divisor);
    printf("Reduced fraction: %lld/%lld\n", a, b);

    return 0;
}