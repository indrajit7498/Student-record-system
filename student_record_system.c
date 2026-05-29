#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100
#define FILE_NAME "students.dat"

typedef struct {
    int rollNo;
    char name[50];
    float marks[5];
    float percentage;
    char grade;
} Student;

Student students[MAX];
int count = 0;

char calculateGrade(float percentage) {
    if (percentage >= 90) return 'A';
    else if (percentage >= 75) return 'B';
    else if (percentage >= 60) return 'C';
    else if (percentage >= 40) return 'D';
    else return 'F';
}

float calculatePercentage(float marks[]) {
    float total = 0;
    for (int i = 0; i < 5; i++) total += marks[i];
    return total / 5.0;
}

void loadFromFile() {
    FILE *fp = fopen(FILE_NAME, "rb");
    if (fp == NULL) return;
    fread(&count, sizeof(int), 1, fp);
    fread(students, sizeof(Student), count, fp);
    fclose(fp);
}

void saveToFile() {
    FILE *fp = fopen(FILE_NAME, "wb");
    if (fp == NULL) { printf("Error saving data!\n"); return; }
    fwrite(&count, sizeof(int), 1, fp);
    fwrite(students, sizeof(Student), count, fp);
    fclose(fp);
    printf("Data saved successfully!\n");
}

void addStudent() {
    if (count >= MAX) { printf("Database full!\n"); return; }
    Student s;
    printf("\nEnter Roll Number: ");
    scanf("%d", &s.rollNo);
    printf("Enter Name: ");
    scanf(" %[^\n]", s.name);
    printf("Enter marks for 5 subjects:\n");
    for (int i = 0; i < 5; i++) {
        printf("Subject %d: ", i + 1);
        scanf("%f", &s.marks[i]);
    }
    s.percentage = calculatePercentage(s.marks);
    s.grade = calculateGrade(s.percentage);
    students[count++] = s;
    saveToFile();
    printf("\nStudent added! Percentage: %.2f%% | Grade: %c\n", s.percentage, s.grade);
}

void displayAll() {
    if (count == 0) { printf("No records found!\n"); return; }
    printf("\n%-5s %-20s %-12s %-5s\n", "Roll", "Name", "Percentage", "Grade");
    printf("--------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-5d %-20s %-12.2f %-5c\n",
            students[i].rollNo, students[i].name,
            students[i].percentage, students[i].grade);
    }
}

void searchStudent() {
    int roll;
    printf("Enter Roll Number to search: ");
    scanf("%d", &roll);
    for (int i = 0; i < count; i++) {
        if (students[i].rollNo == roll) {
            printf("\nRoll No : %d\n", students[i].rollNo);
            printf("Name    : %s\n", students[i].name);
            for (int j = 0; j < 5; j++)
                printf("Subject %d: %.2f\n", j+1, students[i].marks[j]);
            printf("Percentage: %.2f%%\n", students[i].percentage);
            printf("Grade     : %c\n", students[i].grade);
            return;
        }
    }
    printf("Student not found!\n");
}

void updateStudent() {
    int roll;
    printf("Enter Roll Number to update: ");
    scanf("%d", &roll);
    for (int i = 0; i < count; i++) {
        if (students[i].rollNo == roll) {
            printf("Enter new name: ");
            scanf(" %[^\n]", students[i].name);
            printf("Enter new marks for 5 subjects:\n");
            for (int j = 0; j < 5; j++) {
                printf("Subject %d: ", j + 1);
                scanf("%f", &students[i].marks[j]);
            }
            students[i].percentage = calculatePercentage(students[i].marks);
            students[i].grade = calculateGrade(students[i].percentage);
            saveToFile();
            printf("Record updated successfully!\n");
            return;
        }
    }
    printf("Student not found!\n");
}

void deleteStudent() {
    int roll;
    printf("Enter Roll Number to delete: ");
    scanf("%d", &roll);
    for (int i = 0; i < count; i++) {
        if (students[i].rollNo == roll) {
            for (int j = i; j < count - 1; j++)
                students[j] = students[j + 1];
            count--;
            saveToFile();
            printf("Record deleted successfully!\n");
            return;
        }
    }
    printf("Student not found!\n");
}

int main() {
    loadFromFile();
    int choice;
    printf("=== Student Record Management System ===\n");
    do {
        printf("\n1. Add Student\n2. Display All\n3. Search Student\n4. Update Student\n5. Delete Student\n0. Exit\nChoice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayAll(); break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 0: printf("Goodbye!\n"); break;
            default: printf("Invalid choice!\n");
        }
    } while (choice != 0);
    return 0;
}
