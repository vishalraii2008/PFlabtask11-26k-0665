#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int gateID;
    int entries;
    int exits;
    int isOpen;
} Gate;

int totalEntries(Gate *g, int n) {
    int i, sum = 0;
    for (i = 0; i < n; i++)
        sum += g[i].entries;
    return sum;
}

int totalExits(Gate *g, int n) {
    int i, sum = 0;
    for (i = 0; i < n; i++)
        sum += g[i].exits;
    return sum;
}

int findGate(Gate *g, int n, int id) {
    int i;
    for (i = 0; i < n; i++) {
        if (g[i].gateID == id)
            return i;
    }
    return -1;
}

void showReport(Gate *g, int n, int capacity) {
    int i, j;
    int total = totalEntries(g, n);
    int inside = total - totalExits(g, n);

    if (n == 0) {
        printf("No gates\n");
        return;
    }

    Gate *sorted = (Gate *)malloc(n * sizeof(Gate));
    for (i = 0; i < n; i++)
        sorted[i] = g[i];
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (sorted[j].entries < sorted[j + 1].entries) {
                Gate temp = sorted[j];
                sorted[j] = sorted[j + 1];
                sorted[j + 1] = temp;
            }
        }
    }

    int best = 0;
    for (i = 1; i < n; i++) {
        if (g[i].entries > g[best].entries)
            best = i;
    }

    printf("\nTotal attendees: %d\n", total);
    printf("People currently inside: %d / %d\n", inside, capacity);
    printf("Gate with highest attendance: Gate %d (%d entries)\n", g[best].gateID, g[best].entries);

    printf("\n%-8s %-10s %-8s %-8s %-10s\n", "Gate", "Entries", "Exits", "Status", "Share");
    for (i = 0; i < n; i++) {
        float share = 0;
        if (total > 0)
            share = g[i].entries * 100.0 / total;
        printf("%-8d %-10d %-8d %-8s %.2f%%\n", g[i].gateID, g[i].entries, g[i].exits,
               g[i].isOpen ? "Open" : "Closed", share);
    }

    printf("\nGates sorted by attendance (highest to lowest):\n");
    for (i = 0; i < n; i++)
        printf("Gate %d - %d entries\n", sorted[i].gateID, sorted[i].entries);

    free(sorted);
}

int main() {
    int n, i, capacity, choice;
    printf("Maximum venue capacity: ");
    scanf("%d", &capacity);
    printf("Initial number of gates: ");
    scanf("%d", &n);

    Gate *g = (Gate *)malloc(n * sizeof(Gate));
    if (g == NULL) {
        printf("Memory allocation failed\n");
        return 1;
    }
    for (i = 0; i < n; i++) {
        g[i].gateID = i + 1;
        g[i].entries = 0;
        g[i].exits = 0;
        g[i].isOpen = 1;
    }

    do {
        printf("\n1. Add gate\n2. Record entries\n3. Record exits\n4. Close gate\n5. Show report\n0. Exit\n");
        printf("Choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            Gate *temp = (Gate *)realloc(g, (n + 1) * sizeof(Gate));
            if (temp == NULL) {
                printf("Memory allocation failed\n");
                continue;
            }
            g = temp;
            g[n].gateID = n + 1;
            g[n].entries = 0;
            g[n].exits = 0;
            g[n].isOpen = 1;
            n++;
            printf("Gate %d added\n", n);
        }
        else if (choice == 2 || choice == 3) {
            int id, count;
            printf("Gate number: ");
            scanf("%d", &id);
            int pos = findGate(g, n, id);
            if (pos == -1) {
                printf("Gate not found\n");
                continue;
            }
            printf("Number of people: ");
            scanf("%d", &count);
            if (count < 1) {
                printf("Invalid number\n");
                continue;
            }
            int inside = totalEntries(g, n) - totalExits(g, n);

            if (choice == 2) {
                if (g[pos].isOpen == 0) {
                    printf("Gate is closed, entry not allowed\n");
                    continue;
                }
                if (inside + count > capacity) {
                    printf("Entry rejected, capacity of %d would be exceeded\n", capacity);
                    continue;
                }
                g[pos].entries += count;
                inside += count;
                printf("Entry recorded\n");
                if (inside * 100 >= capacity * 90)
                    printf("WARNING: venue has reached 90%% of its capacity\n");
            } else {
                if (count > inside) {
                    printf("Exit rejected, only %d people are inside\n", inside);
                    continue;
                }
                g[pos].exits += count;
                printf("Exit recorded\n");
            }
        }
        else if (choice == 4) {
            int id;
            printf("Gate number to close: ");
            scanf("%d", &id);
            int pos = findGate(g, n, id);
            if (pos == -1)
                printf("Gate not found\n");
            else {
                g[pos].isOpen = 0;
                printf("Gate %d closed\n", id);
            }
        }
        else if (choice == 5) {
            showReport(g, n, capacity);
        }
    } while (choice != 0);

    showReport(g, n, capacity);
    free(g);
    return 0;
}
