#include<stdio.h>
#include<stdlib.h>
#include<string.h>

struct Student
{
    int id;
    char name[50];
    float marks;
};

struct Student s;

void addStudent()
{
    FILE *fp;

    fp = fopen("students.txt", "a");

    printf("\nEnter Student ID: ");
    scanf("%d", &s.id);

    printf("Enter Student Name: ");
    scanf(" %[^\n]", s.name);

    printf("Enter Student Marks: ");
    scanf("%f", &s.marks);

    fprintf(fp, "%d %s %.2f\n", s.id, s.name, s.marks);

    fclose(fp);

    printf("\nStudent Record Added Successfully!\n");
}

void displayStudents()
{
    FILE *fp;

    fp = fopen("students.txt", "r");

    if(fp == NULL)
    {
        printf("\nNo Records Found!\n");
        return;
    }

    printf("\n===== STUDENT RECORDS =====\n");

    while(fscanf(fp, "%d %s %f", &s.id, s.name, &s.marks) != EOF)
    {
        printf("\nID: %d", s.id);
        printf("\nName: %s", s.name);
        printf("\nMarks: %.2f\n", s.marks);
    }

    fclose(fp);
}

void searchStudent()
{
    FILE *fp;

    int id, found = 0;

    fp = fopen("students.txt", "r");

    printf("\nEnter Student ID to Search: ");
    scanf("%d", &id);

    while(fscanf(fp, "%d %s %f", &s.id, s.name, &s.marks) != EOF)
    {
        if(id == s.id)
        {
            found = 1;

            printf("\nStudent Found!\n");

            printf("ID: %d\n", s.id);
            printf("Name: %s\n", s.name);
            printf("Marks: %.2f\n", s.marks);
        }
    }

    if(found == 0)
    {
        printf("\nStudent Not Found!\n");
    }

    fclose(fp);
}

void updateStudent()
{
    FILE *fp, *temp;

    int id, found = 0;

    fp = fopen("students.txt", "r");
    temp = fopen("temp.txt", "w");

    printf("\nEnter Student ID to Update: ");
    scanf("%d", &id);

    while(fscanf(fp, "%d %s %f", &s.id, s.name, &s.marks) != EOF)
    {
        if(id == s.id)
        {
            found = 1;

            printf("\nEnter New Name: ");
            scanf(" %[^\n]", s.name);

            printf("Enter New Marks: ");
            scanf("%f", &s.marks);

            fprintf(temp, "%d %s %.2f\n", s.id, s.name, s.marks);

            printf("\nRecord Updated Successfully!\n");
        }
        else
        {
            fprintf(temp, "%d %s %.2f\n", s.id, s.name, s.marks);
        }
    }

    fclose(fp);
    fclose(temp);

    remove("students.txt");
    rename("temp.txt", "students.txt");

    if(found == 0)
    {
        printf("\nStudent Not Found!\n");
    }
}

void deleteStudent()
{
    FILE *fp, *temp;

    int id, found = 0;

    fp = fopen("students.txt", "r");
    temp = fopen("temp.txt", "w");

    printf("\nEnter Student ID to Delete: ");
    scanf("%d", &id);

    while(fscanf(fp, "%d %s %f", &s.id, s.name, &s.marks) != EOF)
    {
        if(id == s.id)
        {
            found = 1;

            printf("\nRecord Deleted Successfully!\n");
        }
        else
        {
            fprintf(temp, "%d %s %.2f\n", s.id, s.name, s.marks);
        }
    }

    fclose(fp);
    fclose(temp);

    remove("students.txt");
    rename("temp.txt", "students.txt");

    if(found == 0)
    {
        printf("\nStudent Not Found!\n");
    }
}

int main()
{
    int choice;

    while(1)
    {
        printf("\n===== STUDENT MANAGEMENT SYSTEM =====\n");

        printf("\n1. Add Student");
        printf("\n2. Display Students");
        printf("\n3. Search Student");
        printf("\n4. Update Student");
        printf("\n5. Delete Student");
        printf("\n6. Exit");

        printf("\n\nEnter Your Choice: ");
        scanf("%d", &choice);

        if(choice == 1)
        {
            addStudent();
        }
        else if(choice == 2)
        {
            displayStudents();
        }
        else if(choice == 3)
        {
            searchStudent();
        }
        else if(choice == 4)
        {
            updateStudent();
        }
        else if(choice == 5)
        {
            deleteStudent();
        }
        else if(choice == 6)
        {
            printf("\nThank You!\n");
            break;
        }
        else
        {
            printf("\nInvalid Choice!\n");
        }
    }
    return 0;
}