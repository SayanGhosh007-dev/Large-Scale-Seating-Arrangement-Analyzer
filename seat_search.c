#include <stdio.h>
#include <string.h>
#include <ctype.h>

struct Student {
    int rollNumber;
    char name[50];
    char branch[20];
    int semester;
    int isAllocated;
    int roomIndex;
    int row;
    int col;
};

int readIntInRange(const char *prompt, int minVal, int maxVal);
int readPositiveInt(const char *prompt);
void readString(const char *prompt, char *str, int maxLen);

/* Prints details of one student */
void printStudentDetails(struct Student s) {
    printf("\n  ----------------------------------------\n");
    printf("  Roll Number : %d\n", s.rollNumber);
    printf("  Name        : %s\n", s.name);
    printf("  Branch      : %s\n", s.branch);
    printf("  Semester    : %d\n", s.semester);
    if (s.isAllocated == 1) {
        printf("  Seat Status : ALLOCATED\n");
        printf("  Room Number : Room %d\n", s.roomIndex + 1);
        printf("  Row Number  : %d\n", s.row + 1);
        printf("  Col Number  : %d\n", s.col + 1);
    } else {
        printf("  Seat Status : NOT ALLOCATED\n");
    }
    printf("  ----------------------------------------\n");
}

/* Searches student by roll number or name using Linear Search */
void searchStudent(struct Student students[], int numStudents) {
    if (numStudents == 0) {
        printf("\n  [Info] No students registered yet.\n");
        return;
    }

    printf("\n--- Search Student ---\n");
    printf("  1. Search by Roll Number\n");
    printf("  2. Search by Student Name\n");
    int choice = readIntInRange("  Enter choice (1 - 2): ", 1, 2);

    if (choice == 1) {
        int roll = readPositiveInt("  Enter Roll Number: ");
        int found = 0;
        for (int i = 0; i < numStudents; i++) {
            if (students[i].rollNumber == roll) {
                printStudentDetails(students[i]);
                found = 1;
                break;
            }
        }
        if (found == 0) {
            printf("\n  [Info] No student found with Roll Number %d.\n", roll);
        }
    } else {
        char query[50];
        readString("  Enter Student Name (or part of it): ", query, 50);

        /* Convert query to lowercase for case-insensitive search */
        char lowerQuery[50];
        int k;
        for (k = 0; query[k] != '\0'; k++) {
            lowerQuery[k] = (char)tolower((unsigned char)query[k]);
        }
        lowerQuery[k] = '\0';

        int matches = 0;
        for (int i = 0; i < numStudents; i++) {
            char lowerName[50];
            for (k = 0; students[i].name[k] != '\0'; k++) {
                lowerName[k] = (char)tolower((unsigned char)students[i].name[k]);
            }
            lowerName[k] = '\0';

            if (strstr(lowerName, lowerQuery) != NULL) {
                printStudentDetails(students[i]);
                matches++;
            }
        }

        if (matches == 0) {
            printf("\n  [Info] No student found matching '%s'.\n", query);
        }
    }
}
