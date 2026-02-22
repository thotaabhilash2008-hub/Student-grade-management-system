#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 100
#define FILENAME "students.dat"

typedef struct {
    int id;
    char name[50];
    float grade;
} Student;

Student students[MAX_STUDENTS];
int count = 0;

// Function Prototypes
void loadFromFile();
void saveToFile();
void addStudent();
void viewStudents();
void editStudent();
void deleteStudent();
int findStudentByID(int id);

int main() {
    int choice;

    loadFromFile();

    do {
        printf("\n===== Student Grade Management System =====\n");
        printf("1. Add Student\n");
        printf("2. View Students\n");
        printf("3. Edit Student\n");
        printf("4. Delete Student\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addStudent(); break;
            case 2: viewStudents(); break;
            case 3: editStudent(); break;
            case 4: deleteStudent(); break;
            case 5: saveToFile(); printf("Data saved. Exiting...\n"); break;
            default: printf("Invalid choice!\n");
        }

    } while (choice != 5);

    return 0;
}

void loadFromFile() {
    FILE *file = fopen(FILENAME, "rb");
    if (file == NULL) return;

    count = fread(students, sizeof(Student), MAX_STUDENTS, file);
    fclose(file);
}

void saveToFile() {
    FILE *file = fopen(FILENAME, "wb");
    if (file == NULL) {
        printf("Error saving file!\n");
        return;
    }

    fwrite(students, sizeof(Student), count, file);
    fclose(file);
}

void addStudent() {
    if (count >= MAX_STUDENTS) {
        printf("Student limit reached!\n");
        return;
    }

    Student s;
    printf("Enter ID: ");
    scanf("%d", &s.id);

    if (findStudentByID(s.id) != -1) {
        printf("Student with this ID already exists!\n");
        return;
    }

    printf("Enter Name: ");
    scanf(" %[^\n]", s.name);

    printf("Enter Grade: ");
    scanf("%f", &s.grade);

    students[count++] = s;
    printf("Student added successfully!\n");
}

void viewStudents() {
    if (count == 0) {
        printf("No records found.\n");
        return;
    }

    printf("\n--- Student Records ---\n");
    for (int i = 0; i < count; i++) {
        printf("ID: %d | Name: %s | Grade: %.2f\n",
               students[i].id,
               students[i].name,
               students[i].grade);
    }
}

void editStudent() {
    int id;
    printf("Enter Student ID to edit: ");
    scanf("%d", &id);

    int index = findStudentByID(id);
    if (index == -1) {
        printf("Student not found!\n");
        return;
    }

    printf("Enter new Grade: ");
    scanf("%f", &students[index].grade);

    printf("Student updated successfully!\n");
}

void deleteStudent() {
    int id;
    printf("Enter Student ID to delete: ");
    scanf("%d", &id);

    int index = findStudentByID(id);
    if (index == -1) {
        printf("Student not found!\n");
        return;
    }

    for (int i = index; i < count - 1; i++) {
        students[i] = students[i + 1];
    }

    count--;
    printf("Student deleted successfully!\n");
}

int findStudentByID(int id) {
    for (int i = 0; i < count; i++) {
        if (students[i].id == id)
            return i;
    }
    return -1;
}
