#include <stdio.h>
#include <string.h>

#define MAX_STUDENTS 500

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

int readPositiveInt(const char *prompt);
int readIntInRange(const char *prompt, int minVal, int maxVal);
void readString(const char *prompt, char *str, int maxLen);

static void readStudentField(const char *prompt, char *value, int maxLen) {
    while (1) {
        readString(prompt, value, maxLen);
        if (strchr(value, '|') == NULL) {
            return;
        }
        printf("  [Error] The '|' character is reserved for saved-data formatting.\n");
    }
}

/* Checks if a roll number already exists using Linear Search */
int findStudentByRoll(struct Student students[], int numStudents, int roll) {
    for (int i = 0; i < numStudents; i++) {
        if (students[i].rollNumber == roll) {
            return i;
        }
    }
    return -1;
}

/* Adds a new student to the students array */
void addStudent(struct Student students[], int *numStudents) {
    if (*numStudents >= MAX_STUDENTS) {
        printf("\n  [Error] Student limit (%d) reached!\n", MAX_STUDENTS);
        return;
    }

    printf("\n--- Add New Student ---\n");
    int roll = readPositiveInt("  Enter Roll Number: ");

    if (findStudentByRoll(students, *numStudents, roll) != -1) {
        printf("  [Error] Roll Number %d already exists!\n", roll);
        return;
    }

    struct Student s;
    s.rollNumber = roll;
    readStudentField("  Enter Student Name: ", s.name, 50);
    readStudentField("  Enter Branch (e.g. CSE, IT, ECE): ", s.branch, 20);
    s.semester = readIntInRange("  Enter Semester (1 - 8): ", 1, 8);
    s.isAllocated = 0;
    s.roomIndex = -1;
    s.row = -1;
    s.col = -1;

    students[*numStudents] = s;
    (*numStudents)++;

    printf("  [Success] Student '%s' (Roll: %d) added!\n", s.name, s.rollNumber);
}

/* Displays all registered students */
void displayAllStudents(struct Student students[], int numStudents) {
    if (numStudents == 0) {
        printf("\n  [Info] No students registered yet.\n");
        return;
    }

    printf("\n================================================================================\n");
    printf("                          REGISTERED STUDENTS (%d)\n", numStudents);
    printf("================================================================================\n");
    printf("%-10s %-22s %-10s %-5s %-20s\n", "Roll No", "Name", "Branch", "Sem", "Seat Status");
    printf("--------------------------------------------------------------------------------\n");

    for (int i = 0; i < numStudents; i++) {
        if (students[i].isAllocated == 1) {
            printf("%-10d %-22s %-10s %-5d Room %d (Row %d, Col %d)\n",
                   students[i].rollNumber,
                   students[i].name,
                   students[i].branch,
                   students[i].semester,
                   students[i].roomIndex + 1,
                   students[i].row + 1,
                   students[i].col + 1);
        } else {
            printf("%-10d %-22s %-10s %-5d %-20s\n",
                   students[i].rollNumber,
                   students[i].name,
                   students[i].branch,
                   students[i].semester,
                   "Not Allocated");
        }
    }
    printf("================================================================================\n");
}
