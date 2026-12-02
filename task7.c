#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int day;
    int month;
    int year;
} Date;

typedef struct {
    char bookTitle[60];
    char memberID[10];
    Date checkoutTime;
    int returnDueDays;
    Date dueDate;
} Checkout;

int isLeap(int y) {
    return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
}

int daysInMonth(int m, int y) {
    int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (m == 2 && isLeap(y))
        return 29;
    return days[m - 1];
}

void calculateDueDate(Checkout *c) {
    int i;
    c->dueDate = c->checkoutTime;
    for (i = 0; i < c->returnDueDays; i++) {
        c->dueDate.day++;
        if (c->dueDate.day > daysInMonth(c->dueDate.month, c->dueDate.year)) {
            c->dueDate.day = 1;
            c->dueDate.month++;
            if (c->dueDate.month > 12) {
                c->dueDate.month = 1;
                c->dueDate.year++;
            }
        }
    }
}

int validDate(Date d) {
    if (d.year < 1 || d.month < 1 || d.month > 12)
        return 0;
    if (d.day < 1 || d.day > daysInMonth(d.month, d.year))
        return 0;
    return 1;
}

int dateCompare(Date a, Date b) {
    if (a.year != b.year)
        return a.year - b.year;
    if (a.month != b.month)
        return a.month - b.month;
    return a.day - b.day;
}

int countBooks(Checkout *arr, int n, const char *id) {
    int i, count = 0;
    for (i = 0; i < n; i++) {
        if (strcmp(arr[i].memberID, id) == 0)
            count++;
    }
    return count;
}

int main() {
    int n = 0;
    int choice, i;
    Checkout *arr = (Checkout *)malloc(sizeof(Checkout));
    if (arr == NULL) {
        printf("Memory allocation failed\n");
        return 1;
    }

    do {
        printf("\n1. New checkout\n2. Return a book\n3. Overdue books\n4. Books per member\n5. Show all checkouts\n0. Exit\n");
        printf("Choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            Checkout c;
            printf("Member ID: ");
            scanf("%s", c.memberID);
            if (countBooks(arr, n, c.memberID) >= 3) {
                printf("Error: member already has 3 books checked out\n");
                continue;
            }
            printf("Book title: ");
            scanf(" %[^\n]", c.bookTitle);
            printf("Checkout date (day month year): ");
            scanf("%d %d %d", &c.checkoutTime.day, &c.checkoutTime.month, &c.checkoutTime.year);
            if (!validDate(c.checkoutTime)) {
                printf("Invalid date\n");
                continue;
            }
            printf("Return period in days: ");
            scanf("%d", &c.returnDueDays);
            if (c.returnDueDays < 1) {
                printf("Invalid return period\n");
                continue;
            }
            calculateDueDate(&c);

            Checkout *temp = (Checkout *)realloc(arr, (n + 1) * sizeof(Checkout));
            if (temp == NULL) {
                printf("Memory allocation failed\n");
                continue;
            }
            arr = temp;
            arr[n] = c;
            n++;
            printf("Due date: %02d/%02d/%d\n", c.dueDate.day, c.dueDate.month, c.dueDate.year);
        }
        else if (choice == 2) {
            char id[10];
            char title[60];
            int pos = -1;
            printf("Member ID: ");
            scanf("%s", id);
            printf("Book title: ");
            scanf(" %[^\n]", title);
            for (i = 0; i < n; i++) {
                if (strcmp(arr[i].memberID, id) == 0 && strcmp(arr[i].bookTitle, title) == 0) {
                    pos = i;
                    break;
                }
            }
            if (pos == -1) {
                printf("Record not found\n");
                continue;
            }
            for (i = pos; i < n - 1; i++)
                arr[i] = arr[i + 1];
            n--;
            if (n > 0) {
                Checkout *temp = (Checkout *)realloc(arr, n * sizeof(Checkout));
                if (temp != NULL)
                    arr = temp;
            }
            printf("Book returned\n");
        }
        else if (choice == 3) {
            Date today;
            int found = 0;
            printf("Today's date (day month year): ");
            scanf("%d %d %d", &today.day, &today.month, &today.year);
            if (!validDate(today)) {
                printf("Invalid date\n");
                continue;
            }
            printf("\n%-25s %-10s %-12s %-10s %-10s\n", "Title", "Member", "Due Date", "Days Late", "Fine");
            for (i = 0; i < n; i++) {
                if (dateCompare(today, arr[i].dueDate) > 0) {
                    Date d = arr[i].dueDate;
                    int late = 0;
                    while (dateCompare(d, today) < 0) {
                        d.day++;
                        if (d.day > daysInMonth(d.month, d.year)) {
                            d.day = 1;
                            d.month++;
                            if (d.month > 12) {
                                d.month = 1;
                                d.year++;
                            }
                        }
                        late++;
                    }
                    printf("%-25s %-10s %02d/%02d/%-6d %-10d Rs. %d\n", arr[i].bookTitle, arr[i].memberID,
                           arr[i].dueDate.day, arr[i].dueDate.month, arr[i].dueDate.year, late, late * 20);
                    found = 1;
                }
            }
            if (!found)
                printf("No overdue books\n");
        }
        else if (choice == 4) {
            int j;
            if (n == 0)
                printf("No books checked out\n");
            for (i = 0; i < n; i++) {
                int seen = 0;
                for (j = 0; j < i; j++) {
                    if (strcmp(arr[i].memberID, arr[j].memberID) == 0)
                        seen = 1;
                }
                if (!seen)
                    printf("Member %s: %d book(s)\n", arr[i].memberID, countBooks(arr, n, arr[i].memberID));
            }
        }
        else if (choice == 5) {
            if (n == 0) {
                printf("No checkout records\n");
                continue;
            }
            printf("\n%-25s %-10s %-12s %-5s %-12s\n", "Title", "Member", "Checkout", "Days", "Due Date");
            for (i = 0; i < n; i++) {
                printf("%-25s %-10s %02d/%02d/%-6d %-5d %02d/%02d/%d\n", arr[i].bookTitle, arr[i].memberID,
                       arr[i].checkoutTime.day, arr[i].checkoutTime.month, arr[i].checkoutTime.year,
                       arr[i].returnDueDays, arr[i].dueDate.day, arr[i].dueDate.month, arr[i].dueDate.year);
            }
        }
    } while (choice != 0);

    free(arr);
    return 0;
}
