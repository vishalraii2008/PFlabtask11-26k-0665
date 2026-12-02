#include <stdio.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    char name[30];
    char classType;
    int health;
    int attack;
    int defense;
    int speed;
    float powerScore;
} Character;

void printRoster(Character *arr, int n) {
    int i;
    printf("\n%-20s %-8s %-6s %-6s %-6s %-6s %-10s\n", "Name", "Class", "HP", "ATK", "DEF", "SPD", "Power");
    printf("-----------------------------------------------------------------------\n");
    for (i = 0; i < n; i++) {
        char *cls;
        if (arr[i].classType == 'W')
            cls = "Warrior";
        else if (arr[i].classType == 'M')
            cls = "Mage";
        else
            cls = "Archer";
        printf("%-20s %-8s %-6d %-6d %-6d %-6d %-10.2f\n", arr[i].name, cls, arr[i].health,
               arr[i].attack, arr[i].defense, arr[i].speed, arr[i].powerScore);
    }
}

void printCharacterCard(Character *c) {
    char *cls;
    if (c->classType == 'W')
        cls = "Warrior";
    else if (c->classType == 'M')
        cls = "Mage";
    else
        cls = "Archer";
    printf("\n+--------------------------+\n");
    printf("| %-24s |\n", c->name);
    printf("| Class : %-16s |\n", cls);
    printf("+--------------------------+\n");
    printf("| HP    : %-16d |\n", c->health);
    printf("| ATK   : %-16d |\n", c->attack);
    printf("| DEF   : %-16d |\n", c->defense);
    printf("| SPD   : %-16d |\n", c->speed);
    printf("| POWER : %-16.2f |\n", c->powerScore);
    printf("+--------------------------+\n");
}

int main() {
    int n, i, j;
    printf("How many characters: ");
    scanf("%d", &n);
    Character chars[n];

    for (i = 0; i < n; i++) {
        int dup;
        printf("\nCharacter %d\n", i + 1);
        do {
            dup = 0;
            printf("Name: ");
            scanf(" %[^\n]", chars[i].name);
            for (j = 0; j < i; j++) {
                int k = 0;
                int same = 1;
                while (chars[i].name[k] != '\0' || chars[j].name[k] != '\0') {
                    if (tolower(chars[i].name[k]) != tolower(chars[j].name[k])) {
                        same = 0;
                        break;
                    }
                    k++;
                }
                if (same) {
                    dup = 1;
                    printf("Name already exists, try again\n");
                    break;
                }
            }
        } while (dup);

        printf("Class (W/M/A): ");
        scanf(" %c", &chars[i].classType);
        chars[i].classType = toupper(chars[i].classType);
        printf("Health: ");
        scanf("%d", &chars[i].health);
        printf("Attack: ");
        scanf("%d", &chars[i].attack);
        printf("Defense: ");
        scanf("%d", &chars[i].defense);
        printf("Speed: ");
        scanf("%d", &chars[i].speed);
    }

    for (i = 0; i < n; i++) {
        while (chars[i].health < 100 || chars[i].health > 1000) {
            printf("%s - health must be 100-1000, enter again: ", chars[i].name);
            scanf("%d", &chars[i].health);
        }
        while (chars[i].attack < 10 || chars[i].attack > 100) {
            printf("%s - attack must be 10-100, enter again: ", chars[i].name);
            scanf("%d", &chars[i].attack);
        }
        while (chars[i].defense < 10 || chars[i].defense > 100) {
            printf("%s - defense must be 10-100, enter again: ", chars[i].name);
            scanf("%d", &chars[i].defense);
        }
        while (chars[i].speed < 10 || chars[i].speed > 100) {
            printf("%s - speed must be 10-100, enter again: ", chars[i].name);
            scanf("%d", &chars[i].speed);
        }
    }

    for (i = 0; i < n; i++) {
        chars[i].powerScore = (chars[i].health * 0.3) + (chars[i].attack * 0.3) +
                              (chars[i].defense * 0.2) + (chars[i].speed * 0.2);
    }

    int best = 0;
    i = 1;
    while (i < n) {
        if (chars[i].powerScore > chars[best].powerScore)
            best = i;
        i++;
    }
    printf("\nHighest power: %s with score %.2f\n", chars[best].name, chars[best].powerScore);

    int w = 0, m = 0, a = 0;
    for (i = 0; i < n; i++) {
        if (chars[i].classType == 'W')
            w++;
        else if (chars[i].classType == 'M')
            m++;
        else
            a++;
    }
    printf("Warriors: %d\nMages: %d\nArchers: %d\n", w, m, a);

    for (i = 0; i < n; i++) {
        if (chars[i].powerScore > 700 && chars[i].attack > 80)
            printf("Warning: %s is overpowered\n", chars[i].name);
    }

    printRoster(chars, n);
    printCharacterCard(&chars[best]);

    return 0;
}
