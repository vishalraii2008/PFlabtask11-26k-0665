#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char customerName[50];
    char carType;
    int duration;
    char unit;
    float totalCost;
} Rental;

float hourRate(char t) {
    if (t == 'E')
        return 500;
    if (t == 'S')
        return 800;
    return 1500;
}

float dayRate(char t) {
    if (t == 'E')
        return 8000;
    if (t == 'S')
        return 12000;
    return 22000;
}

int toHours(Rental *r) {
    if (r->unit == 'D')
        return r->duration * 24;
    return r->duration;
}

float getDiscount(Rental *r) {
    int hours = toHours(r);
    if (hours > 7 * 24)
        return 0.10;
    if (hours > 3 * 24)
        return 0.05;
    return 0;
}

float baseCost(Rental *r) {
    if (r->unit == 'D')
        return r->duration * dayRate(r->carType);
    return r->duration * hourRate(r->carType);
}

int main() {
    int fleet[3] = {3, 2, 2};
    int rented[3] = {0, 0, 0};
    float typeRevenue[3] = {0, 0, 0};
    char types[] = "ESL";
    char *typeNames[] = {"Economy", "Sedan", "Luxury"};
    int n = 0;
    int i;
    char again;
    Rental *r = NULL;

    printf("Fleet: Economy %d, Sedan %d, Luxury %d\n", fleet[0], fleet[1], fleet[2]);

    do {
        Rental temp;
        printf("\nCustomer name: ");
        scanf(" %[^\n]", temp.customerName);
        printf("Car type (E = Economy, S = Sedan, L = Luxury): ");
        scanf(" %c", &temp.carType);
        if (temp.carType != 'E' && temp.carType != 'S' && temp.carType != 'L') {
            printf("Invalid car type\n");
            printf("Add another rental? (y/n): ");
            scanf(" %c", &again);
            continue;
        }
        printf("Duration: ");
        scanf("%d", &temp.duration);
        printf("Unit (H = hours, D = days): ");
        scanf(" %c", &temp.unit);
        if (temp.duration < 1 || (temp.unit != 'H' && temp.unit != 'D')) {
            printf("Invalid duration or unit\n");
            printf("Add another rental? (y/n): ");
            scanf(" %c", &again);
            continue;
        }

        int idx = strchr(types, temp.carType) - types;
        if (rented[idx] >= fleet[idx]) {
            printf("No %s car available, rental rejected\n", typeNames[idx]);
        } else {
            Rental *p = (Rental *)realloc(r, (n + 1) * sizeof(Rental));
            if (p == NULL) {
                printf("Memory allocation failed\n");
                return 1;
            }
            r = p;
            r[n] = temp;
            float cost = baseCost(&r[n]);
            cost = cost - cost * getDiscount(&r[n]);
            cost = cost + cost * 0.16;
            r[n].totalCost = cost;
            rented[idx]++;
            n++;
            printf("Rental recorded\n");
        }

        printf("Add another rental? (y/n): ");
        scanf(" %c", &again);
    } while (again == 'y' || again == 'Y');

    if (n == 0) {
        printf("\nNo rentals today\n");
        return 0;
    }

    Rental *ptr;
    int totalHours = 0;
    float totalRevenue = 0;
    Rental *longest = r;

    for (ptr = r; ptr < r + n; ptr++) {
        totalHours += toHours(ptr);
        totalRevenue += ptr->totalCost;
        if (toHours(ptr) > toHours(longest))
            longest = ptr;
        typeRevenue[strchr(types, ptr->carType) - types] += ptr->totalCost;
    }

    for (ptr = r; ptr < r + n; ptr++) {
        float base = baseCost(ptr);
        float disc = getDiscount(ptr);
        float afterDisc = base - base * disc;
        float tax = afterDisc * 0.16;
        float rate;
        char *unitName;
        if (ptr->unit == 'D') {
            rate = dayRate(ptr->carType);
            unitName = "day";
        } else {
            rate = hourRate(ptr->carType);
            unitName = "hour";
        }
        printf("\n==============================\n");
        printf("          INVOICE\n");
        printf("==============================\n");
        printf("Customer : %s\n", ptr->customerName);
        printf("Car type : %s\n", typeNames[strchr(types, ptr->carType) - types]);
        printf("Duration : %d %s(s) = %d hours\n", ptr->duration, unitName, toHours(ptr));
        printf("Rate     : Rs. %.2f per %s\n", rate, unitName);
        printf("Base     : Rs. %.2f\n", base);
        printf("Discount : %.0f%% (Rs. %.2f)\n", disc * 100, base * disc);
        printf("Tax 16%%  : Rs. %.2f\n", tax);
        printf("Total    : Rs. %.2f\n", ptr->totalCost);
        printf("==============================\n");
    }

    printf("\n--- Summary of the day ---\n");
    printf("Total rental time: %d hours\n", totalHours);
    printf("Longest rental: %s (%d hours)\n", longest->customerName, toHours(longest));
    printf("Average rental duration: %.2f hours\n", (float)totalHours / n);
    printf("Total revenue: Rs. %.2f\n", totalRevenue);
    for (i = 0; i < 3; i++)
        printf("%s revenue: Rs. %.2f\n", typeNames[i], typeRevenue[i]);

    free(r);
    return 0;
}
