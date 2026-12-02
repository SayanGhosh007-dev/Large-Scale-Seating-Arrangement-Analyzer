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

/* Generates overall seating statistics */
void generateSeatingStatistics(struct Room rooms[], int numRooms, struct Student students[], int numStudents) {
    int totalCapacity = 0;
    int totalOccupied = 0;
    int allocatedStudents = 0;

    for (int s = 0; s < numStudents; s++) {
        if (students[s].isAllocated == 1) {
            allocatedStudents++;
        }
    }

    printf("\n============================================================\n");
    printf("                   SEATING STATISTICS REPORT\n");
    printf("============================================================\n");
    printf("  Total Registered Students : %d\n", numStudents);
    printf("  Total Allocated Students  : %d\n", allocatedStudents);
    printf("  Unallocated Students      : %d\n", numStudents - allocatedStudents);
    printf("  Total Examination Rooms   : %d\n", numRooms);

    if (numRooms <= 0) {
        printf("  [Info] No rooms initialized yet.\n");
        printf("============================================================\n");
        return;
    }

    printf("------------------------------------------------------------\n");
    printf("  Room-Wise Occupancy:\n");
    for (int r = 0; r < numRooms; r++) {
        int cap = rooms[r].rows * rooms[r].cols;
        int occ = 0;
        for (int i = 0; i < rooms[r].rows; i++) {
            for (int j = 0; j < rooms[r].cols; j++) {
                if (rooms[r].seats[i][j] != 0) {
                    occ++;
                }
            }
        }
        float util = (occ * 100.0f) / cap;
        printf("    Room %-3d : %d / %d occupied (%.2f%%)\n",
               rooms[r].roomId, occ, cap, util);
        totalCapacity += cap;
        totalOccupied += occ;
    }

    int totalVacant = totalCapacity - totalOccupied;
    float overallUtil = (totalOccupied * 100.0f) / totalCapacity;

    printf("------------------------------------------------------------\n");
    printf("  Total Seating Capacity    : %d\n", totalCapacity);
    printf("  Total Occupied Seats      : %d\n", totalOccupied);
    printf("  Total Vacant Seats        : %d\n", totalVacant);
    printf("  Overall Utilization       : %.2f%%\n", overallUtil);
    printf("============================================================\n");
}
