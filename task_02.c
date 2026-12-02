#include <stdio.h>
#include <string.h>
#include <ctype.h>

struct Address {
    char street[40];
    char city[30];
    char postalCode[10];
};

struct TimeStamp {
    int hour;
    int minute;
    int second;
};

struct PizzaOrder {
    int orderID;
    char customerName[30];
    struct Address address;
    struct TimeStamp orderTime;
    struct TimeStamp deliveryTime;
    char pizzaSize;
    float price;
};

/* ---------- Input helpers ---------- */

void clearInput(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
}

/* Reads a line with fgets and removes the trailing newline */
void readText(char *text, int size)
{
    fgets(text, size, stdin);
    text[strcspn(text, "\n")] = '\0';
}

int readInt(void)
{
    int value;
    scanf("%d", &value);
    clearInput();
    return value;
}

void readOrder(struct PizzaOrder *o, int id)
{
    o->orderID = id;

    printf("Customer name: ");
    readText(o->customerName, sizeof o->customerName);

    do {
        printf("Pizza size (S/M/L): ");
        scanf(" %c", &o->pizzaSize);
        clearInput();
    } while (o->pizzaSize != 'S' && o->pizzaSize != 'M' && o->pizzaSize != 'L');

    printf("Price: ");
    scanf("%f", &o->price);
    clearInput();

    printf("Street: ");
    readText(o->address.street, sizeof o->address.street);
    printf("City: ");
    readText(o->address.city, sizeof o->address.city);
    printf("Postal code: ");
    readText(o->address.postalCode, sizeof o->address.postalCode);

    printf("Order time (hour minute second): ");
    scanf("%d %d %d", &o->orderTime.hour, &o->orderTime.minute, &o->orderTime.second);
    clearInput();

    o->deliveryTime = o->orderTime;   /* set properly in main */
}

/* ---------- Task 3 ---------- */

void swapOrders(struct PizzaOrder *a, struct PizzaOrder *b)
{
    int tempID;
    char tempName[30];
    struct Address tempAddress;
    struct TimeStamp tempOrderTime, tempDeliveryTime;
    char tempSize;
    float tempPrice;

    tempID = a->orderID;
    a->orderID = b->orderID;
    b->orderID = tempID;

    strcpy(tempName, a->customerName);
    strcpy(a->customerName, b->customerName);
    strcpy(b->customerName, tempName);

    tempAddress = a->address;
    a->address = b->address;
    b->address = tempAddress;

    tempOrderTime = a->orderTime;
    a->orderTime = b->orderTime;
    b->orderTime = tempOrderTime;

    tempDeliveryTime = a->deliveryTime;
    a->deliveryTime = b->deliveryTime;
    b->deliveryTime = tempDeliveryTime;

    tempSize = a->pizzaSize;
    a->pizzaSize = b->pizzaSize;
    b->pizzaSize = tempSize;

    tempPrice = a->price;
    a->price = b->price;
    b->price = tempPrice;
}

/* ---------- Task 2 helper ---------- */

int toSeconds(struct TimeStamp t)
{
    return t.hour * 3600 + t.minute * 60 + t.second;
}

/* ---------- Task 5 ---------- */

void printComparison(struct PizzaOrder *a, struct PizzaOrder *b)
{
    char orderA[12], orderB[12], deliverA[12], deliverB[12];

    sprintf(orderA, "%02d:%02d:%02d", a->orderTime.hour, a->orderTime.minute, a->orderTime.second);
    sprintf(orderB, "%02d:%02d:%02d", b->orderTime.hour, b->orderTime.minute, b->orderTime.second);
    sprintf(deliverA, "%02d:%02d:%02d", a->deliveryTime.hour, a->deliveryTime.minute, a->deliveryTime.second);
    sprintf(deliverB, "%02d:%02d:%02d", b->deliveryTime.hour, b->deliveryTime.minute, b->deliveryTime.second);

    printf("\n%-14s | %-22s | %-22s\n", "Field", "Order 1", "Order 2");
    printf("-------------------------------------------------------------------\n");
    printf("%-14s | %-22d | %-22d\n", "Order ID", a->orderID, b->orderID);
    printf("%-14s | %-22.22s | %-22.22s\n", "Customer", a->customerName, b->customerName);
    printf("%-14s | %-22c | %-22c\n", "Size", a->pizzaSize, b->pizzaSize);
    printf("%-14s | %-22.2f | %-22.2f\n", "Price", a->price, b->price);
    printf("%-14s | %-22.22s | %-22.22s\n", "Street", a->address.street, b->address.street);
    printf("%-14s | %-22.22s | %-22.22s\n", "City", a->address.city, b->address.city);
    printf("%-14s | %-22.22s | %-22.22s\n", "Postal code", a->address.postalCode, b->address.postalCode);
    printf("%-14s | %-22s | %-22s\n", "Order time", orderA, orderB);
    printf("%-14s | %-22s | %-22s\n", "Delivery time", deliverA, deliverB);
}

int main(void)
{
    struct PizzaOrder o1, o2;
    struct PizzaOrder *orders[2] = {&o1, &o2};

    int i, k, valid, minutesToAdd, t1, t2, higher;
    int len1, len2, minLen, result;
    char c1, c2;

    /* Read two orders */
    readOrder(&o1, 1001);
    printf("\n");
    readOrder(&o2, 1002);

    /* ---------- Task 1: compare city names letter by letter ---------- */
    len1 = strlen(o1.address.city);
    len2 = strlen(o2.address.city);
    minLen = (len1 < len2) ? len1 : len2;
    result = 0;

    for (i = 0; i < minLen; i++) {
        c1 = tolower((unsigned char)o1.address.city[i]);
        c2 = tolower((unsigned char)o2.address.city[i]);
        if (c1 != c2) {
            result = (c1 < c2) ? -1 : 1;
            break;
        }
    }
    if (result == 0) {
        if (len1 < len2)
            result = -1;
        else if (len1 > len2)
            result = 1;
    }

    if (result < 0)
        printf("\n%s comes first alphabetically.\n", o1.address.city);
    else if (result > 0)
        printf("\n%s comes first alphabetically.\n", o2.address.city);
    else
        printf("\nBoth cities are the same.\n");

    /* ---------- Task 2: postal code check with a while loop ---------- */
    printf("\nPostal code check:\n");
    k = 0;
    while (k < 2) {
        valid = 1;
        i = 0;
        while (orders[k]->address.postalCode[i] != '\0') {
            if (!isdigit((unsigned char)orders[k]->address.postalCode[i]))
                valid = 0;
            i++;
        }
        if (valid)
            printf("Order %d: Valid\n", orders[k]->orderID);
        else
            printf("Order %d: Invalid\n", orders[k]->orderID);
        k++;
    }

    /* ---------- Task 2: which order was placed earlier ---------- */
    t1 = toSeconds(o1.orderTime);
    t2 = toSeconds(o2.orderTime);
    if (t1 < t2)
        printf("Order %d was placed earlier.\n", o1.orderID);
    else if (t2 < t1)
        printf("Order %d was placed earlier.\n", o2.orderID);
    else
        printf("Both orders were placed at the same time.\n");

    /* ---------- Task 3: swap and show names before and after ---------- */
    printf("\nBefore swap: Order 1 = %s, Order 2 = %s\n", o1.customerName, o2.customerName);
    swapOrders(&o1, &o2);
    printf("After swap:  Order 1 = %s, Order 2 = %s\n", o1.customerName, o2.customerName);

    /* ---------- Task 4: add delivery minutes with do-while ---------- */
    do {
        printf("\nEnter minutes to add (1-120): ");
        minutesToAdd = readInt();
    } while (minutesToAdd < 1 || minutesToAdd > 120);

    for (k = 0; k < 2; k++) {
        int hour = orders[k]->orderTime.hour;
        int minute = orders[k]->orderTime.minute + minutesToAdd;

        while (minute >= 60) {
            minute -= 60;
            hour++;
        }

        if (hour >= 24) {
            hour -= 24;
            printf("Next day delivery for order %d\n", orders[k]->orderID);
        }

        orders[k]->deliveryTime.hour = hour;
        orders[k]->deliveryTime.minute = minute;
        orders[k]->deliveryTime.second = orders[k]->orderTime.second;
    }

    /* ---------- Task 5: side-by-side table and price difference ---------- */
    printComparison(&o1, &o2);

    higher = 0;
    for (k = 1; k < 2; k++) {
        if (orders[k]->price > orders[higher]->price)
            higher = k;
    }

    if (orders[0]->price == orders[1]->price) {
        printf("\nBoth orders have the same price.\n");
    } else {
        printf("\nOrder %d has the higher price.\n", orders[higher]->orderID);
        printf("Difference: %.2f\n", orders[higher]->price - orders[1 - higher]->price);
    }

    return 0;
}