#include <stdio.h>
#include <string.h>

// Defining the structure template
struct Student {
    char name[50];
    int roll_number;
    float gpa;
}; 

int main() {
    
    struct Student student1;
    snprintf(student1.name, sizeof(student1.name), "Pratik Nehe");
    student1.roll_number = 2062;
    printf("\n Enter the GPA");
    scanf("%f",&student1.gpa );
    printf("Student Name: %s\n", student1.name);
    printf("Roll Number: %d\n", student1.roll_number);  
    printf("GPA: %.2f\n", student1.gpa);
//   Pointer 

    int a=10;
    int *p=&a;
    printf("Value of a: %d\n", a);
    printf("Address:%d",p);

    return 0;
}