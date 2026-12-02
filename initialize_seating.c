#include <stdio.h>

#define MAX_ROOMS 20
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

int readIntInRange(const char *prompt, int minVal, int maxVal);

/* Initializes examination rooms and sets all seats to 0 (vacant) */
void initializeSeating(struct Room rooms[], int *numRooms, struct Student students[], int numStudents) {
    int r, i, j;

    if (*numRooms > 0) {
        printf("\n  [Note] Previous seating arrangement will be reset.\n");
        for (i = 0; i < numStudents; i++) {
            students[i].isAllocated = 0;
            students[i].roomIndex = -1;
            students[i].row = -1;
            students[i].col = -1;
        }
    }

    *numRooms = readIntInRange("\nEnter number of examination rooms (1 - 20): ", 1, MAX_ROOMS);

    for (r = 0; r < *numRooms; r++) {
        printf("\n--- Room %d Configuration ---\n", r + 1);
        rooms[r].roomId = r + 1;
        rooms[r].rows = readIntInRange("  Enter number of rows (1 - 50): ", 1, MAX_ROWS);
        rooms[r].cols = readIntInRange("  Enter number of columns (1 - 50): ", 1, MAX_COLS);

        /* Set all seats in this room to 0 (vacant) */
        for (i = 0; i < rooms[r].rows; i++) {
            for (j = 0; j < rooms[r].cols; j++) {
                rooms[r].seats[i][j] = 0;
            }
        }

        printf("  [Success] Room %d initialized (%d x %d = %d seats).\n",
               rooms[r].roomId, rooms[r].rows, rooms[r].cols,
               rooms[r].rows * rooms[r].cols);
    }

    printf("\n[Success] All %d room(s) initialized!\n", *numRooms);
}
