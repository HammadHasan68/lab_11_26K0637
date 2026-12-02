#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

struct Device {
    char name[30];
    char deviceType;
    float powerRating;
    int isON;
    int level;
    float hoursUsed;
};

void takeDetails(struct Device *devices, int n) {
    for (int i = 0; i < n; i++) {
        printf("\nDevice %d:\n", i + 1);

        printf("Device Name: ");
        fgets(devices[i].name, sizeof(devices[i].name), stdin);
        devices[i].name[strcspn(devices[i].name, "\n")] = '\0';

        /* Device type: L, F or C (lowercase accepted) */
        do {
            printf("Device Type ('L' = Light, 'F' = Fan, 'C' = AC): ");
            scanf(" %c%*c", &devices[i].deviceType);
            devices[i].deviceType = toupper((unsigned char)devices[i].deviceType);
            if (devices[i].deviceType != 'L' && devices[i].deviceType != 'F' &&
                devices[i].deviceType != 'C')
                printf("Invalid type. Enter L, F or C.\n");
        } while (devices[i].deviceType != 'L' && devices[i].deviceType != 'F' &&
                 devices[i].deviceType != 'C');

        printf("Power Rating (watts): ");
        scanf("%f%*c", &devices[i].powerRating);

        /* State: 1 = ON, 0 = OFF */
        do {
            printf("Current State (1 = ON, 0 = OFF): ");
            scanf("%d%*c", &devices[i].isON);
            if (devices[i].isON != 0 && devices[i].isON != 1)
                printf("Enter 1 or 0.\n");
        } while (devices[i].isON != 0 && devices[i].isON != 1);

        /* Level: 0-5 when ON, always 0 when OFF */
        if (devices[i].isON == 1) {
            do {
                printf("Level (0-5): ");
                scanf("%d%*c", &devices[i].level);
                if (devices[i].level < 0 || devices[i].level > 5)
                    printf("Level must be 0-5.\n");
            } while (devices[i].level < 0 || devices[i].level > 5);
        } else {
            devices[i].level = 0;
        }

        printf("Hours Used Today: ");
        scanf("%f%*c", &devices[i].hoursUsed);
    }
}

void toggleDevice(struct Device *d) {
    if (d->isON == 1) {
        d->isON = 0;
        d->level = 0;
    } else {
        d->isON = 1;
        d->level = 3;
    }
}

void setLevel(struct Device *d, int newLevel) {
    if (newLevel < 0 || newLevel > 5) {
        printf("Rejected! Level out of range (0-5).\n");
    } else if (d->isON == 0) {
        printf("Rejected! Device is OFF. Turn it ON first.\n");
    } else {
        d->level = newLevel;
    }
}

float calculatePowerUsage(struct Device *d, float hours) {
    if (d->isON == 1)
        return d->powerRating * hours * (d->level / 5.0f);
    return 0;
}

void updateHours(struct Device *d, float hours) {
    if (d->isON == 1)
        d->hoursUsed += hours;
}

void printDeviceStatus(struct Device *d) {
    const char *typeName;

    if (d->deviceType == 'L')
        typeName = "Light";
    else if (d->deviceType == 'F')
        typeName = "Fan";
    else
        typeName = "AC";

    if (d->isON == 1)
        printf("%s [%s] : ON (Level %d) : %.0fW : %.1f hrs\n",
               d->name, typeName, d->level, d->powerRating, d->hoursUsed);
    else
        printf("%s [%s] : OFF : %.0fW : %.1f hrs\n",
               d->name, typeName, d->powerRating, d->hoursUsed);
}

void masterOff(struct Device *devices, int n) {
    struct Device *p;

    for (p = devices; p < devices + n; p++) {
        p->isON = 0;
        p->level = 0;
    }
}

/* Prints the total kWh and returns the cost in rupees (Rs. 15 per kWh) */
float calculateDailyCost(struct Device *devices, int n) {
    struct Device *p;
    float totalKwh = 0;

    for (p = devices; p < devices + n; p++)
        totalKwh += p->powerRating * p->hoursUsed / 1000.0f;

    printf("Total daily energy: %.3f kWh\n", totalKwh);
    return totalKwh * 15.0f;
}

int main(void) {
    int n;

    printf("Enter number of devices: ");
    scanf("%d%*c", &n);
    if (n <= 0) {
        printf("The number must be greater than zero.\n");
        return 1;
    }

    struct Device *devices = (struct Device *)malloc(n * sizeof(struct Device));
    if (devices == NULL) {
        printf("Memory allocation failed.\n");
        return 1;
    }

    takeDetails(devices, n);

    float hours;
    printf("\nEnter hours to run the devices for: ");
    scanf("%f%*c", &hours);

    /* Use only pointers to loop through the array */
    struct Device *ptr;
    int onCount = 0;
    float totalPower = 0;
    float maxPower = -1;
    struct Device *maxDevice = NULL;

    for (ptr = devices; ptr < devices + n; ptr++) {
        updateHours(ptr, hours);

        float usage = calculatePowerUsage(ptr, hours);
        totalPower += usage;

        if (ptr->isON == 1)
            onCount++;

        if (usage > maxPower) {
            maxPower = usage;
            maxDevice = ptr;
        }
    }

    printf("\n===== Smart Home Summary =====\n");
    printf("Devices ON: %d of %d\n", onCount, n);
    printf("Highest power consumer: %s (%.2f W used)\n", maxDevice->name, maxPower);
    printf("Total power consumption: %.2f W\n", totalPower);

    /* Find the device with the highest hoursUsed, using pointers */
    struct Device *hourMaxDevice = devices;
    for (ptr = devices; ptr < devices + n; ptr++) {
        if (ptr->hoursUsed > hourMaxDevice->hoursUsed)
            hourMaxDevice = ptr;
    }

    printf("\n===== Device Status =====\n");
    for (int i = 0; i < n; i++)
        printDeviceStatus(devices + i);

    printf("\nHighest hours used: %s (%.1f hrs)\n",
        hourMaxDevice->name, hourMaxDevice->hoursUsed);
    if (hourMaxDevice->hoursUsed > 8)
        printf("Warning! %s has exceeded 8 hours of use.\n", hourMaxDevice->name);

    /* Daily energy cost in rupees */
    printf("\nTotal daily energy cost: Rs. %.2f\n", calculateDailyCost(devices, n));

    masterOff(devices, n);
    printf("\nAll devices have been turned OFF.\n");

    free(devices);
    return 0;
}