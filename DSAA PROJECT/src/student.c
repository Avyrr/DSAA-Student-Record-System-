#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "student.h"

#define STUDENTS_FILE "data/students.txt"
#define MAX_STUDENTS 500

typedef struct {
    char id[20];
    char name[100];
    char contact[30];
    char guardian[100];
    char gradeLevel[30];
    char section[30];
    char status[20];
} Student;

static Student students[MAX_STUDENTS];
static int studentCount;

static void readText(const char *prompt, char *out, size_t size) {
    int ch;
    printf("%s", prompt);
    if (fgets(out, (int)size, stdin) == NULL) { out[0] = '\0'; return; }
    if (strchr(out, '\n') == NULL) while ((ch = getchar()) != '\n' && ch != EOF) {}
    out[strcspn(out, "\r\n")] = '\0';
}

static int hasPipe(const char *s) { return strchr(s, '|') != NULL; }

static void loadStudents(void) {
    FILE *f = fopen(STUDENTS_FILE, "r");
    studentCount = 0;
    if (!f) return;
    while (studentCount < MAX_STUDENTS) {
        Student s;
        int n = fscanf(f, "%19[^|]|%99[^|]|%29[^|]|%99[^|]|%29[^|]|%29[^|]|%19[^\n]", s.id, s.name, s.contact, s.guardian, s.gradeLevel, s.section, s.status);
        if (n == EOF) break;
        if (n == 7) {
            students[studentCount++] = s;
        } else {
            int c;
            while ((c = fgetc(f)) != '\n' && c != EOF) {}
            continue;
        }
        { int c; while ((c = fgetc(f)) != '\n' && c != EOF) {} }
    }
    fclose(f);
}

static int saveStudents(void) {
    FILE *f = fopen(STUDENTS_FILE, "w");
    int i;
    if (!f) { printf("Could not save student records. Check the data folder.\n"); return 0; }
    for (i = 0; i < studentCount; i++)
        fprintf(f, "%s|%s|%s|%s|%s|%s|%s\n", students[i].id, students[i].name, students[i].contact, students[i].guardian, students[i].gradeLevel, students[i].section, students[i].status);
    fclose(f); return 1;
}

static int findStudent(const char *id) {
    int i; for (i = 0; i < studentCount; i++) if (strcmp(students[i].id, id) == 0) return i; return -1;
}

static void printStudent(const Student *s) {
    printf("\nStudent ID: %s\nName: %s\nContact: %s\nParent/Guardian: %s\nGrade Level: %s\nSection: %s\nStatus: %s\n", s->id, s->name, s->contact, s->guardian, s->gradeLevel, s->section, s->status);
}

static void addStudent(void) {
    Student s;
    if (studentCount >= MAX_STUDENTS) { puts("Student storage is full."); return; }
    readText("Student ID (existing account ID): ", s.id, sizeof(s.id));
    if (!s.id[0] || hasPipe(s.id) || findStudent(s.id) >= 0) { puts("Invalid or duplicate student ID."); return; }
    readText("Full name: ", s.name, sizeof(s.name));
    readText("Contact number: ", s.contact, sizeof(s.contact));
    readText("Parent/guardian name: ", s.guardian, sizeof(s.guardian));
    readText("Grade level (e.g. Grade 11): ", s.gradeLevel, sizeof(s.gradeLevel));
    readText("Section: ", s.section, sizeof(s.section));
    strcpy(s.status, "ENROLLED");
    if (!s.name[0] || hasPipe(s.name) || hasPipe(s.contact) || hasPipe(s.guardian) || hasPipe(s.gradeLevel) || hasPipe(s.section)) { puts("Invalid input. Fields cannot be empty where required or contain '|'."); return; }
    students[studentCount++] = s;
    if (saveStudents()) puts("Student record added successfully.");
}

static void searchStudent(void) {
    char key[100]; int i, found = 0;
    readText("Enter student ID or name: ", key, sizeof(key));
    for (i = 0; i < studentCount; i++) {
        if (strcmp(students[i].id, key) == 0 || strstr(students[i].name, key) != NULL) { printStudent(&students[i]); found = 1; }
    }
    if (!found) puts("No matching student found.");
}

static void updateStudent(void) {
    char id[20]; int index;
    readText("Student ID to update: ", id, sizeof(id));
    index = findStudent(id);
    if (index < 0) { puts("Student not found."); return; }
    printStudent(&students[index]);
    readText("New full name: ", students[index].name, sizeof(students[index].name));
    readText("New contact number: ", students[index].contact, sizeof(students[index].contact));
    readText("New parent/guardian: ", students[index].guardian, sizeof(students[index].guardian));
    readText("New grade level: ", students[index].gradeLevel, sizeof(students[index].gradeLevel));
    readText("New section: ", students[index].section, sizeof(students[index].section));
    readText("Enrollment status (ENROLLED/RETURNING/INACTIVE): ", students[index].status, sizeof(students[index].status));
    if (hasPipe(students[index].name) || hasPipe(students[index].contact) || hasPipe(students[index].guardian) || hasPipe(students[index].gradeLevel) || hasPipe(students[index].section) || hasPipe(students[index].status) || !students[index].name[0]) { puts("Invalid input. Record was not saved."); loadStudents(); return; }
    if (saveStudents()) puts("Student record updated.");
}

static void deleteStudent(void) {
    char id[20], confirm[10]; int index, i;
    readText("Student ID to delete: ", id, sizeof(id)); index = findStudent(id);
    if (index < 0) { puts("Student not found."); return; }
    printStudent(&students[index]); readText("Delete this record? (Y/N): ", confirm, sizeof(confirm));
    if (confirm[0] != 'Y' && confirm[0] != 'y') { puts("Deletion cancelled."); return; }
    for (i = index; i < studentCount - 1; i++) students[i] = students[i + 1];
    studentCount--; if (saveStudents()) puts("Student record deleted.");
}

void viewAllStudents(void) {
    int i; loadStudents();
    printf("\n%-16s %-25s %-15s %-15s %-15s\n", "STUDENT ID", "NAME", "GRADE", "SECTION", "STATUS");
    puts("----------------------------------------------------------------------------------------");
    if (!studentCount) puts("No student profiles found. Add a profile first.");
    for (i = 0; i < studentCount; i++) printf("%-16s %-25.25s %-15s %-15s %-15s\n", students[i].id, students[i].name, students[i].gradeLevel, students[i].section, students[i].status);
}

void viewOwnStudentProfile(const char *studentID) {
    int index; loadStudents(); index = findStudent(studentID);
    if (index < 0) { puts("Your detailed student profile has not been created yet. Please contact the registrar."); return; }
    printStudent(&students[index]);
}

void studentManagementMenu(void) {
    char input[20]; int choice;
    do {
        loadStudents();
        puts("\n===== STUDENT PROFILE MANAGEMENT =====");
        puts("[1] Add Student Record\n[2] View All Students\n[3] Search Student\n[4] Update Student\n[5] Delete Student\n[0] Back");
        readText("Select: ", input, sizeof(input)); choice = atoi(input);
        switch (choice) { case 1: addStudent(); break; case 2: viewAllStudents(); break; case 3: searchStudent(); break; case 4: updateStudent(); break; case 5: deleteStudent(); break; case 0: break; default: puts("Invalid option."); }
    } while (choice != 0);
}
