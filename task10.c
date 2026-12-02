#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    int month;
    int year;
} Date;

typedef struct {
    char medicineName[40];
    int quantityAvailable;
    float unitPrice;
    int reorderLevel;
    Date expiry;
} Medicine;

int sameName(const char *a, const char *b) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (tolower((unsigned char)a[i]) != tolower((unsigned char)b[i]))
            return 0;
        i++;
    }
    return a[i] == b[i];
}

int findMedicine(Medicine *m, int n, const char *name) {
    int i;
    for (i = 0; i < n; i++) {
        if (sameName(m[i].medicineName, name))
            return i;
    }
    return -1;
}

void printMedicine(Medicine *m) {
    printf("Name: %s\n", m->medicineName);
    printf("Quantity: %d\n", m->quantityAvailable);
    printf("Unit price: Rs. %.2f\n", m->unitPrice);
    printf("Reorder level: %d\n", m->reorderLevel);
    printf("Expiry: %02d/%d\n", m->expiry.month, m->expiry.year);
}

void showInventory(Medicine *m, int n) {
    int i;
    if (n == 0) {
        printf("Inventory is empty\n");
        return;
    }
    printf("\n%-20s %-8s %-10s %-8s %-8s\n", "Name", "Qty", "Price", "Reorder", "Expiry");
    for (i = 0; i < n; i++)
        printf("%-20s %-8d %-10.2f %-8d %02d/%d\n", m[i].medicineName, m[i].quantityAvailable,
               m[i].unitPrice, m[i].reorderLevel, m[i].expiry.month, m[i].expiry.year);
}

int main() {
    int n = 0;
    int choice, i;
    Medicine *m = (Medicine *)malloc(sizeof(Medicine));
    if (m == NULL) {
        printf("Memory allocation failed\n");
        return 1;
    }

    do {
        printf("\n1. Add medicine\n2. Remove medicine\n3. Sell\n4. Restock\n5. Search\n");
        printf("6. Total inventory value\n7. Low stock alerts\n8. Expiry check\n9. Highest stock value\n0. Exit\n");
        printf("Choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            Medicine t;
            printf("Medicine name: ");
            scanf(" %[^\n]", t.medicineName);
            if (findMedicine(m, n, t.medicineName) != -1) {
                printf("Medicine already exists\n");
                continue;
            }
            printf("Quantity: ");
            scanf("%d", &t.quantityAvailable);
            printf("Unit price: ");
            scanf("%f", &t.unitPrice);
            printf("Reorder level: ");
            scanf("%d", &t.reorderLevel);
            printf("Expiry (month year): ");
            scanf("%d %d", &t.expiry.month, &t.expiry.year);
            if (t.quantityAvailable < 0 || t.unitPrice < 0 || t.expiry.month < 1 || t.expiry.month > 12) {
                printf("Invalid details\n");
                continue;
            }
            Medicine *temp = (Medicine *)realloc(m, (n + 1) * sizeof(Medicine));
            if (temp == NULL) {
                printf("Memory allocation failed\n");
                continue;
            }
            m = temp;
            m[n] = t;
            n++;
            printf("Medicine added\n");
        }
        else if (choice == 2) {
            char name[40];
            printf("Medicine name to remove: ");
            scanf(" %[^\n]", name);
            int pos = findMedicine(m, n, name);
            if (pos == -1) {
                printf("Medicine not found\n");
                continue;
            }
            for (i = pos; i < n - 1; i++)
                m[i] = m[i + 1];
            n--;
            if (n > 0) {
                Medicine *temp = (Medicine *)realloc(m, n * sizeof(Medicine));
                if (temp != NULL)
                    m = temp;
            }
            printf("Medicine removed\n");
        }
        else if (choice == 3) {
            char name[40];
            int qty;
            printf("Medicine name: ");
            scanf(" %[^\n]", name);
            int pos = findMedicine(m, n, name);
            if (pos == -1) {
                printf("Medicine not found\n");
                continue;
            }
            printf("Quantity to sell: ");
            scanf("%d", &qty);
            if (qty < 1) {
                printf("Invalid quantity\n");
                continue;
            }
            if (qty > m[pos].quantityAvailable) {
                printf("Not enough stock, only %d available\n", m[pos].quantityAvailable);
                continue;
            }
            m[pos].quantityAvailable -= qty;
            printf("Bill amount: Rs. %.2f\n", qty * m[pos].unitPrice);
        }
        else if (choice == 4) {
            char name[40];
            int qty;
            printf("Medicine name: ");
            scanf(" %[^\n]", name);
            int pos = findMedicine(m, n, name);
            if (pos == -1) {
                printf("Medicine not found\n");
                continue;
            }
            printf("Quantity to add: ");
            scanf("%d", &qty);
            if (qty < 1) {
                printf("Invalid quantity\n");
                continue;
            }
            m[pos].quantityAvailable += qty;
            printf("New quantity: %d\n", m[pos].quantityAvailable);
        }
        else if (choice == 5) {
            char name[40];
            printf("Medicine name to search: ");
            scanf(" %[^\n]", name);
            int pos = findMedicine(m, n, name);
            if (pos == -1)
                printf("Medicine not found\n");
            else
                printMedicine(&m[pos]);
        }
        else if (choice == 6) {
            float total = 0;
            for (i = 0; i < n; i++)
                total += m[i].quantityAvailable * m[i].unitPrice;
            printf("Total inventory value: Rs. %.2f\n", total);
        }
        else if (choice == 7) {
            int found = 0;
            for (i = 0; i < n; i++) {
                if (m[i].quantityAvailable < m[i].reorderLevel) {
                    printf("LOW STOCK: %s (qty %d, reorder level %d)\n", m[i].medicineName,
                           m[i].quantityAvailable, m[i].reorderLevel);
                    found = 1;
                }
            }
            if (!found)
                printf("No low stock medicines\n");
        }
        else if (choice == 8) {
            int cm, cy;
            int foundExp = 0, foundSoon = 0;
            printf("Current month and year: ");
            scanf("%d %d", &cm, &cy);
            printf("\nExpired medicines:\n");
            for (i = 0; i < n; i++) {
                int diff = (m[i].expiry.year - cy) * 12 + (m[i].expiry.month - cm);
                if (diff < 0) {
                    printf("%s (expired %02d/%d)\n", m[i].medicineName, m[i].expiry.month, m[i].expiry.year);
                    foundExp = 1;
                }
            }
            if (!foundExp)
                printf("None\n");
            printf("\nExpiring within 3 months:\n");
            for (i = 0; i < n; i++) {
                int diff = (m[i].expiry.year - cy) * 12 + (m[i].expiry.month - cm);
                if (diff >= 0 && diff <= 3) {
                    printf("%s (expires %02d/%d)\n", m[i].medicineName, m[i].expiry.month, m[i].expiry.year);
                    foundSoon = 1;
                }
            }
            if (!foundSoon)
                printf("None\n");
        }
        else if (choice == 9) {
            if (n == 0) {
                printf("Inventory is empty\n");
                continue;
            }
            int best = 0;
            for (i = 1; i < n; i++) {
                if (m[i].quantityAvailable * m[i].unitPrice > m[best].quantityAvailable * m[best].unitPrice)
                    best = i;
            }
            printf("Highest stock value: %s (Rs. %.2f)\n", m[best].medicineName,
                   m[best].quantityAvailable * m[best].unitPrice);
        }
    } while (choice != 0);

    showInventory(m, n);
    free(m);
    return 0;
}
