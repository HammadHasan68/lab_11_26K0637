#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int day;
    int month;
    int year;
} Date;

typedef struct {
    char bookTitle[60];
    char memberID[10];
    Date checkoutTime;
    int returnDueDays;
    Date dueDate;
} Checkout;

int isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

int getDaysInMonth(int month, int year) {
    int days[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month == 2 && isLeapYear(year)) {
        return 29;
    }
    return days[month];
}

void calculateDueDate(Checkout *c) {
    c->dueDate = c->checkoutTime;
    int remainingDays = c->returnDueDays;

    while (remainingDays > 0) {
        int daysInCurrentMonth = getDaysInMonth(c->dueDate.month, c->dueDate.year);
        c->dueDate.day++;
        if (c->dueDate.day > daysInCurrentMonth) {
            c->dueDate.day = 1;
            c->dueDate.month++;
            if (c->dueDate.month > 12) {
                c->dueDate.month = 1;
                c->dueDate.year++;
            }
        }
        remainingDays--;
    }
}

int countMemberBooks(Checkout *records, int count, const char *memberID) {
    int books = 0;
    for (int i = 0; i < count; i++) {
        if (strcmp(records[i].memberID, memberID) == 0) {
            books++;
        }
    }
    return books;
}

Checkout* addCheckout(Checkout *records, int *count) {
    char memberID[10];
    printf("Enter Member ID: ");
    scanf("%9s", memberID);

    if (countMemberBooks(records, *count, memberID) >= 3) {
        printf("Error: Member %s already has 3 books checked out.\n", memberID);
        return records;
    }

    Checkout *temp = realloc(records, (*count + 1) * sizeof(Checkout));
    if (temp == NULL) {
        printf("Memory allocation failed.\n");
        return records;
    }
    records = temp;

    Checkout *newRecord = &records[*count];
    strcpy(newRecord->memberID, memberID);

    printf("Enter Book Title: ");
    getchar(); // clear newline from buffer
    fgets(newRecord->bookTitle, sizeof(newRecord->bookTitle), stdin);
    newRecord->bookTitle[strcspn(newRecord->bookTitle, "\n")] = '\0';

    printf("Enter Checkout Date (DD MM YYYY): ");
    scanf("%d %d %d", &newRecord->checkoutTime.day, &newRecord->checkoutTime.month, &newRecord->checkoutTime.year);

    printf("Enter Return Due Days: ");
    scanf("%d", &newRecord->returnDueDays);

    calculateDueDate(newRecord);
    (*count)++;

    printf("Checkout recorded. Due Date: %02d/%02d/%04d\n",
           newRecord->dueDate.day, newRecord->dueDate.month, newRecord->dueDate.year);
    return records;
}

Checkout* returnBook(Checkout *records, int *count) {
    if (*count == 0) {
        printf("No active checkouts.\n");
        return records;
    }

    char memberID[10], bookTitle[60];
    printf("Enter Member ID: ");
    scanf("%9s", memberID);
    printf("Enter Book Title to return: ");
    getchar();
    fgets(bookTitle, sizeof(bookTitle), stdin);
    bookTitle[strcspn(bookTitle, "\n")] = '\0';

    int index = -1;
    for (int i = 0; i < *count; i++) {
        if (strcmp(records[i].memberID, memberID) == 0 &&
            strcmp(records[i].bookTitle, bookTitle) == 0) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        printf("Record not found.\n");
        return records;
    }

    for (int i = index; i < *count - 1; i++) {
        records[i] = records[i + 1];
    }
    (*count)--;

    if (*count == 0) {
        free(records);
        records = NULL;
    } else {
        Checkout *temp = realloc(records, (*count) * sizeof(Checkout));
        if (temp != NULL) {
            records = temp;
        }
    }

    printf("Book returned and record removed.\n");
    return records;
}

int dateToDays(Date d) {
    int totalDays = 0;
    for (int y = 1; y < d.year; y++) {
        totalDays += isLeapYear(y) ? 366 : 365;
    }
    for (int m = 1; m < d.month; m++) {
        totalDays += getDaysInMonth(m, d.year);
    }
    totalDays += d.day;
    return totalDays;
}

void checkOverdueBooks(Checkout *records, int count) {
    if (count == 0) {
        printf("No checkout records available.\n");
        return;
    }

    Date today;
    printf("Enter today's date (DD MM YYYY): ");
    scanf("%d %d %d", &today.day, &today.month, &today.year);

    int todayTotal = dateToDays(today);
    int found = 0;

    printf("\n--- Overdue Books ---\n");
    for (int i = 0; i < count; i++) {
        int dueTotal = dateToDays(records[i].dueDate);
        if (todayTotal > dueTotal) {
            int daysLate = todayTotal - dueTotal;
            int fine = daysLate * 20;
            printf("Member: %s | Book: %s | Due: %02d/%02d/%04d | Days Late: %d | Fine: Rs. %d\n",
                   records[i].memberID, records[i].bookTitle,
                   records[i].dueDate.day, records[i].dueDate.month, records[i].dueDate.year,
                   daysLate, fine);
            found = 1;
        }
    }

    if (!found) {
        printf("No overdue books.\n");
    }
}

void displayMemberCounts(Checkout *records, int count) {
    if (count == 0) {
        printf("No active checkouts.\n");
        return;
    }

    printf("\n--- Books Checked Out Per Member ---\n");
    for (int i = 0; i < count; i++) {
        int alreadyPrinted = 0;
        for (int j = 0; j < i; j++) {
            if (strcmp(records[i].memberID, records[j].memberID) == 0) {
                alreadyPrinted = 1;
                break;
            }
        }
        if (!alreadyPrinted) {
            int total = countMemberBooks(records, count, records[i].memberID);
            printf("Member ID: %-10s | Books Checked Out: %d\n", records[i].memberID, total);
        }
    }
}

void displayAllRecords(Checkout *records, int count) {
    if (count == 0) {
        printf("No checkout records to display.\n");
        return;
    }

    printf("\n%-10s | %-30s | %-12s | %-8s | %-12s\n",
           "Member ID", "Book Title", "Checkout", "Due Days", "Due Date");
    printf("----------------------------------------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-10s | %-30s | %02d/%02d/%04d   | %-8d | %02d/%02d/%04d\n",
               records[i].memberID,
               records[i].bookTitle,
               records[i].checkoutTime.day, records[i].checkoutTime.month, records[i].checkoutTime.year,
               records[i].returnDueDays,
               records[i].dueDate.day, records[i].dueDate.month, records[i].dueDate.year);
    }
}

int main() {
    Checkout *records = NULL;
    int count = 0;
    int choice;

    while (1) {
        printf("\n1. Checkout Book\n");
        printf("2. Return Book\n");
        printf("3. Check Overdue Books & Fines\n");
        printf("4. Display Books per Member\n");
        printf("5. Display All Checkout Records\n");
        printf("6. Exit\n");
        printf("Choice: ");
        if (scanf("%d", &choice) != 1) break;

        switch (choice) {
            case 1:
                records = addCheckout(records, &count);
                break;
            case 2:
                records = returnBook(records, &count);
                break;
            case 3:
                checkOverdueBooks(records, count);
                break;
            case 4:
                displayMemberCounts(records, count);
                break;
            case 5:
                displayAllRecords(records, count);
                break;
            case 6:
                free(records);
                return 0;
            default:
                printf("Invalid choice.\n");
        }
    }

    free(records);
    return 0;
}