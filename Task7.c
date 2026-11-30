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

/* Task 7: Digital Library Checkout Logger (Dynamic Memory + Dates) */
#define MAX_BOOKS 3
#define FINE_PER_DAY 20

typedef struct { int day, month, year; } Date;

typedef struct {
    char bookTitle[60];
    char memberID[10];
    Date checkoutTime;
    int  returnDueDays;
    Date dueDate;
} Checkout;

int isLeap(int y) { return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0); }

int daysInMonth(int m, int y)
{
    static const int d[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    if (m == 2 && isLeap(y)) return 29;
    return d[m - 1];
}

int validDate(Date d)
{
    return d.year >= 1 && d.month >= 1 && d.month <= 12 && d.day >= 1 && d.day <= daysInMonth(d.month, d.year);
}

Date readDate(const char *label)
{
    Date d;
    printf("%s\n", label);
    for (;;) {
        d.day   = readInt("  Day  : ");
        d.month = readInt("  Month: ");
        d.year  = readInt("  Year : ");
        if (validDate(d)) return d;
        printf("  Invalid date, try again.\n");
    }
}

/* number of days since a fixed origin, so dates can be subtracted */
long toDays(Date d)
{
    long t = 0;
    int y, m;
    for (y = 1; y < d.year; y++) t += isLeap(y) ? 366 : 365;
    for (m = 1; m < d.month; m++) t += daysInMonth(m, d.year);
    return t + d.day;
}

void calculateDueDate(Checkout *c)
{
    int i;
    c->dueDate = c->checkoutTime;
    for (i = 0; i < c->returnDueDays; i++) {
        c->dueDate.day++;
        if (c->dueDate.day > daysInMonth(c->dueDate.month, c->dueDate.year)) {
            c->dueDate.day = 1;
            c->dueDate.month++;
            if (c->dueDate.month > 12) { c->dueDate.month = 1; c->dueDate.year++; }
        }
    }
}

int countMember(Checkout *a, int n, const char *id)
{
    int i, c = 0;
    for (i = 0; i < n; i++) if (ciCmp(a[i].memberID, id) == 0) c++;
    return c;
}

void printTable(Checkout *a, int n)
{
    int i;
    if (n == 0) { printf("\nNo checkouts recorded.\n"); return; }
    printf("\n%-4s %-28s %-10s %-12s %-5s %-12s\n", "#", "Book", "Member", "Checkout", "Days", "Due date");
    printf("-----------------------------------------------------------------------------\n");
    for (i = 0; i < n; i++)
        printf("%-4d %-28s %-10s %02d/%02d/%04d   %-5d %02d/%02d/%04d\n", i + 1, a[i].bookTitle, a[i].memberID,
               a[i].checkoutTime.day, a[i].checkoutTime.month, a[i].checkoutTime.year, a[i].returnDueDays,
               a[i].dueDate.day, a[i].dueDate.month, a[i].dueDate.year);
}

int main(void)
{
    Checkout *rec = malloc(sizeof(Checkout));   /* room for the first record */
    int n = 0, choice, i;
    if (!rec) return 1;

    do {
        printf("\n===== LIBRARY MENU =====\n1. Check out a book\n2. Return a book\n3. Overdue books & fines\n"
               "4. Books per member\n5. Show all checkouts\n0. Exit\n");
        choice = readInt("Choice: ");

        if (choice == 1) {
            Checkout c;
            readStr("Book title : ", c.bookTitle, 60);
            readStr("Member ID  : ", c.memberID, 10);
            if (countMember(rec, n, c.memberID) >= MAX_BOOKS) {
                printf("ERROR: member %s already has %d books checked out.\n", c.memberID, MAX_BOOKS);
                continue;
            }
            c.checkoutTime = readDate("Checkout date:");
            do { c.returnDueDays = readInt("Return period (days): "); } while (c.returnDueDays < 1);
            calculateDueDate(&c);
            if (n > 0) {   /* grow only when the first slot is already used */
                Checkout *tmp = realloc(rec, (n + 1) * sizeof(Checkout));
                if (!tmp) { printf("Out of memory.\n"); continue; }
                rec = tmp;
            }
            rec[n++] = c;
            printf("Recorded. Due date: %02d/%02d/%04d\n", c.dueDate.day, c.dueDate.month, c.dueDate.year);
        } else if (choice == 2) {
            char title[60], id[10];
            int idx = -1;
            readStr("Book title : ", title, 60);
            readStr("Member ID  : ", id, 10);
            for (i = 0; i < n; i++)
                if (ciCmp(rec[i].bookTitle, title) == 0 && ciCmp(rec[i].memberID, id) == 0) { idx = i; break; }
            if (idx < 0) { printf("No such checkout found.\n"); continue; }
            for (i = idx; i < n - 1; i++) rec[i] = rec[i + 1];
            n--;
            if (n > 0) { Checkout *tmp = realloc(rec, n * sizeof(Checkout)); if (tmp) rec = tmp; }
            printf("Book returned and record removed.\n");
        } else if (choice == 3) {
            Date today = readDate("Today's date:");
            int found = 0;
            for (i = 0; i < n; i++) {
                long late = toDays(today) - toDays(rec[i].dueDate);
                if (late > 0) {
                    printf("OVERDUE: \"%s\" (member %s), due %02d/%02d/%04d, %ld day(s) late, fine Rs. %ld\n",
                           rec[i].bookTitle, rec[i].memberID, rec[i].dueDate.day, rec[i].dueDate.month,
                           rec[i].dueDate.year, late, late * FINE_PER_DAY);
                    found = 1;
                }
            }
            if (!found) printf("No overdue books.\n");
        } else if (choice == 4) {
            int j, seen;
            if (n == 0) printf("No checkouts recorded.\n");
            for (i = 0; i < n; i++) {
                seen = 0;
                for (j = 0; j < i; j++) if (ciCmp(rec[j].memberID, rec[i].memberID) == 0) seen = 1;
                if (!seen) printf("Member %-10s : %d book(s)\n", rec[i].memberID, countMember(rec, n, rec[i].memberID));
            }
        } else if (choice == 5) {
            printTable(rec, n);
        } else if (choice != 0) printf("Invalid choice.\n");
    } while (choice != 0);

    free(rec);
    return 0;
}
