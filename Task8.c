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

/* Task 8: Car Rental Duration and Cost Calculator (Dynamic Memory + Pointers) */
#define TAX_RATE 0.16f

typedef struct {
    char  customerName[50];
    char  carType;      /* E, S, L */
    int   duration;
    char  unit;         /* H or D */
    float totalCost;
} Rental;

/* index 0 = Economy, 1 = Sedan, 2 = Luxury */
const char  *TYPE_NAME[3]  = { "Economy", "Sedan", "Luxury" };
const float  HOURLY[3]     = { 500.0f, 700.0f, 1200.0f };
const float  DAILY[3]      = { 8000.0f, 11000.0f, 18000.0f };
const int    FLEET[3]      = { 3, 2, 1 };

int typeIndex(char t) { return t == 'E' ? 0 : t == 'S' ? 1 : 2; }

float toHours(const Rental *r) { return r->unit == 'D' ? r->duration * 24.0f : (float)r->duration; }

/* fills base, discount%, discount amount, tax and returns final total */
float computeCost(const Rental *r, float *base, float *discPct, float *discAmt, float *tax)
{
    int t = typeIndex(r->carType);
    float days = toHours(r) / 24.0f;
    *base = (r->unit == 'D') ? r->duration * DAILY[t] : r->duration * HOURLY[t];
    *discPct = days > 7 ? 10.0f : days > 3 ? 5.0f : 0.0f;
    *discAmt = *base * (*discPct / 100.0f);
    *tax = (*base - *discAmt) * TAX_RATE;
    return *base - *discAmt + *tax;
}

void printInvoice(const Rental *r)
{
    float base, dp, da, tax, total;
    int t = typeIndex(r->carType);
    total = computeCost(r, &base, &dp, &da, &tax);
    printf("\n---------- INVOICE ----------\n");
    printf("Customer : %s\n", r->customerName);
    printf("Car type : %s\n", TYPE_NAME[t]);
    printf("Duration : %d %s (%.0f hours)\n", r->duration, r->unit == 'D' ? "day(s)" : "hour(s)", toHours(r));
    printf("Rate     : Rs. %.0f per %s\n", r->unit == 'D' ? DAILY[t] : HOURLY[t], r->unit == 'D' ? "day" : "hour");
    printf("Subtotal : Rs. %.2f\n", base);
    printf("Discount : %.0f%% (- Rs. %.2f)\n", dp, da);
    printf("Tax 16%%  : Rs. %.2f\n", tax);
    printf("TOTAL    : Rs. %.2f\n", total);
    printf("-----------------------------\n");
}

void summary(Rental *arr, int n)
{
    Rental *p, *longest;
    float totalHours = 0, revenue = 0, byType[3] = { 0, 0, 0 };
    int t;
    if (n == 0) { printf("\nNo rentals today.\n"); return; }
    longest = arr;
    for (p = arr; p < arr + n; p++) {
        totalHours += toHours(p);
        revenue += p->totalCost;
        byType[typeIndex(p->carType)] += p->totalCost;
        if (toHours(p) > toHours(longest)) longest = p;
    }
    printf("\n========== DAILY SUMMARY ==========\n");
    printf("Rentals today          : %d\n", n);
    printf("Total rental time      : %.1f hours\n", totalHours);
    printf("Longest rental         : %.1f hours by %s\n", toHours(longest), longest->customerName);
    printf("Average duration       : %.2f hours\n", totalHours / n);
    printf("Total revenue          : Rs. %.2f\n", revenue);
    for (t = 0; t < 3; t++) printf("  %-8s revenue     : Rs. %.2f\n", TYPE_NAME[t], byType[t]);
    printf("\nCost per customer:\n");
    for (p = arr; p < arr + n; p++) printf("  %-20s Rs. %.2f\n", p->customerName, p->totalCost);
    printf("===================================\n");
}

int main(void)
{
    Rental *arr = NULL;
    int n = 0, used[3] = { 0, 0, 0 }, choice;
    Rental *p;

    do {
        printf("\n===== CAR RENTAL MENU =====\n1. New rental\n2. Invoices\n3. Daily summary\n0. Exit\n");
        choice = readInt("Choice: ");
        if (choice == 1) {
            Rental r;
            char c, u;
            int t;
            readStr("Customer name: ", r.customerName, 50);
            do { c = (char)toupper((unsigned char)readChar("Car type (E=Economy, S=Sedan, L=Luxury): ")); }
            while (c != 'E' && c != 'S' && c != 'L');
            t = typeIndex(c);
            if (used[t] >= FLEET[t]) {
                printf("Sorry, no %s car is available (fleet of %d is rented out).\n", TYPE_NAME[t], FLEET[t]);
                continue;
            }
            do { u = (char)toupper((unsigned char)readChar("Unit (H=hours, D=days): ")); } while (u != 'H' && u != 'D');
            do { r.duration = readInt("Duration: "); } while (r.duration < 1);
            r.carType = c;
            r.unit = u;
            {
                float b, dp, da, tx;
                r.totalCost = computeCost(&r, &b, &dp, &da, &tx);
            }
            {
                Rental *tmp = realloc(arr, (n + 1) * sizeof(Rental));
                if (!tmp) { printf("Out of memory.\n"); continue; }
                arr = tmp;
            }
            arr[n++] = r;
            used[t]++;
            printf("Rental recorded. Total payable: Rs. %.2f\n", r.totalCost);
        } else if (choice == 2) {
            if (n == 0) printf("No rentals yet.\n");
            for (p = arr; p < arr + n; p++) printInvoice(p);
        } else if (choice == 3) {
            summary(arr, n);
        } else if (choice != 0) printf("Invalid choice.\n");
    } while (choice != 0);

    free(arr);
    return 0;
}
