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

void swapOrders(struct PizzaOrder *a, struct PizzaOrder *b) {
    struct PizzaOrder temp;
    temp = *a;
    *a = *b;
    *b = temp;
}

void printComparison(struct PizzaOrder *a, struct PizzaOrder *b) {
    printf("\n%-15s %-20s %-20s\n", "Field", "Order 1", "Order 2");
    printf("-------------------------------------------------------\n");
    printf("%-15s %-20d %-20d\n", "Order ID", a->orderID, b->orderID);
    printf("%-15s %-20s %-20s\n", "Customer", a->customerName, b->customerName);
    printf("%-15s %-20s %-20s\n", "Street", a->address.street, b->address.street);
    printf("%-15s %-20s %-20s\n", "City", a->address.city, b->address.city);
    printf("%-15s %-20s %-20s\n", "Postal Code", a->address.postalCode, b->address.postalCode);
    printf("%-15s %02d:%02d:%02d             %02d:%02d:%02d\n", "Order Time",
           a->orderTime.hour, a->orderTime.minute, a->orderTime.second,
           b->orderTime.hour, b->orderTime.minute, b->orderTime.second);
    printf("%-15s %02d:%02d:%02d             %02d:%02d:%02d\n", "Delivery Time",
           a->deliveryTime.hour, a->deliveryTime.minute, a->deliveryTime.second,
           b->deliveryTime.hour, b->deliveryTime.minute, b->deliveryTime.second);
    printf("%-15s %-20c %-20c\n", "Pizza Size", a->pizzaSize, b->pizzaSize);
    printf("%-15s %-20.2f %-20.2f\n", "Price", a->price, b->price);
}

int main() {
    struct PizzaOrder o[2];
    int i, j;

    for (i = 0; i < 2; i++) {
        printf("\nEnter details for order %d\n", i + 1);
        printf("Order ID: ");
        scanf("%d", &o[i].orderID);
        printf("Customer name: ");
        scanf(" %[^\n]", o[i].customerName);
        printf("Street: ");
        scanf(" %[^\n]", o[i].address.street);
        printf("City: ");
        scanf(" %[^\n]", o[i].address.city);
        printf("Postal code: ");
        scanf("%s", o[i].address.postalCode);
        printf("Order time (hour minute second): ");
        scanf("%d %d %d", &o[i].orderTime.hour, &o[i].orderTime.minute, &o[i].orderTime.second);
        printf("Pizza size (S/M/L): ");
        scanf(" %c", &o[i].pizzaSize);
        printf("Price: ");
        scanf("%f", &o[i].price);
        o[i].deliveryTime = o[i].orderTime;
    }

    char *c1 = o[0].address.city;
    char *c2 = o[1].address.city;
    int result = 0;
    for (j = 0; c1[j] != '\0' || c2[j] != '\0'; j++) {
        char x = tolower(c1[j]);
        char y = tolower(c2[j]);
        if (x != y) {
            if (x < y)
                result = -1;
            else
                result = 1;
            break;
        }
    }
    if (result < 0)
        printf("\n%s comes first alphabetically\n", c1);
    else if (result > 0)
        printf("\n%s comes first alphabetically\n", c2);
    else
        printf("\nBoth cities are the same\n");

    for (i = 0; i < 2; i++) {
        int k = 0;
        int bad = 0;
        while (o[i].address.postalCode[k] != '\0') {
            if (!isdigit(o[i].address.postalCode[k]))
                bad = 1;
            k++;
        }
        if (bad)
            printf("Invalid\n");
        else
            printf("Postal code of order %d is valid\n", i + 1);
    }

    int t1 = o[0].orderTime.hour * 3600 + o[0].orderTime.minute * 60 + o[0].orderTime.second;
    int t2 = o[1].orderTime.hour * 3600 + o[1].orderTime.minute * 60 + o[1].orderTime.second;
    if (t1 < t2)
        printf("Order 1 was placed earlier\n");
    else if (t2 < t1)
        printf("Order 2 was placed earlier\n");
    else
        printf("Both orders were placed at the same time\n");

    printf("\nBefore swap: %s, %s\n", o[0].customerName, o[1].customerName);
    swapOrders(&o[0], &o[1]);
    printf("After swap: %s, %s\n", o[0].customerName, o[1].customerName);

    int mins;
    do {
        printf("\nMinutes to add (1-120): ");
        scanf("%d", &mins);
    } while (mins < 1 || mins > 120);

    for (i = 0; i < 2; i++) {
        o[i].deliveryTime = o[i].orderTime;
        o[i].deliveryTime.minute += mins;
        while (o[i].deliveryTime.minute >= 60) {
            o[i].deliveryTime.minute -= 60;
            o[i].deliveryTime.hour++;
        }
        if (o[i].deliveryTime.hour >= 24) {
            o[i].deliveryTime.hour = o[i].deliveryTime.hour - 24;
            printf("Next day delivery\n");
        }
    }

    printComparison(&o[0], &o[1]);

    int high = 0;
    for (i = 1; i < 2; i++) {
        if (o[i].price > o[high].price)
            high = i;
    }
    int low = 1 - high;
    if (o[high].price == o[low].price)
        printf("\nBoth orders have the same price\n");
    else
        printf("\nOrder %d (%s) has the higher price, difference is %.2f\n",
               high + 1, o[high].customerName, o[high].price - o[low].price);

    return 0;
}
