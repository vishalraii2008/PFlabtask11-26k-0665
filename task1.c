#include <stdio.h>
#include <string.h>

typedef struct {
    char customerName[30];
    int cardNumber;
    int cupsBought;
    float totalSpent;
} LoyaltyCard;

void printCard(LoyaltyCard c) {
    printf("============================\n");
    printf("   BREW HAVEN LOYALTY CARD\n");
    printf("============================\n");
    printf("Name   : %s\n", c.customerName);
    printf("Card # : %d\n", c.cardNumber);
    printf("Cups   : %d\n", c.cupsBought);
    printf("Spent  : Rs. %.2f\n", c.totalSpent);
    printf("============================\n");
}

void addCups(LoyaltyCard *c, int cups, float pricePerCup) {
    c->cupsBought += cups;
    c->totalSpent += cups * pricePerCup;
}

int main() {
    LoyaltyCard c1, c2;
    int i;

    for (i = 1; i <= 2; i++) {
        LoyaltyCard *p = (i == 1) ? &c1 : &c2;
        printf("Enter details for customer %d\n", i);
        printf("Name: ");
        scanf(" %[^\n]", p->customerName);
        printf("Card number: ");
        scanf("%d", &p->cardNumber);
        printf("Cups bought: ");
        scanf("%d", &p->cupsBought);
        printf("Total spent: ");
        scanf("%f", &p->totalSpent);
    }

    if (c1.cupsBought > c2.cupsBought)
        printf("\n%s has bought more cups\n", c1.customerName);
    else if (c2.cupsBought > c1.cupsBought)
        printf("\n%s has bought more cups\n", c2.customerName);
    else
        printf("\nBoth customers have bought the same number of cups\n");

    printf("\n");
    printCard(c1);
    printf("\n");
    printCard(c2);

    float avg1 = 0, avg2 = 0;
    if (c1.cupsBought > 0)
        avg1 = c1.totalSpent / c1.cupsBought;
    if (c2.cupsBought > 0)
        avg2 = c2.totalSpent / c2.cupsBought;
    printf("\nAverage spent per cup for %s: Rs. %.2f\n", c1.customerName, avg1);
    printf("Average spent per cup for %s: Rs. %.2f\n", c2.customerName, avg2);

    for (i = 1; i <= 2; i++) {
        LoyaltyCard *p = (i == 1) ? &c1 : &c2;
        int tier;
        if (p->cupsBought < 10)
            tier = 0;
        else if (p->cupsBought < 25)
            tier = 1;
        else if (p->cupsBought < 50)
            tier = 2;
        else
            tier = 3;

        printf("%s tier: ", p->customerName);
        switch (tier) {
            case 0:
                printf("Bronze\n");
                break;
            case 1:
                printf("Silver\n");
                break;
            case 2:
                printf("Gold\n");
                break;
            case 3:
                printf("Platinum\n");
                break;
        }
    }

    int cups;
    float price;
    printf("\nNew purchase for %s\n", c1.customerName);
    printf("Cups: ");
    scanf("%d", &cups);
    printf("Price per cup: ");
    scanf("%f", &price);
    addCups(&c1, cups, price);

    printf("New purchase for %s\n", c2.customerName);
    printf("Cups: ");
    scanf("%d", &cups);
    printf("Price per cup: ");
    scanf("%f", &price);
    addCups(&c2, cups, price);

    for (i = 1; i <= 2; i++) {
        LoyaltyCard *p = (i == 1) ? &c1 : &c2;
        int left = p->cupsBought;
        int bonus;
        int total = 0;
        while (left >= 10) {
            bonus = left / 10;
            p->cupsBought += bonus;
            total += bonus;
            left = left % 10 + bonus;
        }
        printf("\n%s got %d bonus cups\n", p->customerName, total);
    }

    printf("\n");
    printCard(c1);
    printf("\n");
    printCard(c2);

    return 0;
}
