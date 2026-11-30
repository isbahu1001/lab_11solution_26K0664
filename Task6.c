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

/* Task 6: Temperature Monitoring and Alert System (Dynamic Memory) */
typedef struct {
    int   hour;
    int   minute;
    float temperature;
} Reading;

int toMinutes(const Reading *r) { return r->hour * 60 + r->minute; }

/* Reads one reading; time must be valid and not earlier than 'prev' (NULL = none). */
Reading readReading(const Reading *prev)
{
    Reading r;
    for (;;) {
        r.hour   = readInt("  Hour (0-23)  : ");
        r.minute = readInt("  Minute (0-59): ");
        if (r.hour < 0 || r.hour > 23 || r.minute < 0 || r.minute > 59) {
            printf("  Invalid time, try again.\n");
        } else if (prev && toMinutes(&r) < toMinutes(prev)) {
            printf("  Time is earlier than the previous reading (%02d:%02d), try again.\n", prev->hour, prev->minute);
        } else break;
    }
    r.temperature = readFloat("  Temperature (C): ");
    return r;
}

void report(Reading *arr, int n, float hi, float lo)
{
    int i, maxI = 0, minI = 0, hiCnt = 0, loCnt = 0, changes = 0;
    int run = 0, runStart = 0, bestRun = 0, bestStart = 0;
    float sum = 0;

    if (n == 0) { printf("\nNo readings.\n"); return; }

    printf("\n========== SUMMARY REPORT ==========\n");
    printf("%-4s %-7s %s\n", "#", "Time", "Temp (C)");
    for (i = 0; i < n; i++)
        printf("%-4d %02d:%02d   %.1f\n", i + 1, arr[i].hour, arr[i].minute, arr[i].temperature);

    for (i = 0; i < n; i++) {
        sum += arr[i].temperature;
        if (arr[i].temperature > arr[maxI].temperature) maxI = i;
        if (arr[i].temperature < arr[minI].temperature) minI = i;
        if (arr[i].temperature > hi) {
            hiCnt++;
            if (run == 0) runStart = i;
            run++;
            if (run > bestRun) { bestRun = run; bestStart = runStart; }
        } else run = 0;
        if (arr[i].temperature < lo) loCnt++;
    }

    printf("\nHighest : %.1f C at %02d:%02d\n", arr[maxI].temperature, arr[maxI].hour, arr[maxI].minute);
    printf("Lowest  : %.1f C at %02d:%02d\n", arr[minI].temperature, arr[minI].hour, arr[minI].minute);
    printf("Average : %.2f C\n", sum / n);
    printf("Range   : %.1f C\n", arr[maxI].temperature - arr[minI].temperature);
    printf("Readings above high threshold (%.1f): %d\n", hi, hiCnt);
    printf("Readings below low threshold  (%.1f): %d\n", lo, loCnt);

    printf("\nSudden changes (> 5 C between consecutive readings):\n");
    for (i = 1; i < n; i++) {
        float d = arr[i].temperature - arr[i - 1].temperature;
        if (d > 5.0f || d < -5.0f) {
            printf("  %02d:%02d -> %02d:%02d : %.1f C -> %.1f C (change %+.1f)\n",
                   arr[i - 1].hour, arr[i - 1].minute, arr[i].hour, arr[i].minute,
                   arr[i - 1].temperature, arr[i].temperature, d);
            changes++;
        }
    }
    if (!changes) printf("  None.\n");

    if (bestRun > 0)
        printf("\nLongest continuous high-alert period: %d reading(s), from %02d:%02d to %02d:%02d\n",
               bestRun, arr[bestStart].hour, arr[bestStart].minute,
               arr[bestStart + bestRun - 1].hour, arr[bestStart + bestRun - 1].minute);
    else
        printf("\nNo high-alert period.\n");
    printf("====================================\n");
}

int main(void)
{
    Reading *arr;
    int n, i, choice;
    float hi, lo;

    hi = readFloat("High alert threshold (C): ");
    do { lo = readFloat("Low alert threshold (C) : "); if (lo >= hi) printf("Low must be below high.\n"); } while (lo >= hi);
    do { n = readInt("How many readings to enter now? "); } while (n < 1);

    arr = malloc(n * sizeof(Reading));
    if (!arr) return 1;
    for (i = 0; i < n; i++) {
        printf("Reading %d:\n", i + 1);
        arr[i] = readReading(i ? &arr[i - 1] : NULL);
    }

    do {
        printf("\n===== MENU =====\n1. Append reading\n2. Delete reading\n3. Summary report\n0. Exit\n");
        choice = readInt("Choice: ");
        if (choice == 1) {
            Reading *tmp = realloc(arr, (n + 1) * sizeof(Reading));
            if (!tmp) { printf("Out of memory.\n"); continue; }
            arr = tmp;
            printf("New reading:\n");
            arr[n] = readReading(n > 0 ? &arr[n - 1] : NULL);
            n++;
        } else if (choice == 2) {
            int idx;
            if (n == 0) { printf("Nothing to delete.\n"); continue; }
            idx = readInt("Reading number to delete: ");
            if (idx < 1 || idx > n) { printf("Invalid number.\n"); continue; }
            for (i = idx - 1; i < n - 1; i++) arr[i] = arr[i + 1];
            n--;
            if (n > 0) { Reading *tmp = realloc(arr, n * sizeof(Reading)); if (tmp) arr = tmp; }
            printf("Deleted.\n");
        } else if (choice == 3) {
            report(arr, n, hi, lo);
        } else if (choice != 0) printf("Invalid choice.\n");
    } while (choice != 0);

    free(arr);
    return 0;
}
