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

/* Task 9: Real-Time Event Attendance Counter (Dynamic Memory) */
typedef struct {
    int gateID;
    int entries;
    int exits;
    int isOpen;
} Gate;

int totalEntries(Gate *g, int n) { int i, s = 0; for (i = 0; i < n; i++) s += g[i].entries; return s; }
int totalExits(Gate *g, int n)   { int i, s = 0; for (i = 0; i < n; i++) s += g[i].exits;   return s; }

int findGate(Gate *g, int n, int id)
{
    int i;
    for (i = 0; i < n; i++) if (g[i].gateID == id) return i;
    return -1;
}

void report(Gate *g, int n, int capacity)
{
    int i, total = totalEntries(g, n), inside = total - totalExits(g, n), best = 0;
    printf("\n========== ATTENDANCE REPORT ==========\n");
    printf("%-8s %-8s %-8s %-8s %-8s\n", "Gate", "Entries", "Exits", "Share %", "Status");
    for (i = 0; i < n; i++) {
        printf("%-8d %-8d %-8d %-8.1f %-8s\n", g[i].gateID, g[i].entries, g[i].exits,
               total ? 100.0f * g[i].entries / total : 0.0f, g[i].isOpen ? "Open" : "Closed");
        if (g[i].entries > g[best].entries) best = i;
    }
    printf("\nTotal attendees (entries) : %d\n", total);
    printf("People currently inside   : %d / %d\n", inside, capacity);
    if (n > 0) printf("Highest attendance        : Gate %d (%d entries)\n", g[best].gateID, g[best].entries);
    printf("=======================================\n");
}

void showSorted(Gate *g, int n)
{
    Gate *copy = malloc(n * sizeof(Gate));
    int i, j;
    if (!copy) return;
    memcpy(copy, g, n * sizeof(Gate));
    for (i = 0; i < n - 1; i++)
        for (j = 0; j < n - 1 - i; j++)
            if (copy[j].entries < copy[j + 1].entries) { Gate t = copy[j]; copy[j] = copy[j + 1]; copy[j + 1] = t; }
    printf("\nGates sorted by attendance (high to low):\n");
    for (i = 0; i < n; i++)
        printf("  Gate %d : %d entries%s\n", copy[i].gateID, copy[i].entries, copy[i].isOpen ? "" : " (closed)");
    free(copy);
}

int main(void)
{
    int capacity, n, i, choice, nextID;
    Gate *g;

    do { capacity = readInt("Maximum safe venue capacity: "); } while (capacity < 1);
    do { n = readInt("Number of initial gates: "); } while (n < 1);

    g = malloc(n * sizeof(Gate));
    if (!g) return 1;
    for (i = 0; i < n; i++) { g[i].gateID = i + 1; g[i].entries = 0; g[i].exits = 0; g[i].isOpen = 1; }
    nextID = n + 1;

    do {
        printf("\n===== GATE MENU =====\n1. Add gate\n2. Record entries\n3. Record exits\n"
               "4. Close gate\n5. Report\n6. Gates sorted by attendance\n0. Exit\n");
        choice = readInt("Choice: ");

        if (choice == 1) {
            Gate *tmp = realloc(g, (n + 1) * sizeof(Gate));
            if (!tmp) { printf("Out of memory.\n"); continue; }
            g = tmp;
            g[n].gateID = nextID++; g[n].entries = 0; g[n].exits = 0; g[n].isOpen = 1;
            printf("Gate %d added.\n", g[n].gateID);
            n++;
        } else if (choice == 2 || choice == 3) {
            int id = readInt("Gate ID: "), idx = findGate(g, n, id), q, inside;
            if (idx < 0) { printf("No such gate.\n"); continue; }
            q = readInt("Number of people: ");
            if (q < 1) { printf("Must be at least 1.\n"); continue; }
            inside = totalEntries(g, n) - totalExits(g, n);
            if (choice == 2) {
                if (!g[idx].isOpen) { printf("Rejected: gate %d is closed.\n", id); continue; }
                if (inside + q > capacity) {
                    printf("Rejected: only %d more people can safely enter.\n", capacity - inside);
                    continue;
                }
                g[idx].entries += q;
                inside += q;
                printf("Recorded %d entries. Inside now: %d/%d\n", q, inside, capacity);
                if (inside * 10 >= capacity * 9)
                    printf("WARNING: venue has reached %.0f%% of capacity!\n", 100.0f * inside / capacity);
            } else {
                if (q > inside) { printf("Rejected: only %d people are inside.\n", inside); continue; }
                g[idx].exits += q;
                printf("Recorded %d exits. Inside now: %d/%d\n", q, inside - q, capacity);
            }
        } else if (choice == 4) {
            int idx = findGate(g, n, readInt("Gate ID to close: "));
            if (idx < 0) printf("No such gate.\n");
            else { g[idx].isOpen = 0; printf("Gate %d closed.\n", g[idx].gateID); }
        } else if (choice == 5) {
            report(g, n, capacity);
        } else if (choice == 6) {
            showSorted(g, n);
        } else if (choice != 0) printf("Invalid choice.\n");
    } while (choice != 0);

    report(g, n, capacity);
    free(g);
    return 0;
}
