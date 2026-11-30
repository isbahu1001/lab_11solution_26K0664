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

/* Task 10: Medication Inventory Manager (Dynamic Memory) */
typedef struct { int month, year; } Date;   /* expiry month and year */

typedef struct {
    char  medicineName[40];
    int   quantityAvailable;
    float unitPrice;
    int   reorderLevel;
    Date  expiry;
} Medicine;

int findMedicine(Medicine *m, int n, const char *name)
{
    int i;
    for (i = 0; i < n; i++) if (ciCmp(m[i].medicineName, name) == 0) return i;
    return -1;
}

void printMedicine(const Medicine *m)
{
    printf("%-22s qty:%-5d price:Rs.%-8.2f reorder:%-4d expiry:%02d/%04d  value:Rs.%.2f\n",
           m->medicineName, m->quantityAvailable, m->unitPrice, m->reorderLevel,
           m->expiry.month, m->expiry.year, m->quantityAvailable * m->unitPrice);
}

void showAll(Medicine *m, int n)
{
    int i;
    if (n == 0) { printf("Inventory is empty.\n"); return; }
    for (i = 0; i < n; i++) printMedicine(&m[i]);
}

Medicine readMedicine(Medicine *inv, int n)
{
    Medicine m;
    for (;;) {
        readStr("Medicine name: ", m.medicineName, 40);
        if (findMedicine(inv, n, m.medicineName) >= 0) printf("Duplicate name (case ignored).\n");
        else break;
    }
    do { m.quantityAvailable = readInt("Quantity: "); } while (m.quantityAvailable < 0);
    do { m.unitPrice = readFloat("Unit price: "); } while (m.unitPrice < 0);
    do { m.reorderLevel = readInt("Reorder level: "); } while (m.reorderLevel < 0);
    do { m.expiry.month = readInt("Expiry month (1-12): "); } while (m.expiry.month < 1 || m.expiry.month > 12);
    do { m.expiry.year = readInt("Expiry year: "); } while (m.expiry.year < 1900);
    return m;
}

int main(void)
{
    Medicine *inv = malloc(sizeof(Medicine));   /* starts with room for one */
    int n = 0, choice, i;
    if (!inv) return 1;

    do {
        printf("\n===== PHARMACY MENU =====\n1. Add medicine\n2. Remove medicine\n3. Sell\n4. Restock\n"
               "5. Total inventory value\n6. Low-stock alerts\n7. Expiry check\n8. Highest stock value\n"
               "9. Search\n10. Show inventory\n0. Exit\n");
        choice = readInt("Choice: ");

        if (choice == 1) {
            Medicine m = readMedicine(inv, n);
            if (n > 0) {
                Medicine *tmp = realloc(inv, (n + 1) * sizeof(Medicine));
                if (!tmp) { printf("Out of memory.\n"); continue; }
                inv = tmp;
            }
            inv[n++] = m;
            printf("Added.\n");
        } else if (choice == 2) {
            char name[40];
            int idx;
            readStr("Medicine to remove: ", name, 40);
            idx = findMedicine(inv, n, name);
            if (idx < 0) { printf("Not found.\n"); continue; }
            for (i = idx; i < n - 1; i++) inv[i] = inv[i + 1];
            n--;
            if (n > 0) { Medicine *tmp = realloc(inv, n * sizeof(Medicine)); if (tmp) inv = tmp; }
            printf("Removed.\n");
        } else if (choice == 3) {
            char name[40];
            int idx, q;
            readStr("Medicine to sell: ", name, 40);
            idx = findMedicine(inv, n, name);
            if (idx < 0) { printf("Not found.\n"); continue; }
            q = readInt("Quantity to sell: ");
            if (q < 1) { printf("Invalid quantity.\n"); continue; }
            if (q > inv[idx].quantityAvailable) {
                printf("Rejected: only %d in stock.\n", inv[idx].quantityAvailable);
                continue;
            }
            inv[idx].quantityAvailable -= q;
            printf("Sold %d x %s. Bill amount: Rs. %.2f\n", q, inv[idx].medicineName, q * inv[idx].unitPrice);
        } else if (choice == 4) {
            char name[40];
            int idx, q;
            readStr("Medicine to restock: ", name, 40);
            idx = findMedicine(inv, n, name);
            if (idx < 0) { printf("Not found.\n"); continue; }
            q = readInt("Quantity to add: ");
            if (q < 1) { printf("Invalid quantity.\n"); continue; }
            inv[idx].quantityAvailable += q;
            printf("%s now has %d units.\n", inv[idx].medicineName, inv[idx].quantityAvailable);
        } else if (choice == 5) {
            float total = 0;
            for (i = 0; i < n; i++) total += inv[i].quantityAvailable * inv[i].unitPrice;
            printf("Total inventory value: Rs. %.2f\n", total);
        } else if (choice == 6) {
            int found = 0;
            for (i = 0; i < n; i++)
                if (inv[i].quantityAvailable < inv[i].reorderLevel) {
                    printf("LOW STOCK: %s (%d left, reorder level %d)\n", inv[i].medicineName,
                           inv[i].quantityAvailable, inv[i].reorderLevel);
                    found = 1;
                }
            if (!found) printf("No low-stock medicines.\n");
        } else if (choice == 7) {
            int cm, cy, now, exp1 = 0, exp2 = 0;
            do { cm = readInt("Current month (1-12): "); } while (cm < 1 || cm > 12);
            cy = readInt("Current year: ");
            now = cy * 12 + cm;
            /* a medicine is usable through the end of its expiry month */
            for (i = 0; i < n; i++) {
                int diff = inv[i].expiry.year * 12 + inv[i].expiry.month - now;
                if (diff < 0) { printf("EXPIRED : %s (%02d/%04d)\n", inv[i].medicineName, inv[i].expiry.month, inv[i].expiry.year); exp1 = 1; }
            }
            for (i = 0; i < n; i++) {
                int diff = inv[i].expiry.year * 12 + inv[i].expiry.month - now;
                if (diff >= 0 && diff <= 3) { printf("EXPIRING SOON: %s (%02d/%04d)\n", inv[i].medicineName, inv[i].expiry.month, inv[i].expiry.year); exp2 = 1; }
            }
            if (!exp1) printf("No expired medicines.\n");
            if (!exp2) printf("None expiring within the next 3 months.\n");
        } else if (choice == 8) {
            int best = 0;
            if (n == 0) { printf("Inventory is empty.\n"); continue; }
            for (i = 1; i < n; i++)
                if (inv[i].quantityAvailable * inv[i].unitPrice > inv[best].quantityAvailable * inv[best].unitPrice) best = i;
            printf("Highest stock value: ");
            printMedicine(&inv[best]);
        } else if (choice == 9) {
            char name[40];
            int idx;
            readStr("Medicine to search: ", name, 40);
            idx = findMedicine(inv, n, name);
            if (idx < 0) printf("Not found.\n"); else printMedicine(&inv[idx]);
        } else if (choice == 10) {
            showAll(inv, n);
        } else if (choice != 0) printf("Invalid choice.\n");
    } while (choice != 0);

    printf("\n--- Final inventory ---\n");
    showAll(inv, n);
    free(inv);
    return 0;
}
