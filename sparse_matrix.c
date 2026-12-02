#include <stdio.h>
#include <stdlib.h>

#define MAX_ROWS 50
#define MAX_COLS 50
struct Room {
    int roomId;
    int rows;
    int cols;
    int seats[MAX_ROWS][MAX_COLS];
};

struct Triplet {
    int row;
    int col;
    int value; /* Student Roll Number */
};

/* Converts a room's 2D matrix into Triplet form and displays memory comparison */
void displaySparseMatrixRepresentation(struct Room rooms[], int numRooms) {
    if (numRooms <= 0) {
        printf("\n  [Error] Please initialize rooms first (Option 1).\n");
        return;
    }

    size_t totalOriginalBytes = 0;
    size_t totalSparseBytes = 0;
    int totalCells = 0;
    int totalNonZero = 0;

    printf("\n====================================================================\n");
    printf("              SPARSE MATRIX REPRESENTATION (TRIPLET FORM)\n");
    printf("====================================================================\n");

    for (int r = 0; r < numRooms; r++) {
        struct Triplet *triplets;
        int k = 0;

        for (int i = 0; i < rooms[r].rows; i++) {
            for (int j = 0; j < rooms[r].cols; j++) {
                if (rooms[r].seats[i][j] != 0) {
                    k++;
                }
            }
        }

        triplets = k > 0 ? malloc((size_t)k * sizeof(*triplets)) : NULL;
        if (k > 0 && triplets == NULL) {
            printf("\n  [Error] Could not allocate sparse data for Room %d.\n", rooms[r].roomId);
            return;
        }

        /* Store only non-zero seats in the allocated triplet array. */
        k = 0;
        for (int i = 0; i < rooms[r].rows; i++) {
            for (int j = 0; j < rooms[r].cols; j++) {
                if (rooms[r].seats[i][j] != 0) {
                    triplets[k].row = i;
                    triplets[k].col = j;
                    triplets[k].value = rooms[r].seats[i][j];
                    k++;
                }
            }
        }

        printf("\n--- Room %d (%d x %d) ---\n", rooms[r].roomId, rooms[r].rows, rooms[r].cols);

        /* Step 2: Print Original 2D Matrix */
        printf("Original 2D Matrix (0 = Vacant, Roll No = Occupied):\n");
        for (int i = 0; i < rooms[r].rows; i++) {
            printf("  ");
            for (int j = 0; j < rooms[r].cols; j++) {
                printf("%-6d", rooms[r].seats[i][j]);
            }
            printf("\n");
        }

        /* Step 3: Print Sparse Matrix Triplets */
        printf("\nSparse Matrix Triplets (Total Non-Zero = %d):\n", k);
        printf("  %-8s %-8s %-10s\n", "Row", "Col", "Value (Roll No)");
        printf("  ------------------------------\n");
        if (k == 0) {
            printf("  (No occupied seats - all elements are 0)\n");
        } else {
            for (int t = 0; t < k; t++) {
                printf("  %-8d %-8d %-10d\n",
                       triplets[t].row, triplets[t].col, triplets[t].value);
            }
        }

        /* Step 4: Memory Comparison */
        size_t origBytes = (size_t)rooms[r].rows * (size_t)rooms[r].cols * sizeof(int);
        size_t sparseBytes = (size_t)k * sizeof(struct Triplet);

        printf("\n  Memory Comparison (Room %d):\n", rooms[r].roomId);
        printf("    Original 2D Matrix : %zu bytes\n", origBytes);
        printf("    Sparse Triplets    : %zu bytes\n", sparseBytes);

        totalOriginalBytes += origBytes;
        totalSparseBytes += sparseBytes;
        totalCells += rooms[r].rows * rooms[r].cols;
        totalNonZero += k;
        free(triplets);
    }

    printf("\n====================================================================\n");
    printf("  OVERALL SPARSE MATRIX SUMMARY\n");
    printf("====================================================================\n");
    printf("  Total Seats (Cells)    : %d\n", totalCells);
    printf("  Occupied (Non-Zero)    : %d\n", totalNonZero);
    printf("  Vacant (Zero)          : %d\n", totalCells - totalNonZero);
    printf("  Original 2D Memory     : %zu bytes\n", totalOriginalBytes);
    printf("  Sparse Triplet Memory  : %zu bytes\n", totalSparseBytes);
    if (totalSparseBytes < totalOriginalBytes) {
        printf("  Memory Saved           : %zu bytes\n", totalOriginalBytes - totalSparseBytes);
    }
    printf("  Note: Values compare matrix and triplet payload; allocator overhead is excluded.\n");
    printf("====================================================================\n");
}
