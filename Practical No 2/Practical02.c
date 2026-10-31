#include<stdio.h>
int main(){
    int i,j,key,n;
    int a[n];
    printf("\n Enter Size  of array ");
    scanf("%d",&n);
    printf("\n Enter The Aray Elements =");
    for(i=0;i<n;i++){
        scanf("%d",&a[i]);
    }
    for(i=1;i<n;i++){
        key=a[i];
        j=i-1;
        while(j>=0 && a[j]>key){
            a[j+1]=a[j];
            j--;
        }
        a[j+1]=key;
    }
    printf("\n The Sorted Array is =");
    for(i=0;i<n;i++){
        printf("\n %d",a[i]);
    }
    return 0;

}