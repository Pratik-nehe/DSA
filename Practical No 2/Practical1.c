#include <stdio.h>

int main()
{
    int i, j, n, temp, swap;
    
    printf("Enter size of array: ");
    scanf("%d", &n);

    int a[n];

    printf("Enter the array elements:\n");

    for(i = 0; i < n; i++)
    {
        scanf("%d", &a[i]);
    }

    for(i = 0; i < n - 1; i++)
    {
        swap = 0;

        for(j = 0; j < n - 1 - i; j++)
        {
            if(a[j] > a[j + 1])
            {
                temp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = temp;

                swap = 1;
            }
        }

        if(swap == 0)
        {
            break;
        }
    }

    printf("The Sorted Array is: ");

    for(i = 0; i < n; i++)
    {
        printf("%d ", a[i]);
    }

    return 0;
}