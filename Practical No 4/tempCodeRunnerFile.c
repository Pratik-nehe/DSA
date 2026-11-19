#include<stdio.h>
int main(){

    int h[10],i,data[5],index;
    for(i=0;i<10;i++){
        h[i]=-1;

    } 
    printf("Enter the data to be inserted in hash table\n");
    for(i=0;i<5;i++){
        scanf("%d",&data[i]);

    }

    for(i=0;i<5;i++){
         index=data[i]%10;
        if(h[index]==-1){
            h[index]=data[i];
            
        }
        else{
            while(h[index]!=-1){
                index=(index+1)%10;
            }
            h[index]=data[i];   

        }
    }

    printf("The hash table is\n");
    for(i=0;i<10;i++){
        printf("%d\t",h[i]);
    }

}