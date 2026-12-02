#include <stdio.h>

#define MAX_ROWS 50
#define MAX_COLS 50

struct Room {
    int roomId;
    int rows;
    int cols;
    int seats[MAX_ROWS][MAX_COLS];
};

/* Calculates and displays vacant and occupied seats */
void analyzeVacantSeats(struct Room rooms[], int numRooms) {
    if (numRooms <= 0) {
        printf("\n  [Error] Please initialize rooms first (Option 1).\n");
        return;
    }

    int totalSeats = 0;
    int totalOccupied = 0;

    printf("\n====================================================================\n");
    printf("                      VACANT SEAT ANALYSIS\n");
    printf("====================================================================\n");
    printf("%-10s %-12s %-12s %-12s %-12s\n",
           "Room", "Total", "Occupied", "Vacant", "Vacancy %");
    printf("--------------------------------------------------------------------\n");

    for (int r = 0; r < numRooms; r++) {
        int roomTotal = rooms[r].rows * rooms[r].cols;
        int roomOccupied = 0;

        for (int i = 0; i < rooms[r].rows; i++) {
            for (int j = 0; j < rooms[r].cols; j++) {
                if (rooms[r].seats[i][j] != 0) {
                    roomOccupied++;
                }
            }
        }

        int roomVacant = roomTotal - roomOccupied;
        float roomVacPct = (roomVacant * 100.0f) / roomTotal;

        printf("Room %-5d %-12d %-12d %-12d %.2f%%\n",
               rooms[r].roomId, roomTotal, roomOccupied, roomVacant, roomVacPct);

        totalSeats += roomTotal;
        totalOccupied += roomOccupied;
    }

    int totalVacant = totalSeats - totalOccupied;
    float occPct = (totalOccupied * 100.0f) / totalSeats;
    float vacPct = (totalVacant * 100.0f) / totalSeats;

    printf("--------------------------------------------------------------------\n");
    printf("TOTAL      %-12d %-12d %-12d %.2f%%\n",
           totalSeats, totalOccupied, totalVacant, vacPct);
    printf("====================================================================\n");
    printf("  Overall Occupancy : %.2f%%\n", occPct);
    printf("  Overall Vacancy   : %.2f%%\n", vacPct);
    printf("====================================================================\n");
}
