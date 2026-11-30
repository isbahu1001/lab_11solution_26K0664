#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/* ---------- small safe-input helpers (used by every task) ---------- */
void readStr(const char *prompt, char *dst, int size)
{
    for (;;) {
        printf("%s", prompt);
        if (!fgets(dst, size, stdin)) exit(0);
        dst[strcspn(dst, "\r\n")] = '\0';
        if (dst[0]) return;
        printf("Input cannot be empty.\n");
    }
}
int readInt(const char *prompt)
{
    char b[64]; int v;
    for (;;) {
        printf("%s", prompt);
        if (!fgets(b, sizeof b, stdin)) exit(0);
        if (sscanf(b, "%d", &v) == 1) return v;
        printf("Invalid number.\n");
    }
}
float readFloat(const char *prompt)
{
    char b[64]; float v;
    for (;;) {
        printf("%s", prompt);
        if (!fgets(b, sizeof b, stdin)) exit(0);
        if (sscanf(b, "%f", &v) == 1) return v;
        printf("Invalid number.\n");
    }
}
char readChar(const char *prompt)
{
    char b[64]; char c;
    for (;;) {
        printf("%s", prompt);
        if (!fgets(b, sizeof b, stdin)) exit(0);
        if (sscanf(b, " %c", &c) == 1) return c;
        printf("Invalid input.\n");
    }
}
/* case-insensitive string compare (0 = equal) */
int ciCmp(const char *a, const char *b)
{
    while (*a && *b) {
        int x = tolower((unsigned char)*a), y = tolower((unsigned char)*b);
        if (x != y) return x - y;
        a++; b++;
    }
    return tolower((unsigned char)*a) - tolower((unsigned char)*b);
}
/* --------------------------------------------------------------- */

/* Task 3: Video Game Character Roster (Array of Structures) */
#define N 5

typedef struct {
    char  name[30];
    char  classType;   /* 'W', 'M', 'A' */
    int   health, attack, defense, speed;
    float powerScore;
} Character;

const char *className(char c)
{
    return c == 'W' ? "Warrior" : c == 'M' ? "Mage" : "Archer";
}

void printRoster(Character *arr, int n)
{
    int i;
    printf("\n%-20s %-8s %5s %5s %5s %5s %12s\n", "Name", "Class", "HP", "ATK", "DEF", "SPD", "Power Score");
    printf("----------------------------------------------------------------------\n");
    for (i = 0; i < n; i++)
        printf("%-20s %-8s %5d %5d %5d %5d %12.2f\n", arr[i].name, className(arr[i].classType),
               arr[i].health, arr[i].attack, arr[i].defense, arr[i].speed, arr[i].powerScore);
}

void printCharacterCard(Character *c)
{
    printf("\n+------------------------------+\n");
    printf("| %-28s |\n", c->name);
    printf("| Class : %-20s |\n", className(c->classType));
    printf("+------------------------------+\n");
    printf("| HP    : %-20d |\n", c->health);
    printf("| ATK   : %-20d |\n", c->attack);
    printf("| DEF   : %-20d |\n", c->defense);
    printf("| SPD   : %-20d |\n", c->speed);
    printf("| POWER : %-20.2f |\n", c->powerScore);
    printf("+------------------------------+\n");
}

int main(void)
{
    Character roster[N];
    int i, j;

    /* read all details; names must be unique (case-insensitive) */
    for (i = 0; i < N; i++) {
        int dup;
        printf("\n--- Character %d of %d ---\n", i + 1, N);
        do {
            char tmp[30];
            dup = 0;
            readStr("Name: ", tmp, 30);
            for (j = 0; j < i; j++) {
                const char *a = tmp, *b = roster[j].name;
                int same = 1, k = 0;
                while (a[k] != '\0' || b[k] != '\0') {
                    if (tolower((unsigned char)a[k]) != tolower((unsigned char)b[k])) { same = 0; break; }
                    k++;
                }
                if (same) { dup = 1; break; }
            }
            if (dup) printf("Duplicate name! Try again.\n");
            else strcpy(roster[i].name, tmp);
        } while (dup);

        do {
            roster[i].classType = (char)toupper((unsigned char)readChar("Class (W=Warrior, M=Mage, A=Archer): "));
        } while (roster[i].classType != 'W' && roster[i].classType != 'M' && roster[i].classType != 'A');

        roster[i].health  = readInt("Health  : ");
        roster[i].attack  = readInt("Attack  : ");
        roster[i].defense = readInt("Defense : ");
        roster[i].speed   = readInt("Speed   : ");
    }

    /* validate every stat */
    for (i = 0; i < N; i++) {
        while (roster[i].health < 100 || roster[i].health > 1000) {
            printf("%s: health must be 100-1000.\n", roster[i].name);
            roster[i].health = readInt("  Health  : ");
        }
        while (roster[i].attack < 10 || roster[i].attack > 100) {
            printf("%s: attack must be 10-100.\n", roster[i].name);
            roster[i].attack = readInt("  Attack  : ");
        }
        while (roster[i].defense < 10 || roster[i].defense > 100) {
            printf("%s: defense must be 10-100.\n", roster[i].name);
            roster[i].defense = readInt("  Defense : ");
        }
        while (roster[i].speed < 10 || roster[i].speed > 100) {
            printf("%s: speed must be 10-100.\n", roster[i].name);
            roster[i].speed = readInt("  Speed   : ");
        }
    }

    /* power scores */
    for (i = 0; i < N; i++)
        roster[i].powerScore = roster[i].health * 0.3f + roster[i].attack * 0.3f
                             + roster[i].defense * 0.2f + roster[i].speed * 0.2f;

    /* highest power (while loop, tracking index) */
    int best = 0;
    i = 1;
    while (i < N) {
        if (roster[i].powerScore > roster[best].powerScore) best = i;
        i++;
    }
    printf("\nHighest power: %s with score %.2f\n", roster[best].name, roster[best].powerScore);

    /* class counts */
    {
        int w = 0, m = 0, a = 0;
        for (i = 0; i < N; i++) {
            if (roster[i].classType == 'W')      w++;
            else if (roster[i].classType == 'M') m++;
            else                                 a++;
        }
        printf("Warriors: %d | Mages: %d | Archers: %d\n", w, m, a);
    }

    /* overpowered warnings */
    for (i = 0; i < N; i++)
        if (roster[i].powerScore > 700 && roster[i].attack > 80)
            printf("WARNING: %s is overpowered!\n", roster[i].name);

    printRoster(roster, N);
    printCharacterCard(&roster[best]);
    return 0;
}
