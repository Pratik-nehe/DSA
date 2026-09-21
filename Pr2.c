#include<stdio.h>
int main(){
     int n;
     printf("\n Enter The Size Of Array =");
     scanf("%d",&n);
     int a[n],i,j , temp;
     for(i=0;i<n ; i++){
        printf("\n Enter Array Element %d =",i+1);
        scanf("%d",&a[i]);


     }
     for(i=0;i<n ;i++){
        for(j=0;j<n;j++){
            if(a[j]>a[j+1]){
                temp=a[j];
                a[j]=a[j+1];
                a[j+1]=temp;
            }
        }
     }
     printf("\n Sorted Array Is =");
     for(i=0;i<n;i++){
        printf(" %d",a[i]);
     }
}