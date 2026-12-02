#include <stdio.h>

#define MAX_ROWS 50
#define MAX_COLS 50

struct Room {
    int roomId;
    int rows;
    int cols;
    int seats[MAX_ROWS][MAX_COLS];
};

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

/* Automatically assigns unallocated students to the first available vacant seat */
void allocateSeatsAutomatically(struct Room rooms[], int numRooms, struct Student students[], int numStudents) {
    if (numRooms <= 0) {
        printf("\n  [Error] Please initialize rooms first (Option 1).\n");
        return;
    }
    if (numStudents <= 0) {
        printf("\n  [Error] Please add students first (Option 2).\n");
        return;
    }

    int newlyAllocated = 0;
    int alreadyAllocated = 0;
    int unallocated = 0;

    for (int s = 0; s < numStudents; s++) {
        if (students[s].isAllocated == 1) {
            alreadyAllocated++;
            continue;
        }

        int assigned = 0;
        for (int r = 0; r < numRooms && assigned == 0; r++) {
            for (int i = 0; i < rooms[r].rows && assigned == 0; i++) {
                for (int j = 0; j < rooms[r].cols && assigned == 0; j++) {
                    if (rooms[r].seats[i][j] == 0) {
                        rooms[r].seats[i][j] = students[s].rollNumber;
                        students[s].isAllocated = 1;
                        students[s].roomIndex = r;
                        students[s].row = i;
                        students[s].col = j;
                        assigned = 1;
                        newlyAllocated++;
                    }
                }
            }
        }

        if (assigned == 0) {
            unallocated++;
        }
    }

    printf("\n============================================================\n");
    printf("               AUTOMATIC SEATING ALLOCATION SUMMARY\n");
    printf("============================================================\n");
    printf("  Total Students      : %d\n", numStudents);
    printf("  Already Allocated   : %d\n", alreadyAllocated);
    printf("  Newly Allocated     : %d\n", newlyAllocated);
    printf("  Unallocated (Full)  : %d\n", unallocated);
    printf("============================================================\n");

    if (unallocated > 0) {
        printf("  [Warning] Not enough seats for %d student(s)!\n", unallocated);
    } else {
        printf("  [Success] All students have been allocated seats.\n");
    }
}
