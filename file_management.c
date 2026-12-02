#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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

static int readLine(FILE *fp, char *line, size_t size) {
    size_t length;

    if (fgets(line, (int)size, fp) == NULL) {
        return 0;
    }

    length = strlen(line);
    if (length > 0 && line[length - 1] == '\n') {
        line[--length] = '\0';
    } else if (!feof(fp)) {
        int ch;
        while ((ch = fgetc(fp)) != '\n' && ch != EOF) {
        }
        return 0;
    }

    if (length > 0 && line[length - 1] == '\r') {
        line[--length] = '\0';
    }
    return 1;
}

static int parseInteger(char **cursor, int *value) {
    char *end;
    long parsed;

    while (isspace((unsigned char)**cursor)) {
        (*cursor)++;
    }
    errno = 0;
    parsed = strtol(*cursor, &end, 10);
    if (end == *cursor || errno == ERANGE ||
        parsed < INT_MIN || parsed > INT_MAX) {
        return 0;
    }

    *value = (int)parsed;
    *cursor = end;
    return 1;
}

static int parseDelimitedInteger(char **cursor, char delimiter, int *value) {
    if (!parseInteger(cursor, value) || **cursor != delimiter) {
        return 0;
    }
    (*cursor)++;
    return 1;
}

static int parseTextField(char **cursor, char delimiter, char *value, size_t size) {
    char *end = strchr(*cursor, delimiter);
    size_t length;

    if (end == NULL) {
        return 0;
    }
    length = (size_t)(end - *cursor);
    if (length == 0 || length >= size) {
        return 0;
    }

    memcpy(value, *cursor, length);
    value[length] = '\0';
    *cursor = end + 1;
    return 1;
}

static int parseStudentLine(char *line, struct Student *student) {
    char *cursor = line;

    if (!parseDelimitedInteger(&cursor, '|', &student->rollNumber) ||
        !parseTextField(&cursor, '|', student->name, sizeof(student->name)) ||
        !parseTextField(&cursor, '|', student->branch, sizeof(student->branch)) ||
        !parseDelimitedInteger(&cursor, '|', &student->semester) ||
        !parseDelimitedInteger(&cursor, '|', &student->isAllocated) ||
        !parseDelimitedInteger(&cursor, '|', &student->roomIndex) ||
        !parseDelimitedInteger(&cursor, '|', &student->row) ||
        !parseInteger(&cursor, &student->col)) {
        return 0;
    }

    while (isspace((unsigned char)*cursor)) {
        cursor++;
    }
    return *cursor == '\0';
}

static int parseIntegerLine(char *line, int *values, int count) {
    char *cursor = line;
    int i;

    for (i = 0; i < count; i++) {
        if (!parseInteger(&cursor, &values[i])) {
            return 0;
        }
    }
    while (isspace((unsigned char)*cursor)) {
        cursor++;
    }
    return *cursor == '\0';
}

static int hasOnlyWhitespaceRemaining(FILE *fp) {
    int ch;

    while ((ch = fgetc(fp)) != EOF) {
        if (!isspace((unsigned char)ch)) {
            return 0;
        }
    }
    return !ferror(fp);
}

/* Saves student records and room seating matrices to text files */
void saveSeatingData(struct Room rooms[], int numRooms, struct Student students[], int numStudents) {
    FILE *fp1 = fopen("data/students.txt", "w");
    FILE *fp2;
    int failed = 0;

    if (fp1 == NULL) {
        printf("\n  [Error] Could not open 'data/students.txt' for writing.\n");
        return;
    }

    if (fprintf(fp1, "%d\n", numStudents) < 0) {
        failed = 1;
    }
    for (int i = 0; i < numStudents && !failed; i++) {
        if (fprintf(fp1, "%d|%s|%s|%d|%d|%d|%d|%d\n",
                    students[i].rollNumber,
                    students[i].name,
                    students[i].branch,
                    students[i].semester,
                    students[i].isAllocated,
                    students[i].roomIndex,
                    students[i].row,
                    students[i].col) < 0) {
            failed = 1;
        }
    }
    if (fclose(fp1) != 0) {
        failed = 1;
    }
    if (failed) {
        printf("\n  [Error] Failed while writing 'data/students.txt'.\n");
        return;
    }

    fp2 = fopen("data/seating_data.txt", "w");
    if (fp2 == NULL) {
        printf("\n  [Error] Could not open 'data/seating_data.txt' for writing.\n");
        return;
    }

    if (fprintf(fp2, "%d\n", numRooms) < 0) {
        failed = 1;
    }
    for (int r = 0; r < numRooms && !failed; r++) {
        if (fprintf(fp2, "%d %d %d\n", rooms[r].roomId, rooms[r].rows, rooms[r].cols) < 0) {
            failed = 1;
            break;
        }
        for (int i = 0; i < rooms[r].rows && !failed; i++) {
            for (int j = 0; j < rooms[r].cols; j++) {
                if (fprintf(fp2, "%d ", rooms[r].seats[i][j]) < 0) {
                    failed = 1;
                    break;
                }
            }
            if (!failed && fputc('\n', fp2) == EOF) {
                failed = 1;
            }
        }
    }
    if (fclose(fp2) != 0) {
        failed = 1;
    }
    if (failed) {
        printf("\n  [Error] Failed while writing 'data/seating_data.txt'.\n");
        return;
    }

    printf("\n  [Success] Saved %d student(s) and %d room(s) to 'data/' folder.\n",
           numStudents, numRooms);
}

/* Loads both files into temporary state and commits only after validation */
void loadSeatingData(struct Room rooms[], int *numRooms, struct Student students[], int *numStudents) {
    FILE *fp1 = fopen("data/students.txt", "r");
    FILE *fp2 = fopen("data/seating_data.txt", "r");
    struct Room loadedRooms[MAX_ROOMS];
    struct Student loadedStudents[MAX_STUDENTS];
    char line[1024];
    int values[3];
    int countStudents;
    int countRooms;
    int allocatedStudents = 0;
    int occupiedSeats = 0;

    if (fp1 == NULL || fp2 == NULL) {
        if (fp1 != NULL) fclose(fp1);
        if (fp2 != NULL) fclose(fp2);
        printf("\n  [Error] Saved files not found in 'data/' folder.\n");
        return;
    }

    if (!readLine(fp1, line, sizeof(line)) ||
        !parseIntegerLine(line, &countStudents, 1) ||
        countStudents < 0 || countStudents > MAX_STUDENTS) {
        printf("\n  [Error] Invalid 'data/students.txt' file.\n");
        goto invalid_students;
    }

    for (int i = 0; i < countStudents; i++) {
        if (!readLine(fp1, line, sizeof(line)) ||
            !parseStudentLine(line, &loadedStudents[i]) ||
            loadedStudents[i].rollNumber <= 0 ||
            loadedStudents[i].semester < 1 || loadedStudents[i].semester > 8 ||
            (loadedStudents[i].isAllocated != 0 && loadedStudents[i].isAllocated != 1)) {
            printf("\n  [Error] Invalid student record %d in 'data/students.txt'.\n", i + 1);
            goto invalid_students;
        }
        for (int previous = 0; previous < i; previous++) {
            if (loadedStudents[previous].rollNumber == loadedStudents[i].rollNumber) {
                printf("\n  [Error] Duplicate roll number in 'data/students.txt'.\n");
                goto invalid_students;
            }
        }
    }
    if (!hasOnlyWhitespaceRemaining(fp1)) {
        printf("\n  [Error] Unexpected extra data in 'data/students.txt'.\n");
        goto invalid_students;
    }
    fclose(fp1);
    fp1 = NULL;

    if (!readLine(fp2, line, sizeof(line)) ||
        !parseIntegerLine(line, &countRooms, 1) ||
        countRooms < 0 || countRooms > MAX_ROOMS) {
        printf("\n  [Error] Invalid 'data/seating_data.txt' file.\n");
        goto invalid_rooms;
    }

    for (int r = 0; r < countRooms; r++) {
        if (!readLine(fp2, line, sizeof(line)) ||
            !parseIntegerLine(line, values, 3) ||
            values[0] <= 0 || values[1] < 1 || values[1] > MAX_ROWS ||
            values[2] < 1 || values[2] > MAX_COLS) {
            printf("\n  [Error] Invalid room configuration %d in 'data/seating_data.txt'.\n", r + 1);
            goto invalid_rooms;
        }

        loadedRooms[r].roomId = values[0];
        loadedRooms[r].rows = values[1];
        loadedRooms[r].cols = values[2];
        for (int previous = 0; previous < r; previous++) {
            if (loadedRooms[previous].roomId == loadedRooms[r].roomId) {
                printf("\n  [Error] Duplicate room ID in 'data/seating_data.txt'.\n");
                goto invalid_rooms;
            }
        }

        for (int i = 0; i < loadedRooms[r].rows; i++) {
            if (!readLine(fp2, line, sizeof(line)) ||
                !parseIntegerLine(line, loadedRooms[r].seats[i], loadedRooms[r].cols)) {
                printf("\n  [Error] Invalid seat row in room %d.\n", loadedRooms[r].roomId);
                goto invalid_rooms;
            }
            for (int j = 0; j < loadedRooms[r].cols; j++) {
                if (loadedRooms[r].seats[i][j] < 0) {
                    printf("\n  [Error] Invalid negative roll number in room %d.\n", loadedRooms[r].roomId);
                    goto invalid_rooms;
                }
                if (loadedRooms[r].seats[i][j] != 0) {
                    occupiedSeats++;
                }
            }
        }
    }
    if (!hasOnlyWhitespaceRemaining(fp2)) {
        printf("\n  [Error] Unexpected extra data in 'data/seating_data.txt'.\n");
        goto invalid_rooms;
    }
    fclose(fp2);
    fp2 = NULL;

    for (int i = 0; i < countStudents; i++) {
        struct Student *student = &loadedStudents[i];

        if (student->isAllocated) {
            if (student->roomIndex < 0 || student->roomIndex >= countRooms ||
                student->row < 0 || student->row >= loadedRooms[student->roomIndex].rows ||
                student->col < 0 || student->col >= loadedRooms[student->roomIndex].cols ||
                loadedRooms[student->roomIndex].seats[student->row][student->col] != student->rollNumber) {
                printf("\n  [Error] Student seat allocation does not match the room data.\n");
                return;
            }
            allocatedStudents++;
        } else if (student->roomIndex != -1 || student->row != -1 || student->col != -1) {
            printf("\n  [Error] Unallocated student has invalid seat coordinates.\n");
            return;
        }
    }
    if (occupiedSeats != allocatedStudents) {
        printf("\n  [Error] Room occupancy does not match student allocations.\n");
        return;
    }

    memcpy(rooms, loadedRooms, (size_t)countRooms * sizeof(loadedRooms[0]));
    memcpy(students, loadedStudents, (size_t)countStudents * sizeof(loadedStudents[0]));
    *numRooms = countRooms;
    *numStudents = countStudents;
    printf("\n  [Success] Loaded %d student(s) and %d room(s) from 'data/' folder.\n",
           *numStudents, *numRooms);
    return;

invalid_students:
    if (fp1 != NULL) fclose(fp1);
    if (fp2 != NULL) fclose(fp2);
    return;

invalid_rooms:
    if (fp1 != NULL) fclose(fp1);
    if (fp2 != NULL) fclose(fp2);
}
