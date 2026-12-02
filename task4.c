#include <stdio.h>
#include <string.h>

typedef struct {
    char deviceName[30];
    char deviceType;
    float powerRating;
    int isOn;
    int level;
    float hoursUsed;
} Device;

void toggleDevice(Device *d) {
    if (d->isOn == 1) {
        d->isOn = 0;
        d->level = 0;
    } else {
        d->isOn = 1;
        d->level = 3;
    }
}

void setLevel(Device *d, int newLevel) {
    if (newLevel < 0 || newLevel > 5) {
        printf("Level must be between 0 and 5\n");
        return;
    }
    if (d->isOn == 0) {
        printf("Device is OFF, turn it ON first\n");
        return;
    }
    d->level = newLevel;
}

float calculatePowerUsage(Device *d, float hours) {
    if (d->isOn == 1)
        return d->powerRating * hours * (d->level / 5.0);
    return 0;
}

void updateHours(Device *d, float hours) {
    if (d->isOn == 1)
        d->hoursUsed += hours;
}

void printDeviceStatus(Device *d) {
    char *type;
    if (d->deviceType == 'L')
        type = "Light";
    else if (d->deviceType == 'F')
        type = "Fan";
    else
        type = "AC";
    printf("%s [%s] : %s (Level %d) : %.0fW : %.1f hrs\n", d->deviceName, type,
           d->isOn ? "ON" : "OFF", d->level, d->powerRating, d->hoursUsed);
}

void masterOff(Device *devices, int n) {
    int i;
    for (i = 0; i < n; i++) {
        (devices + i)->isOn = 0;
        (devices + i)->level = 0;
    }
}

int main() {
    int n, i;
    printf("Number of devices: ");
    scanf("%d", &n);
    Device devices[n];

    for (i = 0; i < n; i++) {
        printf("\nDevice %d\n", i + 1);
        printf("Name: ");
        scanf(" %[^\n]", devices[i].deviceName);
        printf("Type (L/F/C): ");
        scanf(" %c", &devices[i].deviceType);
        printf("Power rating (W): ");
        scanf("%f", &devices[i].powerRating);
        printf("State (1 = ON, 0 = OFF): ");
        scanf("%d", &devices[i].isOn);
        printf("Level (0-5): ");
        scanf("%d", &devices[i].level);
        printf("Hours used: ");
        scanf("%f", &devices[i].hoursUsed);
        if (devices[i].isOn == 0)
            devices[i].level = 0;
    }

    int pos, lvl;
    float hrs;

    printf("\nEnter device number to toggle: ");
    scanf("%d", &pos);
    if (pos >= 1 && pos <= n)
        toggleDevice(&devices[pos - 1]);

    printf("Enter device number to set level: ");
    scanf("%d", &pos);
    printf("New level: ");
    scanf("%d", &lvl);
    if (pos >= 1 && pos <= n)
        setLevel(&devices[pos - 1], lvl);

    printf("Enter device number to add hours: ");
    scanf("%d", &pos);
    printf("Hours to add: ");
    scanf("%f", &hrs);
    if (pos >= 1 && pos <= n)
        updateHours(&devices[pos - 1], hrs);

    Device *ptr;
    int onCount = 0;
    float totalUsage = 0;
    float maxUsage = -1;
    Device *maxDev = NULL;
    Device *maxHours = &devices[0];

    for (ptr = devices; ptr < devices + n; ptr++) {
        float usage = calculatePowerUsage(ptr, ptr->hoursUsed);
        if (ptr->isOn == 1)
            onCount++;
        if (usage > maxUsage) {
            maxUsage = usage;
            maxDev = ptr;
        }
        totalUsage += usage;
        if (ptr->hoursUsed > maxHours->hoursUsed)
            maxHours = ptr;
    }

    printf("\n--- Device Status ---\n");
    for (ptr = devices; ptr < devices + n; ptr++)
        printDeviceStatus(ptr);

    printf("\nDevices ON: %d\n", onCount);
    printf("Most power consuming device: %s (%.2f Wh)\n", maxDev->deviceName, maxUsage);
    printf("Total power consumption: %.2f Wh\n", totalUsage);

    printf("Highest hours used: %s (%.1f hrs)\n", maxHours->deviceName, maxHours->hoursUsed);
    if (maxHours->hoursUsed > 8)
        printf("WARNING: %s has been used for more than 8 hours\n", maxHours->deviceName);

    float cost = (totalUsage / 1000.0) * 15;
    printf("Total daily energy cost: Rs. %.2f\n", cost);

    masterOff(devices, n);
    printf("\nAfter master off:\n");
    for (ptr = devices; ptr < devices + n; ptr++)
        printDeviceStatus(ptr);

    return 0;
}
