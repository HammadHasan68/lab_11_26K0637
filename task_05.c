#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

struct Seat {
    char *studentName;      /* allocated to the exact length of the name */
    char rollNumber[15];
    char seatNumber[12];
    int hallNumber;
};

/* Reads one line and removes the newline. Returns 0 when input has ended. */
int getLine(char *buf, int size) {
    if (fgets(buf, size, stdin) == NULL)
        return 0;
    buf[strcspn(buf, "\n")] = '\0';
    return 1;
}

/* Roll numbers must be 6 to 12 characters, all letters or digits */
int isValidRoll(const char *roll) {
    int len = strlen(roll);

    if (len < 6 || len > 12)
        return 0;

    for (int i = 0; i < len; i++) {
        if (!isalnum((unsigned char)roll[i]))
            return 0;
    }
    return 1;
}

/* Converts a string to upper case, so comparisons ignore case */
void toUpperStr(char *s) {
    for (int i = 0; s[i] != '\0'; i++)
        s[i] = toupper((unsigned char)s[i]);
}

/* Returns the index of the roll number, or -1 if it is not found */
int findIndex(struct Seat *seats, int count, const char *roll) {
    for (int i = 0; i < count; i++) {
        if (strcmp(seats[i].rollNumber, roll) == 0)
            return i;
    }
    return -1;
}

/* Bubble sort by roll number. Swaps whole structures. */
void sortByRoll(struct Seat *seats, int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - 1 - i; j++) {
            if (strcmp(seats[j].rollNumber, seats[j + 1].rollNumber) > 0) {
                struct Seat temp = seats[j];
                seats[j] = seats[j + 1];
                seats[j + 1] = temp;
            }
        }
    }
}

/* Gives every student a hall and a seat, filling each hall before the next */
void generateSeats(struct Seat *seats, int count, int capacity) {
    for (int i = 0; i < count; i++) {
        seats[i].hallNumber = i / capacity + 1;
        sprintf(seats[i].seatNumber, "H%d-S%02d", seats[i].hallNumber, i % capacity + 1);
    }
}

void addStudent(struct Seat **seats, int *count, int capacity) {
    char roll[100], name[100];

    printf("Roll number: ");
    if (!getLine(roll, sizeof roll))
        return;
    toUpperStr(roll);

    if (!isValidRoll(roll)) {
        printf("Invalid roll number. Use 6 to 12 letters or digits.\n");
        return;
    }
    if (findIndex(*seats, *count, roll) != -1) {
        printf("That roll number is already registered.\n");
        return;
    }

    printf("Student name: ");
    getLine(name, sizeof name);
    if (strlen(name) == 0) {
        printf("Name cannot be empty.\n");
        return;
    }

    /* Make room for one more student */
    struct Seat *grown = realloc(*seats, (*count + 1) * sizeof(struct Seat));
    if (grown == NULL) {
        printf("Memory allocation failed.\n");
        return;
    }
    *seats = grown;

    struct Seat *s = &(*seats)[*count];
    s->studentName = malloc(strlen(name) + 1);
    if (s->studentName == NULL) {
        printf("Memory allocation failed.\n");
        return;
    }
    strcpy(s->studentName, name);
    strcpy(s->rollNumber, roll);
    s->seatNumber[0] = '\0';
    s->hallNumber = 0;
    (*count)++;

    sortByRoll(*seats, *count);
    generateSeats(*seats, *count, capacity);
    printf("Student added.\n");
}

void removeStudent(struct Seat **seats, int *count, int capacity) {
    char roll[100];

    printf("Roll number to remove: ");
    if (!getLine(roll, sizeof roll))
        return;
    toUpperStr(roll);

    int idx = findIndex(*seats, *count, roll);
    if (idx == -1) {
        printf("Student not found.\n");
        return;
    }

    free((*seats)[idx].studentName);

    /* Shift the records after idx one place to the left */
    for (int i = idx; i < *count - 1; i++)
        (*seats)[i] = (*seats)[i + 1];
    (*count)--;

    /* Shrink the array */
    if (*count == 0) {
        free(*seats);
        *seats = NULL;
    } else {
        struct Seat *shrunk = realloc(*seats, *count * sizeof(struct Seat));
        if (shrunk != NULL)
            *seats = shrunk;
    }

    generateSeats(*seats, *count, capacity);
    printf("Student removed and seats regenerated.\n");
}

void searchStudent(struct Seat *seats, int count) {
    char roll[100];

    printf("Roll number to search: ");
    if (!getLine(roll, sizeof roll))
        return;
    toUpperStr(roll);

    int idx = findIndex(seats, count, roll);
    if (idx == -1) {
        printf("Student not found.\n");
        return;
    }
    printf("%s - %s - Hall %d, Seat %s\n",
           seats[idx].rollNumber, seats[idx].studentName,
           seats[idx].hallNumber, seats[idx].seatNumber);
}

/* Prints the plan hall by hall */
void printPlan(struct Seat *seats, int count) {
    if (count == 0) {
        printf("No students registered.\n");
        return;
    }

    int lastHall = seats[count - 1].hallNumber;
    for (int hall = 1; hall <= lastHall; hall++) {
        printf("\n--- Hall %d ---\n", hall);
        printf("%-12s %-30s %-10s\n", "Roll", "Name", "Seat");
        for (int i = 0; i < count; i++) {
            if (seats[i].hallNumber == hall)
                printf("%-12s %-30s %-10s\n",
                    seats[i].rollNumber, seats[i].studentName, seats[i].seatNumber);
        }
    }
}

int main(void) {
    char line[100];
    int capacity, choice;
    int count = 0;
    struct Seat *seats = NULL;

    printf("Seats per hall: ");
    if (!getLine(line, sizeof line))
        return 0;
    capacity = atoi(line);
    if (capacity <= 0) {
        printf("Seats per hall must be greater than zero.\n");
        return 1;
    }

    do {
        printf("\n1. Add student\n2. Remove student\n3. Search student\n");
        printf("4. Show seating plan\n0. Exit\nChoice: ");
        if (!getLine(line, sizeof line))
            break;
        choice = atoi(line);

        switch (choice) {
            case 1: addStudent(&seats, &count, capacity);  break;
            case 2: removeStudent(&seats, &count, capacity); break;
            case 3: searchStudent(seats, count);           break;
            case 4: printPlan(seats, count);               break;
            case 0: break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 0);

    /* Free each name, then the array */
    for (int i = 0; i < count; i++)
        free(seats[i].studentName);
    free(seats);

    printf("Goodbye.\n");
    return 0;
}