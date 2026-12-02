#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdlib.h>

/* Clears leftover characters from the input buffer */
static void clearBuffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

static int readInputLine(const char *prompt, char *line, size_t size) {
    size_t length;

    printf("%s", prompt);
    if (fgets(line, (int)size, stdin) == NULL) {
        printf("\n[Info] End of input. Exiting.\n");
        exit(EXIT_SUCCESS);
    }

    length = strlen(line);
    if (length > 0 && line[length - 1] == '\n') {
        line[--length] = '\0';
    } else if (!feof(stdin)) {
        int ch = getchar();
        if (ch != '\n' && ch != EOF) {
            clearBuffer();
            return 0;
        }
    }

    if (length > 0 && line[length - 1] == '\r') {
        line[--length] = '\0';
    }
    return 1;
}

/* Reads an integer safely; keeps asking if the user types letters */
int readInt(const char *prompt) {
    char line[128];
    char *end;
    long value;

    while (1) {
        if (!readInputLine(prompt, line, sizeof(line))) {
            printf("  [Error] Input is too long. Please try again.\n");
            continue;
        }

        errno = 0;
        value = strtol(line, &end, 10);
        while (isspace((unsigned char)*end)) {
            end++;
        }
        if (line != end && *end == '\0' && errno != ERANGE &&
            value >= INT_MIN && value <= INT_MAX) {
            return (int)value;
        }
        printf("  [Error] Please enter a valid whole number!\n");
    }
}

/* Reads an integer between minVal and maxVal */
int readIntInRange(const char *prompt, int minVal, int maxVal) {
    int num;
    while (1) {
        num = readInt(prompt);
        if (num >= minVal && num <= maxVal) {
            return num;
        }
        printf("  [Error] Enter a number between %d and %d.\n", minVal, maxVal);
    }
}

/* Reads a positive integer (> 0) */
int readPositiveInt(const char *prompt) {
    int num;
    while (1) {
        num = readInt(prompt);
        if (num > 0) {
            return num;
        }
        printf("  [Error] Number must be greater than 0.\n");
    }
}

/* Reads a non-empty string safely */
void readString(const char *prompt, char *str, int maxLen) {
    if (maxLen <= 1) {
        printf("  [Error] String buffer is too small.\n");
        return;
    }

    str[0] = '\0';
    while (1) {
        if (!readInputLine(prompt, str, (size_t)maxLen)) {
            printf("  [Error] Input is too long. Please try again.\n");
            continue;
        }
        if (str[0] != '\0') {
            return;
        }
        printf("  [Error] Input cannot be empty!\n");
    }
}
