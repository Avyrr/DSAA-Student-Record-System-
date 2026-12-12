#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "academic.h"

#define MAX_ITEMS 200

typedef struct { char id[30]; char name[60]; char grade[30]; } Item;

static void line(const char *prompt, char *out, size_t size) {
    int c; printf("%s", prompt);
    if (!fgets(out, (int)size, stdin)) { out[0] = '\0'; return; }
    if (!strchr(out, '\n')) while ((c = getchar()) != '\n' && c != EOF) {}
    out[strcspn(out, "\r\n")] = '\0';
}
static int bad(const char *s) { return !s[0] || strchr(s, '|') != NULL; }
static int load(const char *path, Item items[]) {
    FILE *f = fopen(path, "r"); int count = 0;
    if (!f) return 0;
    while (count < MAX_ITEMS) {
        int n = fscanf(f, "%29[^|]|%59[^|]|%29[^\n]", items[count].id, items[count].name, items[count].grade);
        if (n == EOF) break;
        if (n == 3) count++;
        { int c; while ((c = fgetc(f)) != '\n' && c != EOF) {} }
    }
    fclose(f); return count;
}
static int save(const char *path, Item items[], int count) {
    FILE *f = fopen(path, "w"); int i;
    if (!f) { printf("Cannot write %s.\n", path); return 0; }
    for (i = 0; i < count; i++) fprintf(f, "%s|%s|%s\n", items[i].id, items[i].name, items[i].grade);
    fclose(f); return 1;
}
static void manage(const char *title, const char *path, int useGrade) {
    Item items[MAX_ITEMS], item; int count, choice, i, found, index; char input[20], key[30], confirm[10];
    do {
        count = load(path, items);
        printf("\n===== %s =====\n[1] Add\n[2] View All\n[3] Update\n[4] Delete\n[0] Back\n", title);
        line("Select: ", input, sizeof(input)); choice = atoi(input);
        if (choice == 1) {
            if (count >= MAX_ITEMS) { puts("Storage is full."); continue; }
            line("Code/ID: ", item.id, sizeof(item.id)); line("Name: ", item.name, sizeof(item.name));
            if (useGrade) line("Grade level: ", item.grade, sizeof(item.grade)); else strcpy(item.grade, "-");
            found = 0; for (i = 0; i < count; i++) if (!strcmp(items[i].id, item.id)) found = 1;
            if (bad(item.id) || bad(item.name) || (useGrade && bad(item.grade)) || found) { puts("Invalid or duplicate code. Nothing was added."); continue; }
            items[count++] = item; if (save(path, items, count)) puts("Record added.");
        } else if (choice == 2) {
            if (!count) puts("No records found.");
            for (i = 0; i < count; i++) printf("%s | %s%s%s\n", items[i].id, items[i].name, useGrade ? " | " : "", useGrade ? items[i].grade : "");
        } else if (choice == 3 || choice == 4) {
            line("Enter code/ID: ", key, sizeof(key)); index = -1;
            for (i = 0; i < count; i++) if (!strcmp(items[i].id, key)) index = i;
            if (index < 0) { puts("Record not found."); continue; }
            if (choice == 3) {
                line("New name: ", items[index].name, sizeof(items[index].name));
                if (useGrade) line("New grade level: ", items[index].grade, sizeof(items[index].grade));
                if (bad(items[index].name) || (useGrade && bad(items[index].grade))) { puts("Invalid input; update cancelled."); continue; }
            } else {
                line("Confirm deletion (Y/N): ", confirm, sizeof(confirm)); if (confirm[0] != 'Y' && confirm[0] != 'y') continue;
                for (i = index; i < count - 1; i++) {
                    items[i] = items[i + 1];
                }
                count--;
            }
            if (save(path, items, count)) puts("Record saved.");
        } else if (choice != 0) puts("Invalid option.");
    } while (choice != 0);
}
void listGradeLevels(void) { Item a[MAX_ITEMS]; int n = load("data/grade_levels.txt", a), i; puts("\nGRADE LEVELS"); for (i=0;i<n;i++) printf("%s - %s\n",a[i].id,a[i].name); if(!n) puts("No grade levels configured."); }
void listSections(void) { Item a[MAX_ITEMS]; int n = load("data/sections.txt", a), i; puts("\nSECTIONS"); for (i=0;i<n;i++) printf("%s - %s (Grade: %s)\n",a[i].id,a[i].name,a[i].grade); if(!n) puts("No sections configured."); }
void listSubjects(void) { Item a[MAX_ITEMS]; int n = load("data/subjects.txt", a), i; puts("\nSUBJECTS"); for (i=0;i<n;i++) printf("%s - %s (Grade: %s)\n",a[i].id,a[i].name,a[i].grade); if(!n) puts("No subjects configured."); }
void academicManagementMenu(void) {
    char input[20]; int choice;
    do {
        puts("\n===== ACADEMIC SETUP =====\n[1] Grade Level Management\n[2] Section Management\n[3] Subject Management\n[0] Back");
        line("Select: ", input, sizeof(input)); choice = atoi(input);
        switch(choice) { case 1: manage("GRADE LEVEL MANAGEMENT", "data/grade_levels.txt", 0); break; case 2: manage("SECTION MANAGEMENT", "data/sections.txt", 1); break; case 3: manage("SUBJECT MANAGEMENT", "data/subjects.txt", 1); break; case 0: break; default: puts("Invalid option."); }
    } while(choice != 0);
}
