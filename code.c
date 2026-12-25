#include<stdio.h>
#include<string.h>
#include<stdlib.h>

#define MAX 100

typedef struct{
    int id;
    char name[50];
    float gpa;
}Student;

Student info[MAX];
int count = 0;

int searchStudent(int id){
    for(int i=0; i<count; i++){
        if(info[i].id == id){
            return i;
        }
    }
    return -1;
}

int main (void){
int choice;
do{
    printf("\n\t\tStudent Management System\t\t\n");
    printf("1. Add Student\n");
    printf("2. Display Students\n");
    printf("3. Search Student\n");
    printf("4. Update Student\n");
    printf("5. Delete Student\n");
    printf("6. Exit\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);
    switch(choice){
        case 1:
            // Add Student
            break;
        case 2:
            // Display Students
            break;
        case 3:
            searchStudent();
            break;
        case 4:
            // Update Student
            break;
        case 5:
            // Delete Student
            break;
        case 6:
            printf("Exiting the program.\n");
            break;
        default:
            printf("Invalid choice!!\n");
    }
} while(choice != 6);
return 0;
}