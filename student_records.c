/*
 * Student Record Management System
 * ---------------------------------
 * A simple menu-driven C program to Add, View, Search, and Delete
 * student records, using structs and file handling for persistence.
 *
 * Concepts used: structs, file I/O, functions, loops, switch-case
 */

#include <stdio.h>
#include <string.h>

#define FILENAME "students.txt"

// A struct groups related data together under one name
struct Student {
    int roll;
    char name[50];
    float marks;
};

// Function declarations (prototypes)
void addStudent();
void viewStudents();
void searchStudent();
void deleteStudent();

int main() {
    int choice;

    while (1) {
        printf("\n===== Student Record Management System =====\n");
        printf("1. Add Student\n");
        printf("2. View All Students\n");
        printf("3. Search Student by Roll Number\n");
        printf("4. Delete Student\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addStudent();
                break;
            case 2:
                viewStudents();
                break;
            case 3:
                searchStudent();
                break;
            case 4:
                deleteStudent();
                break;
            case 5:
                printf("Exiting program. Goodbye!\n");
                return 0;
            default:
                printf("Invalid choice. Try again.\n");
        }
    }

    return 0;
}

// Adds a new student record to the file (appends to end of file)
void addStudent() {
    struct Student s;

    printf("Enter Roll Number: ");
    scanf("%d", &s.roll);
    printf("Enter Name: ");
    scanf("%s", s.name);
    printf("Enter Marks: ");
    scanf("%f", &s.marks);

    // "a" = append mode, so we don't overwrite existing records
    FILE *fp = fopen(FILENAME, "a");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }

    fprintf(fp, "%d %s %.2f\n", s.roll, s.name, s.marks);
    fclose(fp);

    printf("Student record added successfully.\n");
}

// Reads and prints every record from the file
void viewStudents() {
    struct Student s;

    FILE *fp = fopen(FILENAME, "r");
    if (fp == NULL) {
        printf("No records found yet.\n");
        return;
    }

    printf("\n%-10s %-20s %-10s\n", "Roll No", "Name", "Marks");
    printf("---------------------------------------\n");

    while (fscanf(fp, "%d %s %f", &s.roll, s.name, &s.marks) != EOF) {
        printf("%-10d %-20s %-10.2f\n", s.roll, s.name, s.marks);
    }

    fclose(fp);
}

// Searches for a student by roll number
void searchStudent() {
    struct Student s;
    int targetRoll;
    int found = 0;

    printf("Enter Roll Number to search: ");
    scanf("%d", &targetRoll);

    FILE *fp = fopen(FILENAME, "r");
    if (fp == NULL) {
        printf("No records found yet.\n");
        return;
    }

    while (fscanf(fp, "%d %s %f", &s.roll, s.name, &s.marks) != EOF) {
        if (s.roll == targetRoll) {
            printf("Found -> Roll: %d, Name: %s, Marks: %.2f\n", s.roll, s.name, s.marks);
            found = 1;
            break;
        }
    }

    fclose(fp);

    if (!found) {
        printf("No student found with Roll Number %d.\n", targetRoll);
    }
}

// Deletes a student record by rewriting the file without that record
void deleteStudent() {
    struct Student s;
    int targetRoll;
    int found = 0;

    printf("Enter Roll Number to delete: ");
    scanf("%d", &targetRoll);

    FILE *fp = fopen(FILENAME, "r");
    FILE *temp = fopen("temp.txt", "w");

    if (fp == NULL || temp == NULL) {
        printf("Error accessing files!\n");
        return;
    }

    while (fscanf(fp, "%d %s %f", &s.roll, s.name, &s.marks) != EOF) {
        if (s.roll == targetRoll) {
            found = 1;  // skip writing this record = effectively deletes it
            continue;
        }
        fprintf(temp, "%d %s %.2f\n", s.roll, s.name, s.marks);
    }

    fclose(fp);
    fclose(temp);

    remove(FILENAME);        // delete old file
    rename("temp.txt", FILENAME);  // rename temp file to original name

    if (found)
        printf("Student record deleted successfully.\n");
    else
        printf("No student found with Roll Number %d.\n", targetRoll);
}
