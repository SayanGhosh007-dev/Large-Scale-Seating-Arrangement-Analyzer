#include <stdio.h>

#define MAX_ROOMS 20
#define MAX_ROWS 50
#define MAX_COLS 50
#define MAX_STUDENTS 500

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

/* Function declarations from other .c files (no .h files used) */
void displayMenu(void);
int readIntInRange(const char *prompt, int minVal, int maxVal);
void initializeSeating(struct Room rooms[], int *numRooms, struct Student students[], int numStudents);
void addStudent(struct Student students[], int *numStudents);
void displayAllStudents(struct Student students[], int numStudents);
void allocateSeatsAutomatically(struct Room rooms[], int numRooms, struct Student students[], int numStudents);
void searchStudent(struct Student students[], int numStudents);
void displayCompleteArrangement(struct Room rooms[], int numRooms);
void displayRoomWiseArrangement(struct Room rooms[], int numRooms);
void analyzeVacantSeats(struct Room rooms[], int numRooms);
void generateSeatingStatistics(struct Room rooms[], int numRooms, struct Student students[], int numStudents);
void displaySparseMatrixRepresentation(struct Room rooms[], int numRooms);
void saveSeatingData(struct Room rooms[], int numRooms, struct Student students[], int numStudents);
void loadSeatingData(struct Room rooms[], int *numRooms, struct Student students[], int *numStudents);

int main(void) {
    struct Room rooms[MAX_ROOMS];
    int numRooms = 0;

    struct Student students[MAX_STUDENTS];
    int numStudents = 0;

    int choice;

    while (1) {
        displayMenu();
        choice = readIntInRange("Enter your choice (1 - 13): ", 1, 13);

        switch (choice) {
            case 1:
                initializeSeating(rooms, &numRooms, students, numStudents);
                break;
            case 2:
                addStudent(students, &numStudents);
                break;
            case 3:
                displayAllStudents(students, numStudents);
                break;
            case 4:
                allocateSeatsAutomatically(rooms, numRooms, students, numStudents);
                break;
            case 5:
                searchStudent(students, numStudents);
                break;
            case 6:
                displayCompleteArrangement(rooms, numRooms);
                break;
            case 7:
                displayRoomWiseArrangement(rooms, numRooms);
                break;
            case 8:
                analyzeVacantSeats(rooms, numRooms);
                break;
            case 9:
                generateSeatingStatistics(rooms, numRooms, students, numStudents);
                break;
            case 10:
                displaySparseMatrixRepresentation(rooms, numRooms);
                break;
            case 11:
                saveSeatingData(rooms, numRooms, students, numStudents);
                break;
            case 12:
                loadSeatingData(rooms, &numRooms, students, &numStudents);
                break;
            case 13:
                printf("\nThank you for using Large-Scale Seating Arrangement Analyzer!\n");
                return 0;
        }
    }

    return 0;
}
