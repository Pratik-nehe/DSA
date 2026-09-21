#include<stdio.h>
int main()

{
      int n;
     printf("\n Enter the size of Array =");
    scanf("%d",&n);
    int a[n],i,key ,found=0 ;
   
    for(i=0;i<n;i++){
        printf("\n Enter  the array elements =");
        scanf("%d",&a[i]);
    }
    printf("\n Enter the key element ");
    scanf("%d",&key);
    for(i=0;i<n;i++)
    {
        if(a[i]==key)
        {
            printf("\n Your  Element Is  found %d \t at Position%d ",key,i);
            found=1;
            break;
        }

    }
    if(found=0)
    {
        printf("\n Element not  found in Array or not present in array");
    }
    return 0;
}