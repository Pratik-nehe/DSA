#include <stdio.h>

int main()
{
    int n;

    printf("\nEnter the size of Array: ");
    scanf("%d", &n);

    int a[n], i, key, found = 0;

    printf("\nEnter the Array Elements:\n");

    for(i = 0; i < n; i++)
    {
        scanf("%d", &a[i]);
    }

    printf("\nEnter the Key Element: ");
    scanf("%d", &key);

    int b = 0, e = n - 1;
    int m;

    
    while(b <= e)
    {
        m = (b + e) / 2;

        if(a[m] == key)
        {
            printf("\nElement found in array: %d At Index: %d", key, m);
            found = 1;
            break;
        }
        else if(key < a[m])
        {
            e = m - 1;
        }
        else
        {
            b = m + 1;
        }
    }


    if(found == 0)
    {
        printf("\nElement not found");
    }

    return 0;
}