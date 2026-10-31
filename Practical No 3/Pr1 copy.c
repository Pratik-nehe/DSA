#include<stdio.h>
int main(){
    int a[3][4]={
        {0,0,0,5},
        {0,0,7,0},
        {0,0,0,0}
    };

    int i,j,count=0; 
    printf("\n Matrics Are:");
    printf("\n\tColumn\tColumn\tcloumn\tcolumn");    
    for(i=0;i<3;i++)
    { 
         printf("\n ");
         printf(" Row");
        
        for(j=0;j<4;j++){
           
          
            printf("\t   %d",a[i][j]);
              

    }
}

     for(i=0;i<3;i++){
         for(j=0;j<4;j++){
           if(a[i][j] !=0){
                count++;
            }

    }
    }
//    printf("\n \n \n  Total Non-Zero Elements Are: %d",count);
//     printf("\n row  \tcolumn \t %d", count);
//     for(i=0;i<3;i++){
//          for(j=0;j<4;j++){
//             if(a[i][j]!=0){

                
//                 printf("\n %d \t %d \t %d",i,j ,a[i][j]);
//             }
//         }
//     }

}