#include <stdio.h>

#define MAX_ROWS 50
#define MAX_COLS 50

struct Room {
    int roomId;
    int rows;
    int cols;
    int seats[MAX_ROWS][MAX_COLS];
};

int readIntInRange(const char *prompt, int minVal, int maxVal);

/* Displays one room's 2D seating grid */
void displaySingleRoom(struct Room room) {
    printf("\n============================================================\n");
    printf("  ROOM %d SEATING ARRANGEMENT (%d Rows x %d Columns)\n",
           room.roomId, room.rows, room.cols);
    printf("  Legend: [X] = Occupied   [ ] = Vacant\n");
    printf("============================================================\n");

    printf("      ");
    for (int j = 0; j < room.cols; j++) {
        printf("C%-3d", j + 1);
    }
    printf("\n");

    for (int i = 0; i < room.rows; i++) {
        printf("R%-3d  ", i + 1);
        for (int j = 0; j < room.cols; j++) {
            if (room.seats[i][j] != 0) {
                printf("[X] ");
            } else {
                printf("[ ] ");
            }
        }
        printf("\n");
    }
    printf("============================================================\n");
}

/* Displays all rooms */
void displayCompleteArrangement(struct Room rooms[], int numRooms) {
    if (numRooms <= 0) {
        printf("\n  [Error] Please initialize rooms first (Option 1).\n");
        return;
    }

    for (int r = 0; r < numRooms; r++) {
        displaySingleRoom(rooms[r]);
    }
}

/* Displays a specific room chosen by the user */
void displayRoomWiseArrangement(struct Room rooms[], int numRooms) {
    if (numRooms <= 0) {
        printf("\n  [Error] Please initialize rooms first (Option 1).\n");
        return;
    }

    printf("\nAvailable Rooms: 1 to %d\n", numRooms);
    int roomNum = readIntInRange("Enter Room Number: ", 1, numRooms);
    displaySingleRoom(rooms[roomNum - 1]);
}
