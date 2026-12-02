#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int hour;
    int minute;
    float temperature;
} Reading;

int main() {
    int n = 0;
    int choice, i;
    float high, low;
    Reading *r = (Reading *)malloc(sizeof(Reading));
    if (r == NULL) {
        printf("Memory allocation failed\n");
        return 1;
    }

    printf("High alert threshold: ");
    scanf("%f", &high);
    printf("Low alert threshold: ");
    scanf("%f", &low);

    do {
        printf("\n1. Add reading\n2. Delete reading\n3. Show summary report\n0. Exit\n");
        printf("Choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            int h, m;
            float t;
            printf("Time (hour minute): ");
            scanf("%d %d", &h, &m);
            if (h < 0 || h > 23 || m < 0 || m > 59) {
                printf("Invalid time\n");
                continue;
            }
            if (n > 0) {
                int prev = r[n - 1].hour * 60 + r[n - 1].minute;
                if (h * 60 + m < prev) {
                    printf("Time is earlier than the previous reading, rejected\n");
                    continue;
                }
            }
            printf("Temperature: ");
            scanf("%f", &t);
            Reading *temp = (Reading *)realloc(r, (n + 1) * sizeof(Reading));
            if (temp == NULL) {
                printf("Memory allocation failed\n");
                continue;
            }
            r = temp;
            r[n].hour = h;
            r[n].minute = m;
            r[n].temperature = t;
            n++;
            printf("Reading added\n");
        }
        else if (choice == 2) {
            int pos;
            if (n == 0) {
                printf("No readings to delete\n");
                continue;
            }
            printf("Reading number to delete (1-%d): ", n);
            scanf("%d", &pos);
            if (pos < 1 || pos > n) {
                printf("Invalid number\n");
                continue;
            }
            for (i = pos - 1; i < n - 1; i++)
                r[i] = r[i + 1];
            n--;
            if (n > 0) {
                Reading *temp = (Reading *)realloc(r, n * sizeof(Reading));
                if (temp != NULL)
                    r = temp;
            }
            printf("Reading deleted\n");
        }
        else if (choice == 3) {
            if (n == 0) {
                printf("No readings yet\n");
                continue;
            }

            printf("\n%-5s %-8s %-10s\n", "No.", "Time", "Temp (C)");
            for (i = 0; i < n; i++)
                printf("%-5d %02d:%02d    %-10.1f\n", i + 1, r[i].hour, r[i].minute, r[i].temperature);

            int maxI = 0, minI = 0;
            int highCount = 0, lowCount = 0;
            float sum = 0;
            int run = 0, bestRun = 0, bestEnd = -1;

            for (i = 0; i < n; i++) {
                if (r[i].temperature > r[maxI].temperature)
                    maxI = i;
                if (r[i].temperature < r[minI].temperature)
                    minI = i;
                if (r[i].temperature > high) {
                    highCount++;
                    run++;
                    if (run > bestRun) {
                        bestRun = run;
                        bestEnd = i;
                    }
                } else {
                    run = 0;
                }
                if (r[i].temperature < low)
                    lowCount++;
                sum += r[i].temperature;
            }

            printf("\nHighest temperature: %.1f at %02d:%02d\n", r[maxI].temperature, r[maxI].hour, r[maxI].minute);
            printf("Lowest temperature: %.1f at %02d:%02d\n", r[minI].temperature, r[minI].hour, r[minI].minute);
            printf("Readings above high threshold: %d\n", highCount);
            printf("Readings below low threshold: %d\n", lowCount);
            printf("Average temperature: %.2f\n", sum / n);
            printf("Temperature range: %.1f\n", r[maxI].temperature - r[minI].temperature);

            int found = 0;
            for (i = 1; i < n; i++) {
                float diff = r[i].temperature - r[i - 1].temperature;
                if (diff < 0)
                    diff = -diff;
                if (diff > 5) {
                    printf("Sudden change of %.1f between %02d:%02d and %02d:%02d\n", diff,
                           r[i - 1].hour, r[i - 1].minute, r[i].hour, r[i].minute);
                    found = 1;
                }
            }
            if (!found)
                printf("No sudden changes found\n");

            if (bestRun > 0) {
                int start = bestEnd - bestRun + 1;
                printf("Longest alert period: %d readings (%02d:%02d to %02d:%02d)\n", bestRun,
                       r[start].hour, r[start].minute, r[bestEnd].hour, r[bestEnd].minute);
            } else {
                printf("No high alert period\n");
            }
        }
    } while (choice != 0);

    free(r);
    return 0;
}
