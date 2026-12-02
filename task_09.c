#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int gateID;
    int entries;
    int exits;
    int isOpen; // 1 = open, 0 = closed
} Gate;

int findGateIndex(const Gate *gates, int count, int gateID) {
    for (int i = 0; i < count; i++) {
        if (gates[i].gateID == gateID) {
            return i;
        }
    }
    return -1;
}

void getTotals(const Gate *gates, int count, int *totalEntries, int *totalExits) {
    *totalEntries = 0;
    *totalExits = 0;
    for (int i = 0; i < count; i++) {
        *totalEntries += gates[i].entries;
        *totalExits += gates[i].exits;
    }
}

Gate* addGate(Gate *gates, int *count) {
    int id;
    printf("Enter new Gate ID: ");
    scanf("%d", &id);

    if (findGateIndex(gates, *count, id) != -1) {
        printf("Error: Gate %d already exists.\n", id);
        return gates;
    }

    Gate *temp = realloc(gates, (*count + 1) * sizeof(Gate));
    if (temp == NULL) {
        printf("Memory allocation failed.\n");
        return gates;
    }
    gates = temp;

    gates[*count].gateID = id;
    gates[*count].entries = 0;
    gates[*count].exits = 0;
    gates[*count].isOpen = 1;
    (*count)++;

    printf("Gate %d added and opened.\n", id);
    return gates;
}

void recordEntry(Gate *gates, int count, int maxCapacity) {
    int id, num;
    printf("Enter Gate ID: ");
    scanf("%d", &id);

    int idx = findGateIndex(gates, count, id);
    if (idx == -1) {
        printf("Gate not found.\n");
        return;
    }
    if (!gates[idx].isOpen) {
        printf("Error: Gate %d is closed and cannot record entries.\n", id);
        return;
    }

    printf("Enter number of people entering: ");
    scanf("%d", &num);
    if (num <= 0) {
        printf("Invalid count.\n");
        return;
    }

    int totalEntries, totalExits;
    getTotals(gates, count, &totalEntries, &totalExits);
    int currentlyInside = totalEntries - totalExits;

    if (currentlyInside + num > maxCapacity) {
        printf("Rejected: Entry exceeds maximum capacity (%d). Available space: %d\n",
               maxCapacity, maxCapacity - currentlyInside);
        return;
    }

    gates[idx].entries += num;
    currentlyInside += num;
    printf("Recorded %d entries at Gate %d. Currently inside: %d/%d\n",
           num, id, currentlyInside, maxCapacity);

    if (currentlyInside >= 0.90 * maxCapacity) {
        printf("WARNING: Venue has reached 90%% or more of its capacity!\n");
    }
}

void recordExit(Gate *gates, int count) {
    int id, num;
    printf("Enter Gate ID: ");
    scanf("%d", &id);

    int idx = findGateIndex(gates, count, id);
    if (idx == -1) {
        printf("Gate not found.\n");
        return;
    }

    printf("Enter number of people exiting: ");
    scanf("%d", &num);
    if (num <= 0) {
        printf("Invalid count.\n");
        return;
    }

    int totalEntries, totalExits;
    getTotals(gates, count, &totalEntries, &totalExits);
    int currentlyInside = totalEntries - totalExits;

    if (gates[idx].exits + num > currentlyInside) {
        printf("Rejected: Gate %d exits (%d) cannot exceed people currently inside (%d).\n",
               id, gates[idx].exits + num, currentlyInside);
        return;
    }

    gates[idx].exits += num;
    currentlyInside -= num;
    printf("Recorded %d exits at Gate %d. Currently inside: %d\n",
           num, id, currentlyInside);
}

void closeGate(Gate *gates, int count) {
    int id;
    printf("Enter Gate ID to close: ");
    scanf("%d", &id);

    int idx = findGateIndex(gates, count, id);
    if (idx == -1) {
        printf("Gate not found.\n");
        return;
    }
    if (!gates[idx].isOpen) {
        printf("Gate %d is already closed.\n", id);
        return;
    }

    gates[idx].isOpen = 0;
    printf("Gate %d is now closed.\n", id);
}

void displayReport(const Gate *gates, int count, int maxCapacity) {
    if (count == 0) {
        printf("No gates available.\n");
        return;
    }

    int totalEntries, totalExits;
    getTotals(gates, count, &totalEntries, &totalExits);
    int currentlyInside = totalEntries - totalExits;

    // Copy array to sort from highest to lowest attendance without altering original order
    Gate *sorted = malloc(count * sizeof(Gate));
    if (sorted == NULL) {
        printf("Memory allocation failed.\n");
        return;
    }
    for (int i = 0; i < count; i++) {
        sorted[i] = gates[i];
    }

    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (sorted[j].entries < sorted[j + 1].entries) {
                Gate temp = sorted[j];
                sorted[j] = sorted[j + 1];
                sorted[j + 1] = temp;
            }
        }
    }

    printf("\n==================== ATTENDANCE REPORT ====================\n");
    printf("Total Attendees (Entries) : %d\n", totalEntries);
    printf("Total Exits               : %d\n", totalExits);
    printf("Currently Inside Venue    : %d / %d\n", currentlyInside, maxCapacity);
    if (totalEntries > 0) {
        printf("Highest Attendance Gate   : Gate %d (%d entries)\n",
               sorted[0].gateID, sorted[0].entries);
    } else {
        printf("Highest Attendance Gate   : None (0 entries)\n");
    }

    printf("\n--- Gates Sorted by Attendance (Highest to Lowest) ---\n");
    printf("%-8s | %-8s | %-10s | %-8s | %-10s\n",
           "Gate ID", "Status", "Entries", "Exits", "Share (%)");
    printf("-----------------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        double share = (totalEntries > 0) ? ((double)sorted[i].entries / totalEntries) * 100.0 : 0.0;
        printf("%-8d | %-8s | %-10d | %-8d | %6.2f%%\n",
               sorted[i].gateID,
               sorted[i].isOpen ? "Open" : "Closed",
               sorted[i].entries,
               sorted[i].exits,
               share);
    }
    printf("===========================================================\n");

    free(sorted);
}

int main() {
    int initialCount, maxCapacity;
    printf("Enter venue maximum capacity: ");
    scanf("%d", &maxCapacity);

    printf("Enter initial number of gates: ");
    scanf("%d", &initialCount);

    Gate *gates = NULL;
    int count = 0;

    if (initialCount > 0) {
        gates = malloc(initialCount * sizeof(Gate));
        if (gates == NULL) {
            printf("Memory allocation failed.\n");
            return 1;
        }
        for (int i = 0; i < initialCount; i++) {
            gates[i].gateID = i + 1;
            gates[i].entries = 0;
            gates[i].exits = 0;
            gates[i].isOpen = 1;
        }
        count = initialCount;
    }

    int choice;
    while (1) {
        printf("\n1. Add New Gate\n");
        printf("2. Record Entry\n");
        printf("3. Record Exit\n");
        printf("4. Close a Gate\n");
        printf("5. Display Attendance Report\n");
        printf("6. Exit\n");
        printf("Choice: ");
        if (scanf("%d", &choice) != 1) break;

        switch (choice) {
            case 1:
                gates = addGate(gates, &count);
                break;
            case 2:
                recordEntry(gates, count, maxCapacity);
                break;
            case 3:
                recordExit(gates, count);
                break;
            case 4:
                closeGate(gates, count);
                break;
            case 5:
                displayReport(gates, count, maxCapacity);
                break;
            case 6:
                free(gates);
                return 0;
            default:
                printf("Invalid choice.\n");
        }
    }

    free(gates);
    return 0;
}