#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Reading {
    int hour;
    int minute;
    float temperature;
};

/* Reads one line and removes the newline. Returns 0 when input has ended. */
int getLine(char *buf, int size) {
    if (fgets(buf, size, stdin) == NULL)
        return 0;
    buf[strcspn(buf, "\n")] = '\0';
    return 1;
}

/* Returns 1 if the time is valid (hour 0-23, minute 0-59) */
int isValidTime(int hour, int minute) {
    return hour >= 0 && hour <= 23 && minute >= 0 && minute <= 59;
}

/* Returns 1 if the new reading is not earlier than the last one */
int isAfterLast(struct Reading *readings, int count, int hour, int minute) {
    if (count == 0)
        return 1;
    int last = readings[count - 1].hour * 60 + readings[count - 1].minute;
    int now = hour * 60 + minute;
    return now >= last;
}

/* Adds one reading at the end of the array, growing it with realloc */
void addReading(struct Reading **readings, int *count) {
    char line[100];
    int hour, minute;
    float temp;

    printf("Hour (0-23): ");
    if (!getLine(line, sizeof line)) return;
    hour = atoi(line);

    printf("Minute (0-59): ");
    if (!getLine(line, sizeof line)) return;
    minute = atoi(line);

    if (!isValidTime(hour, minute)) {
        printf("Invalid time.\n");
        return;
    }
    if (!isAfterLast(*readings, *count, hour, minute)) {
        printf("Rejected: this time is earlier than the previous reading.\n");
        return;
    }

    printf("Temperature (C): ");
    if (!getLine(line, sizeof line)) return;
    temp = (float)atof(line);

    struct Reading *grown = realloc(*readings, (*count + 1) * sizeof(struct Reading));
    if (grown == NULL) {
        printf("Memory allocation failed.\n");
        return;
    }
    *readings = grown;

    (*readings)[*count].hour = hour;
    (*readings)[*count].minute = minute;
    (*readings)[*count].temperature = temp;
    (*count)++;
    printf("Reading added.\n");
}

/* Removes the reading at a chosen position, shrinking the array with realloc */
void deleteReading(struct Reading **readings, int *count) {
    char line[100];
    int pos;

    if (*count == 0) {
        printf("No readings to delete.\n");
        return;
    }

    printf("Reading number to delete (1-%d): ", *count);
    if (!getLine(line, sizeof line)) return;
    pos = atoi(line);

    if (pos < 1 || pos > *count) {
        printf("Invalid number.\n");
        return;
    }

    /* Shift the later readings one place to the left */
    for (int i = pos - 1; i < *count - 1; i++)
        (*readings)[i] = (*readings)[i + 1];
    (*count)--;

    if (*count == 0) {
        free(*readings);
        *readings = NULL;
    } else {
        struct Reading *shrunk = realloc(*readings, *count * sizeof(struct Reading));
        if (shrunk != NULL)
            *readings = shrunk;
    }
    printf("Reading deleted.\n");
}

/* Prints the highest and lowest temperature with their times */
void showExtremes(struct Reading *readings, int count) {
    int hi = 0, lo = 0;

    for (int i = 1; i < count; i++) {
        if (readings[i].temperature > readings[hi].temperature)
            hi = i;
        if (readings[i].temperature < readings[lo].temperature)
            lo = i;
    }

    printf("Highest: %.1f C at %02d:%02d\n",
           readings[hi].temperature, readings[hi].hour, readings[hi].minute);
    printf("Lowest:  %.1f C at %02d:%02d\n",
           readings[lo].temperature, readings[lo].hour, readings[lo].minute);
}

/* Counts readings above the high threshold and below the low threshold */
void countAlerts(struct Reading *readings, int count, float high, float low) {
    int highCount = 0, lowCount = 0;

    for (int i = 0; i < count; i++) {
        if (readings[i].temperature > high)
            highCount++;
        if (readings[i].temperature < low)
            lowCount++;
    }

    printf("Readings above %.1f C (high alert): %d\n", high, highCount);
    printf("Readings below %.1f C (low alert): %d\n", low, lowCount);
}

/* Average temperature and the range (highest minus lowest) */
void showAverageAndRange(struct Reading *readings, int count) {
    float sum = 0, hi, lo;

    hi = lo = readings[0].temperature;
    for (int i = 0; i < count; i++) {
        sum += readings[i].temperature;
        if (readings[i].temperature > hi) hi = readings[i].temperature;
        if (readings[i].temperature < lo) lo = readings[i].temperature;
    }

    printf("Average temperature: %.2f C\n", sum / count);
    printf("Temperature range: %.1f C\n", hi - lo);
}

/* Reports every pair of consecutive readings that differ by more than 5 C */
void showSuddenChanges(struct Reading *readings, int count) {
    int found = 0;

    for (int i = 1; i < count; i++) {
        float change = readings[i].temperature - readings[i - 1].temperature;
        if (change < 0)
            change = -change;

        if (change > 5) {
            printf("Sudden change of %.1f C between %02d:%02d and %02d:%02d\n",
                   change,
                   readings[i - 1].hour, readings[i - 1].minute,
                   readings[i].hour, readings[i].minute);
            found = 1;
        }
    }
    if (!found)
        printf("No sudden changes.\n");
}

/* Longest run of consecutive readings above the high threshold */
void showLongestAlert(struct Reading *readings, int count, float high) {
    int best = 0, run = 0, endIndex = -1;

    for (int i = 0; i < count; i++) {
        if (readings[i].temperature > high) {
            run++;
            if (run > best) {
                best = run;
                endIndex = i;
            }
        } else {
            run = 0;
        }
    }

    if (best == 0) {
        printf("No high alert periods.\n");
        return;
    }

    int startIndex = endIndex - best + 1;
    printf("Longest high alert: %d readings, from %02d:%02d to %02d:%02d\n",
           best,
           readings[startIndex].hour, readings[startIndex].minute,
           readings[endIndex].hour, readings[endIndex].minute);
}

/* Prints every reading with its number, then the summary results */
void showReport(struct Reading *readings, int count, float high, float low) {
    if (count == 0) {
        printf("No readings recorded.\n");
        return;
    }

    printf("\n===== Readings =====\n");
    for (int i = 0; i < count; i++)
        printf("%d. %02d:%02d  %.1f C\n", i + 1,
               readings[i].hour, readings[i].minute, readings[i].temperature);

    printf("\n===== Summary =====\n");
    showExtremes(readings, count);
    countAlerts(readings, count, high, low);
    showAverageAndRange(readings, count);
    showSuddenChanges(readings, count);
    showLongestAlert(readings, count, high);
}

int main(void) {
    char line[100];
    float high, low;
    int count = 0, choice;
    struct Reading *readings = NULL;

    printf("High alert threshold (C): ");
    if (!getLine(line, sizeof line)) return 0;
    high = (float)atof(line);

    printf("Low alert threshold (C): ");
    if (!getLine(line, sizeof line)) return 0;
    low = (float)atof(line);

    do {
        printf("\n1. Add reading\n2. Delete reading\n3. Show report\n0. Exit\nChoice: ");
        if (!getLine(line, sizeof line))
            break;
        choice = atoi(line);

        switch (choice) {
            case 1: addReading(&readings, &count);             break;
            case 2: deleteReading(&readings, &count);          break;
            case 3: showReport(readings, count, high, low);    break;
            case 0: break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 0);

    free(readings);
    return 0;
}