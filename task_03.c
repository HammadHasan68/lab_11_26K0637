#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

struct Character {
    char name[30];
    char classType;
    int health;
    int attack;
    int defense;
    int speed;
    float powerScore;
};

/* Reads a whole line and returns the integer in it. Asks again if it is not a number. */
int readInt(void) {
    char line[50];
    int value;

    while (1) {
        if (fgets(line, sizeof line, stdin) == NULL) {
            printf("\nNo input received. Program ended.\n");
            exit(1);
        }
        if (sscanf(line, "%d", &value) == 1)
            return value;
        printf("Please enter a whole number: ");
    }
}

void printRoster(struct Character *arr, int n) {
    printf("==========================\n");
    printf("Full Roster Table\n");
    printf("==========================\n");
    printf("%-15s %7s %7s %7s %7s %7s %10s\n",
        "Name", "Class", "Health", "Attack", "Defense", "Speed", "PowerScore");
    for (int i = 0; i < n; i++) {
        printf("%-15s %7c %7d %7d %7d %7d %10.2f\n",
            arr[i].name, arr[i].classType, arr[i].health,
            arr[i].attack, arr[i].defense, arr[i].speed,
            arr[i].powerScore);
    }
    printf("==========================\n");
}

void printCharacterCard(struct Character *c) {
    const char *classNames[] = {"Warrior", "Mage", "Archer"};
    const char *className;

    if (c->classType == 'W')
        className = classNames[0];
    else if (c->classType == 'M')
        className = classNames[1];
    else
        className = classNames[2];

    printf("+------------------------------+\n");
    printf("| %-28s |\n", c->name);
    printf("| Class:  %-20s |\n", className);
    printf("+------------------------------+\n");
    printf("| Health:   %4d               |\n", c->health);
    printf("| Attack:   %4d               |\n", c->attack);
    printf("| Defense:  %4d               |\n", c->defense);
    printf("| Speed:    %4d               |\n", c->speed);
    printf("+------------------------------+\n");
    printf("| Power Score: %8.2f        |\n", c->powerScore);
    printf("+------------------------------+\n");
}

int main(void) {
    int N;

    printf("Enter number of Characters: ");
    N = readInt();
    if (N <= 0) {
        printf("The number must be greater than zero.\n");
        return 1;
    }

    struct Character *arr = (struct Character *)malloc(N * sizeof(struct Character));
    if (arr == NULL) {
        printf("Memory allocation failed.\n");
        return 1;
    }

    /* Read the details of every character */
    for (int i = 0; i < N; i++) {
        printf("\nCharacter %d:\n", i + 1);

        /* Name: reject duplicates, ignoring case */
        int duplicate;
        do {
            printf("Name: ");
            if (fgets(arr[i].name, sizeof(arr[i].name), stdin) == NULL) {
                printf("\nNo input received. Program ended.\n");
                free(arr);
                return 1;
            }
            arr[i].name[strcspn(arr[i].name, "\n")] = '\0';

            duplicate = 0;
            for (int j = 0; j < i && !duplicate; j++) {
                int same = 1;
                for (int k = 0; arr[i].name[k] != '\0' || arr[j].name[k] != '\0'; k++) {
                    if (tolower((unsigned char)arr[i].name[k]) !=
                        tolower((unsigned char)arr[j].name[k])) {
                        same = 0;
                        break;
                    }
                }
                if (same)
                    duplicate = 1;
            }

            if (duplicate)
                printf("That name is already used. Enter a different name.\n");
        } while (duplicate);

        /* Class: W, M or A (lowercase accepted) */
        char line[50];
        int validClass;
        do {
            printf("Class (Warrior W, Mage M, Archer A): ");
            if (fgets(line, sizeof line, stdin) == NULL) {
                printf("\nNo input received. Program ended.\n");
                free(arr);
                return 1;
            }
            arr[i].classType = toupper((unsigned char)line[0]);

            validClass = (arr[i].classType == 'W' ||
                          arr[i].classType == 'M' ||
                          arr[i].classType == 'A');
            if (!validClass)
                printf("Invalid class. Enter W, M or A.\n");
        } while (!validClass);

        printf("Health (100-1000): ");
        arr[i].health = readInt();

        printf("Attack (10-100): ");
        arr[i].attack = readInt();

        printf("Defense (10-100): ");
        arr[i].defense = readInt();

        printf("Speed (10-100): ");
        arr[i].speed = readInt();
    }

    /* Validate each stat, and calculate the power score */
    for (int i = 0; i < N; i++) {
        while (arr[i].health < 100 || arr[i].health > 1000) {
            printf("Health for %s must be 100-1000. Enter again: ", arr[i].name);
            arr[i].health = readInt();
        }
        while (arr[i].attack < 10 || arr[i].attack > 100) {
            printf("Attack for %s must be 10-100. Enter again: ", arr[i].name);
            arr[i].attack = readInt();
        }
        while (arr[i].defense < 10 || arr[i].defense > 100) {
            printf("Defense for %s must be 10-100. Enter again: ", arr[i].name);
            arr[i].defense = readInt();
        }
        while (arr[i].speed < 10 || arr[i].speed > 100) {
            printf("Speed for %s must be 10-100. Enter again: ", arr[i].name);
            arr[i].speed = readInt();
        }

        arr[i].powerScore = arr[i].health * 0.3f + arr[i].attack * 0.3f
                          + arr[i].defense * 0.2f + arr[i].speed * 0.2f;
    }

    /* Find the highest power score with a while loop */
    int highIndex = 0;
    int j = 1;
    while (j < N) {
        if (arr[j].powerScore > arr[highIndex].powerScore)
            highIndex = j;
        j++;
    }

    printf("\nHighest Power Scorer: %s\n", arr[highIndex].name);
    printf("Power Score: %.2f\n", arr[highIndex].powerScore);

    /* Count each class with if-else */
    int warCount = 0, mageCount = 0, archCount = 0;
    for (int i = 0; i < N; i++) {
        if (arr[i].classType == 'W')
            warCount++;
        else if (arr[i].classType == 'M')
            mageCount++;
        else
            archCount++;
    }

    printf("\nCharacter Counts:\n");
    printf("Warrior: %d\n", warCount);
    printf("Archer: %d\n", archCount);
    printf("Mage: %d\n", mageCount);

    /* Warn about overpowered characters */
    for (int i = 0; i < N; i++) {
        if (arr[i].powerScore > 700 && arr[i].attack > 80)
            printf("\nWarning! %s is Overpowered.\n", arr[i].name);
    }

    printf("\n");
    printRoster(arr, N);
    printf("\n");
    printCharacterCard(&arr[highIndex]);

    free(arr);
    return 0;
}