#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

struct Date {
    int month;
    int year;
};

struct Medicine {
    char medicineName[40];
    int quantityAvailable;
    float unitPrice;
    int reorderLevel;
    struct Date expiry;
};

/* Reads one line and removes the newline. Returns 0 when input has ended. */
int getLine(char *buf, int size) {
    if (fgets(buf, size, stdin) == NULL)
        return 0;
    buf[strcspn(buf, "\n")] = '\0';
    return 1;
}

/* Returns 1 if the two names are the same, ignoring case */
int sameName(const char *a, const char *b) {
    for (int i = 0; a[i] != '\0' || b[i] != '\0'; i++) {
        if (tolower((unsigned char)a[i]) != tolower((unsigned char)b[i]))
            return 0;
    }
    return 1;
}

/* Returns the index of the medicine, or -1 if it is not found */
int findIndex(struct Medicine *meds, int count, const char *name) {
    for (int i = 0; i < count; i++) {
        if (sameName(meds[i].medicineName, name))
            return i;
    }
    return -1;
}

/* Adds one medicine at the end, growing the array with realloc */
void addMedicine(struct Medicine **meds, int *count) {
    char name[40], line[100];
    struct Medicine m;

    printf("Medicine name: ");
    if (!getLine(name, sizeof name)) return;
    if (strlen(name) == 0) {
        printf("Name cannot be empty.\n");
        return;
    }
    if (findIndex(*meds, *count, name) != -1) {
        printf("A medicine with that name already exists.\n");
        return;
    }
    strcpy(m.medicineName, name);

    printf("Quantity: ");
    if (!getLine(line, sizeof line)) return;
    m.quantityAvailable = atoi(line);

    printf("Unit price: ");
    if (!getLine(line, sizeof line)) return;
    m.unitPrice = (float)atof(line);

    printf("Reorder level: ");
    if (!getLine(line, sizeof line)) return;
    m.reorderLevel = atoi(line);

    printf("Expiry month (1-12): ");
    if (!getLine(line, sizeof line)) return;
    m.expiry.month = atoi(line);

    printf("Expiry year: ");
    if (!getLine(line, sizeof line)) return;
    m.expiry.year = atoi(line);

    if (m.quantityAvailable < 0 || m.unitPrice < 0 || m.reorderLevel < 0 ||
        m.expiry.month < 1 || m.expiry.month > 12) {
        printf("Invalid values. Medicine not added.\n");
        return;
    }

    struct Medicine *grown = realloc(*meds, (*count + 1) * sizeof(struct Medicine));
    if (grown == NULL) {
        printf("Memory allocation failed.\n");
        return;
    }
    *meds = grown;
    (*meds)[*count] = m;
    (*count)++;
    printf("Medicine added.\n");
}

/* Removes a medicine, shifts the rest left, and shrinks the array */
void removeMedicine(struct Medicine **meds, int *count) {
    char name[40];

    printf("Medicine name to remove: ");
    if (!getLine(name, sizeof name)) return;

    int idx = findIndex(*meds, *count, name);
    if (idx == -1) {
        printf("Medicine not found.\n");
        return;
    }

    for (int i = idx; i < *count - 1; i++)
        (*meds)[i] = (*meds)[i + 1];
    (*count)--;

    if (*count == 0) {
        free(*meds);
        *meds = NULL;
    } else {
        struct Medicine *shrunk = realloc(*meds, *count * sizeof(struct Medicine));
        if (shrunk != NULL)
            *meds = shrunk;
    }
    printf("Medicine removed.\n");
}

/* Sells units: rejects a sale larger than the stock, then prints the bill */
void sellMedicine(struct Medicine *meds, int count) {
    char name[40], line[100];
    int qty;

    printf("Medicine name: ");
    if (!getLine(name, sizeof name)) return;

    int idx = findIndex(meds, count, name);
    if (idx == -1) {
        printf("Medicine not found.\n");
        return;
    }

    printf("Quantity to sell: ");
    if (!getLine(line, sizeof line)) return;
    qty = atoi(line);

    if (qty <= 0) {
        printf("Quantity must be greater than zero.\n");
        return;
    }
    if (qty > meds[idx].quantityAvailable) {
        printf("Sale rejected. Only %d units in stock.\n", meds[idx].quantityAvailable);
        return;
    }

    meds[idx].quantityAvailable -= qty;
    printf("Bill: %d x %s @ Rs. %.2f = Rs. %.2f\n",
           qty, meds[idx].medicineName, meds[idx].unitPrice, qty * meds[idx].unitPrice);
}

/* Increases the stock of an existing medicine */
void restockMedicine(struct Medicine *meds, int count) {
    char name[40], line[100];
    int qty;

    printf("Medicine name: ");
    if (!getLine(name, sizeof name)) return;

    int idx = findIndex(meds, count, name);
    if (idx == -1) {
        printf("Medicine not found.\n");
        return;
    }

    printf("Quantity to add: ");
    if (!getLine(line, sizeof line)) return;
    qty = atoi(line);

    if (qty <= 0) {
        printf("Quantity must be greater than zero.\n");
        return;
    }

    meds[idx].quantityAvailable += qty;
    printf("Stock of %s is now %d.\n", meds[idx].medicineName, meds[idx].quantityAvailable);
}

/* Total value: sum of quantity x unit price */
void showTotalValue(struct Medicine *meds, int count) {
    float total = 0;

    for (int i = 0; i < count; i++)
        total += meds[i].quantityAvailable * meds[i].unitPrice;

    printf("Total inventory value: Rs. %.2f\n", total);
}

/* Low stock: quantity below reorder level */
void showLowStock(struct Medicine *meds, int count) {
    int found = 0;

    for (int i = 0; i < count; i++) {
        if (meds[i].quantityAvailable < meds[i].reorderLevel) {
            printf("LOW STOCK: %s (%d left, reorder level %d)\n",
                   meds[i].medicineName, meds[i].quantityAvailable, meds[i].reorderLevel);
            found = 1;
        }
    }
    if (!found)
        printf("No low-stock alerts.\n");
}

/* Expired and expiring within 3 months, compared as months since year 0 */
void showExpiry(struct Medicine *meds, int count) {
    char line[100];
    int curMonth, curYear;

    printf("Current month (1-12): ");
    if (!getLine(line, sizeof line)) return;
    curMonth = atoi(line);

    printf("Current year: ");
    if (!getLine(line, sizeof line)) return;
    curYear = atoi(line);

    if (curMonth < 1 || curMonth > 12) {
        printf("Invalid month.\n");
        return;
    }

    int now = curYear * 12 + (curMonth - 1);
    int found = 0;

    for (int i = 0; i < count; i++) {
        int exp = meds[i].expiry.year * 12 + (meds[i].expiry.month - 1);
        int monthsLeft = exp - now;

        if (monthsLeft < 0) {
            printf("EXPIRED: %s (expired %02d/%d)\n",
                   meds[i].medicineName, meds[i].expiry.month, meds[i].expiry.year);
            found = 1;
        } else if (monthsLeft <= 3) {
            printf("EXPIRING SOON: %s (expires %02d/%d)\n",
                   meds[i].medicineName, meds[i].expiry.month, meds[i].expiry.year);
            found = 1;
        }
    }
    if (!found)
        printf("No expired or expiring medicines.\n");
}

/* Medicine with the highest stock value (quantity x unit price) */
void showHighestValue(struct Medicine *meds, int count) {
    if (count == 0) {
        printf("No medicines in inventory.\n");
        return;
    }

    int best = 0;
    for (int i = 1; i < count; i++) {
        if (meds[i].quantityAvailable * meds[i].unitPrice >
            meds[best].quantityAvailable * meds[best].unitPrice)
            best = i;
    }
    printf("Highest stock value: %s (Rs. %.2f)\n", meds[best].medicineName,
           meds[best].quantityAvailable * meds[best].unitPrice);
}

/* Prints the details of one medicine */
void printMedicine(const struct Medicine *m) {
    printf("Name: %s\n", m->medicineName);
    printf("Quantity: %d\n", m->quantityAvailable);
    printf("Unit price: Rs. %.2f\n", m->unitPrice);
    printf("Reorder level: %d\n", m->reorderLevel);
    printf("Expiry: %02d/%d\n", m->expiry.month, m->expiry.year);
}

void searchMedicine(struct Medicine *meds, int count) {
    char name[40];

    printf("Medicine name to search: ");
    if (!getLine(name, sizeof name)) return;

    int idx = findIndex(meds, count, name);
    if (idx == -1)
        printf("Medicine not found.\n");
    else
        printMedicine(&meds[idx]);
}

/* Full inventory listing */
void showInventory(struct Medicine *meds, int count) {
    if (count == 0) {
        printf("Inventory is empty.\n");
        return;
    }

    printf("\n%-20s %8s %10s %8s %8s\n", "Name", "Qty", "Price", "Reorder", "Expiry");
    for (int i = 0; i < count; i++)
        printf("%-20s %8d %10.2f %8d %02d/%d\n",
               meds[i].medicineName, meds[i].quantityAvailable,
               meds[i].unitPrice, meds[i].reorderLevel,
               meds[i].expiry.month, meds[i].expiry.year);
}

int main(void) {
    char line[100];
    int count = 0, choice;
    struct Medicine *meds = NULL;

    do {
        printf("\n1. Add medicine\n2. Remove medicine\n3. Sell\n4. Restock\n");
        printf("5. Total inventory value\n6. Low-stock alerts\n7. Expiry check\n");
        printf("8. Highest stock value\n9. Search medicine\n10. Show inventory\n");
        printf("0. Exit\nChoice: ");

        if (!getLine(line, sizeof line))
            break;
        choice = atoi(line);

        switch (choice) {
            case 1:  addMedicine(&meds, &count);      break;
            case 2:  removeMedicine(&meds, &count);   break;
            case 3:  sellMedicine(meds, count);       break;
            case 4:  restockMedicine(meds, count);    break;
            case 5:  showTotalValue(meds, count);     break;
            case 6:  showLowStock(meds, count);       break;
            case 7:  showExpiry(meds, count);         break;
            case 8:  showHighestValue(meds, count);   break;
            case 9:  searchMedicine(meds, count);     break;
            case 10: showInventory(meds, count);      break;
            case 0:  break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 0);

    /* Show the complete inventory before exiting */
    printf("\n===== Final Inventory =====\n");
    showInventory(meds, count);

    free(meds);
    return 0;
}