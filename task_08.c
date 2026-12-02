#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    char customerName[50];
    char carType;   // E = Economy, S = Sedan, L = Luxury
    int duration;
    char unit;      // H = hours, D = days
    float totalCost;
} Rental;

int toHours(int duration, char unit) {
    return (unit == 'D') ? duration * 24 : duration;
}

float getRate(char carType, char unit) {
    if (carType == 'E') return (unit == 'H') ? 500.0f : 8000.0f;
    if (carType == 'S') return (unit == 'H') ? 800.0f : 13000.0f;
    if (carType == 'L') return (unit == 'H') ? 1500.0f : 25000.0f;
    return 0.0f;
}

float getDiscountRate(int hours) {
    if (hours > 7 * 24) return 0.10f;
    if (hours > 3 * 24) return 0.05f;
    return 0.0f;
}

void calculateCost(Rental *r) {
    float rate = getRate(r->carType, r->unit);
    float baseCost = rate * r->duration;
    int hours = toHours(r->duration, r->unit);
    float discount = baseCost * getDiscountRate(hours);
    float afterDiscount = baseCost - discount;
    float tax = afterDiscount * 0.16f;
    r->totalCost = afterDiscount + tax;
}

Rental* addRental(Rental *rentals, int *count, int *availE, int *availS, int *availL) {
    char type, unit;
    printf("Enter Car Type (E = Economy, S = Sedan, L = Luxury): ");
    scanf(" %c", &type);
    type = toupper((unsigned char)type);

    if (type == 'E') {
        if (*availE <= 0) { printf("No Economy cars available.\n"); return rentals; }
    } else if (type == 'S') {
        if (*availS <= 0) { printf("No Sedan cars available.\n"); return rentals; }
    } else if (type == 'L') {
        if (*availL <= 0) { printf("No Luxury cars available.\n"); return rentals; }
    } else {
        printf("Invalid car type.\n");
        return rentals;
    }

    Rental *temp = realloc(rentals, (*count + 1) * sizeof(Rental));
    if (temp == NULL) {
        printf("Memory allocation failed.\n");
        return rentals;
    }
    rentals = temp;

    Rental *r = &rentals[*count];
    r->carType = type;

    printf("Enter Customer Name: ");
    getchar();
    fgets(r->customerName, sizeof(r->customerName), stdin);
    r->customerName[strcspn(r->customerName, "\n")] = '\0';

    printf("Enter Duration Unit (H = hours, D = days): ");
    scanf(" %c", &unit);
    unit = toupper((unsigned char)unit);
    if (unit != 'H' && unit != 'D') {
        printf("Invalid unit.\n");
        return rentals;
    }
    r->unit = unit;

    printf("Enter Duration: ");
    scanf("%d", &r->duration);
    if (r->duration <= 0) {
        printf("Invalid duration.\n");
        return rentals;
    }

    calculateCost(r);

    if (type == 'E') (*availE)--;
    else if (type == 'S') (*availS)--;
    else if (type == 'L') (*availL)--;

    (*count)++;
    printf("Rental recorded. Total Payable: Rs. %.2f\n", r->totalCost);
    return rentals;
}

void computeStats(const Rental *rentals, int count, int *totalHours, int *maxHours, char *maxCustomer) {
    *totalHours = 0;
    *maxHours = 0;
    strcpy(maxCustomer, "None");

    for (const Rental *p = rentals; p < rentals + count; p++) {
        int h = toHours(p->duration, p->unit);
        *totalHours += h;
        if (h > *maxHours) {
            *maxHours = h;
            strcpy(maxCustomer, p->customerName);
        }
    }
}

void displayInvoices(const Rental *rentals, int count) {
    if (count == 0) {
        printf("No rentals recorded.\n");
        return;
    }

    printf("\n==================== CUSTOMER INVOICES ====================\n");
    for (const Rental *p = rentals; p < rentals + count; p++) {
        float rate = getRate(p->carType, p->unit);
        float baseCost = rate * p->duration;
        int hours = toHours(p->duration, p->unit);
        float discRate = getDiscountRate(hours);
        float discount = baseCost * discRate;
        float afterDiscount = baseCost - discount;
        float tax = afterDiscount * 0.16f;

        printf("Customer : %s\n", p->customerName);
        printf("Car Type : %c | Duration: %d %c (%d hrs) | Rate: Rs. %.2f/%c\n",
               p->carType, p->duration, p->unit, hours, rate, p->unit);
        printf("Subtotal : Rs. %.2f | Discount (%.0f%%): -Rs. %.2f | Tax (16%%): +Rs. %.2f\n",
               baseCost, discRate * 100, discount, tax);
        printf("Total    : Rs. %.2f\n", p->totalCost);
        printf("-----------------------------------------------------------\n");
    }
}

void displaySummary(const Rental *rentals, int count) {
    if (count == 0) {
        printf("No rentals recorded today.\n");
        return;
    }

    int totalHours = 0, maxHours = 0;
    char maxCustomer[50];
    computeStats(rentals, count, &totalHours, &maxHours, maxCustomer);

    float totalRevenue = 0.0f, revE = 0.0f, revS = 0.0f, revL = 0.0f;
    for (const Rental *p = rentals; p < rentals + count; p++) {
        totalRevenue += p->totalCost;
        if (p->carType == 'E') revE += p->totalCost;
        else if (p->carType == 'S') revS += p->totalCost;
        else if (p->carType == 'L') revL += p->totalCost;
    }

    printf("\n==================== END OF DAY SUMMARY ====================\n");
    printf("Total Rentals          : %d\n", count);
    printf("Total Rental Time      : %d hours\n", totalHours);
    printf("Average Rental Duration: %.2f hours\n", (float)totalHours / count);
    printf("Highest Rental Duration: %d hours (Customer: %s)\n", maxHours, maxCustomer);
    printf("Revenue - Economy (E)  : Rs. %.2f\n", revE);
    printf("Revenue - Sedan   (S)  : Rs. %.2f\n", revS);
    printf("Revenue - Luxury  (L)  : Rs. %.2f\n", revL);
    printf("Total Day Revenue      : Rs. %.2f\n", totalRevenue);
    printf("============================================================\n");
}

int main() {
    Rental *rentals = NULL;
    int count = 0;
    int availE = 5, availS = 3, availL = 2; // Fixed fleet size per car type
    int choice;

    while (1) {
        printf("\nAvailable Fleet -> Economy: %d | Sedan: %d | Luxury: %d\n", availE, availS, availL);
        printf("1. Record New Rental\n");
        printf("2. Display Customer Invoices\n");
        printf("3. Display End-of-Day Summary\n");
        printf("4. Exit\n");
        printf("Choice: ");
        if (scanf("%d", &choice) != 1) break;

        switch (choice) {
            case 1:
                rentals = addRental(rentals, &count, &availE, &availS, &availL);
                break;
            case 2:
                displayInvoices(rentals, count);
                break;
            case 3:
                displaySummary(rentals, count);
                break;
            case 4:
                free(rentals);
                return 0;
            default:
                printf("Invalid choice.\n");
        }
    }

    free(rentals);
    return 0;
}