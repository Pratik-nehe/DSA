#include <stdio.h>

int main()
{ 
    printf("Factorial Calculation Program\n");
    unsigned long long fact = 1;
    unsigned long long i, num;

    printf("Enter a number: ");
    scanf("%llu", &num);

    for (i = 1; i <= num; i++)
    {
        fact = fact * i;
    }

    printf("Factorial of %llu is %llu\n", num, fact);

    return 0;
}