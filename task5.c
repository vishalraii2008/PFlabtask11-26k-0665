#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    char *studentName;
    char rollNumber[15];
    char seatNumber[12];
    int hallNumber;
} Seat;

int isValidRoll(const char *roll) {
    int i;
    int len = strlen(roll);
    if (len < 6 || len > 12)
        return 0;
    for (i = 0; i < len; i++) {
        if (!isalnum((unsigned char)roll[i]))
            return 0;
    }
    return 1;
}

int sameRoll(const char *a, const char *b) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (tolower((unsigned char)a[i]) != tolower((unsigned char)b[i]))
            return 0;
        i++;
    }
    return a[i] == b[i];
}

int cmpRoll(const char *a, const char *b) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        int x = tolower((unsigned char)a[i]);
        int y = tolower((unsigned char)b[i]);
        if (x != y)
            return x - y;
        i++;
    }
    return tolower((unsigned char)a[i]) - tolower((unsigned char)b[i]);
}

int findRoll(Seat *arr, int n, const char *roll) {
    int i;
    for (i = 0; i < n; i++) {
        if (sameRoll(arr[i].rollNumber, roll))
            return i;
    }
    return -1;
}

void sortSeats(Seat *arr, int n) {
    int i, j;
    Seat temp;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (cmpRoll(arr[j].rollNumber, arr[j + 1].rollNumber) > 0) {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

void assignSeats(Seat *arr, int n, int cap) {
    int i;
    sortSeats(arr, n);
    for (i = 0; i < n; i++) {
        arr[i].hallNumber = i / cap + 1;
        snprintf(arr[i].seatNumber, sizeof(arr[i].seatNumber), "H%d-S%02d", arr[i].hallNumber, i % cap + 1);
    }
}

void showPlan(Seat *arr, int n) {
    int i;
    int hall = 0;
    if (n == 0) {
        printf("No students registered\n");
        return;
    }
    for (i = 0; i < n; i++) {
        if (arr[i].hallNumber != hall) {
            hall = arr[i].hallNumber;
            printf("\n--- Hall %d ---\n", hall);
            printf("%-8s %-15s %s\n", "Seat", "Roll Number", "Name");
        }
        printf("%-8s %-15s %s\n", arr[i].seatNumber, arr[i].rollNumber, arr[i].studentName);
    }
}

int main() {
    int n = 0;
    int cap;
    int choice;
    Seat *arr = (Seat *)malloc(sizeof(Seat));
    if (arr == NULL) {
        printf("Memory allocation failed\n");
        return 1;
    }

    printf("Enter hall capacity: ");
    scanf("%d", &cap);
    while (cap < 1) {
        printf("Capacity must be at least 1, enter again: ");
        scanf("%d", &cap);
    }

    do {
        printf("\n1. Add student\n2. Remove student\n3. Search by roll number\n4. Show seating plan\n0. Exit\n");
        printf("Choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            char roll[50];
            char name[100];
            printf("Roll number: ");
            scanf("%s", roll);
            if (!isValidRoll(roll)) {
                printf("Invalid roll number\n");
                continue;
            }
            if (findRoll(arr, n, roll) != -1) {
                printf("Roll number already exists\n");
                continue;
            }
            printf("Student name: ");
            scanf(" %[^\n]", name);

            Seat *temp = (Seat *)realloc(arr, (n + 1) * sizeof(Seat));
            if (temp == NULL) {
                printf("Memory allocation failed\n");
                continue;
            }
            arr = temp;
            arr[n].studentName = (char *)malloc(strlen(name) + 1);
            strcpy(arr[n].studentName, name);
            strcpy(arr[n].rollNumber, roll);
            n++;
            assignSeats(arr, n, cap);
            printf("Student added\n");
        }
        else if (choice == 2) {
            char roll[50];
            printf("Roll number to remove: ");
            scanf("%s", roll);
            int pos = findRoll(arr, n, roll);
            if (pos == -1) {
                printf("Student not found\n");
                continue;
            }
            int i;
            free(arr[pos].studentName);
            for (i = pos; i < n - 1; i++)
                arr[i] = arr[i + 1];
            n--;
            if (n > 0) {
                Seat *temp = (Seat *)realloc(arr, n * sizeof(Seat));
                if (temp != NULL)
                    arr = temp;
            }
            assignSeats(arr, n, cap);
            printf("Student removed\n");
        }
        else if (choice == 3) {
            char roll[50];
            printf("Roll number to search: ");
            scanf("%s", roll);
            int pos = findRoll(arr, n, roll);
            if (pos == -1)
                printf("Student not found\n");
            else
                printf("%s (%s) is seated at %s in Hall %d\n", arr[pos].studentName,
                       arr[pos].rollNumber, arr[pos].seatNumber, arr[pos].hallNumber);
        }
        else if (choice == 4) {
            showPlan(arr, n);
        }
    } while (choice != 0);

    showPlan(arr, n);

    int i;
    for (i = 0; i < n; i++)
        free(arr[i].studentName);
    free(arr);

    return 0;
}
