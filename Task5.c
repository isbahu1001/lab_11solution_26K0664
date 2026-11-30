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

/* Task 5: Student Exam Seating System (Dynamic Memory) */
typedef struct {
    char *studentName;
    char  rollNumber[15];
    char  seatNumber[12];
    int   hallNumber;
} Seat;

int isValidRoll(const char *roll)
{
    int i, len = (int)strlen(roll);
    if (len < 6 || len > 12) return 0;
    for (i = 0; i < len; i++)
        if (!isalnum((unsigned char)roll[i])) return 0;
    return 1;
}

int findRoll(Seat *arr, int n, const char *roll)
{
    int i;
    for (i = 0; i < n; i++)
        if (ciCmp(arr[i].rollNumber, roll) == 0) return i;
    return -1;
}

void sortByRoll(Seat *arr, int n)
{
    int i, j;
    for (i = 0; i < n - 1; i++)
        for (j = 0; j < n - 1 - i; j++)
            if (ciCmp(arr[j].rollNumber, arr[j + 1].rollNumber) > 0) {
                Seat t = arr[j]; arr[j] = arr[j + 1]; arr[j + 1] = t;
            }
}

/* sort alphabetically by roll number, then assign H<hall>-S<seat> */
void assignSeats(Seat *arr, int n, int cap)
{
    int i;
    sortByRoll(arr, n);
    for (i = 0; i < n; i++) {
        arr[i].hallNumber = i / cap + 1;
        snprintf(arr[i].seatNumber, sizeof arr[i].seatNumber, "H%d-S%02d", arr[i].hallNumber, i % cap + 1);
    }
}

/* read one valid, unique student into *s (arr[0..n-1] are existing students) */
void readStudent(Seat *s, Seat *arr, int n)
{
    char name[100], roll[64];
    for (;;) {
        readStr("Roll number (6-12 letters/digits): ", roll, sizeof roll);
        if (!isValidRoll(roll))              printf("Invalid roll number.\n");
        else if (findRoll(arr, n, roll) >= 0) printf("Duplicate roll number (case ignored).\n");
        else break;
    }
    readStr("Student name: ", name, sizeof name);
    s->studentName = malloc(strlen(name) + 1);
    if (!s->studentName) { printf("Out of memory.\n"); exit(1); }
    strcpy(s->studentName, name);
    strcpy(s->rollNumber, roll);
    s->seatNumber[0] = '\0';
    s->hallNumber = 0;
}

void displayPlan(Seat *arr, int n, int cap)
{
    int h, i, halls = (n + cap - 1) / cap;
    for (h = 1; h <= halls; h++) {
        printf("\n=== HALL %d ===\n", h);
        printf("%-8s %-14s %s\n", "Seat", "Roll No", "Name");
        for (i = 0; i < n; i++)
            if (arr[i].hallNumber == h)
                printf("%-8s %-14s %s\n", arr[i].seatNumber, arr[i].rollNumber, arr[i].studentName);
    }
}

int main(void)
{
    int cap, n, i, choice;
    Seat *arr;

    do { cap = readInt("Hall capacity (seats per hall): "); } while (cap < 1);
    do { n = readInt("Number of students to register now: "); } while (n < 1);

    arr = malloc(n * sizeof(Seat));
    if (!arr) return 1;
    for (i = 0; i < n; i++) {
        printf("\n--- Student %d ---\n", i + 1);
        readStudent(&arr[i], arr, i);
    }
    assignSeats(arr, n, cap);

    do {
        printf("\n===== MENU =====\n1. Add late registration\n2. Remove student\n"
               "3. Search by roll number\n4. Display seating plan\n0. Exit\n");
        choice = readInt("Choice: ");
        if (choice == 1) {
            Seat *tmp = realloc(arr, (n + 1) * sizeof(Seat));
            if (!tmp) { printf("Out of memory.\n"); continue; }
            arr = tmp;
            readStudent(&arr[n], arr, n);
            n++;
            assignSeats(arr, n, cap);
            printf("Student added and seats regenerated.\n");
        } else if (choice == 2) {
            char roll[64];
            int idx;
            readStr("Roll number to remove: ", roll, sizeof roll);
            idx = findRoll(arr, n, roll);
            if (idx < 0) { printf("Not found.\n"); continue; }
            free(arr[idx].studentName);
            for (i = idx; i < n - 1; i++) arr[i] = arr[i + 1];
            n--;
            if (n > 0) {
                Seat *tmp = realloc(arr, n * sizeof(Seat));
                if (tmp) arr = tmp;
                assignSeats(arr, n, cap);
            }
            printf("Student removed.\n");
            if (n == 0) { printf("No students left.\n"); break; }
        } else if (choice == 3) {
            char roll[64];
            int idx;
            readStr("Roll number to search: ", roll, sizeof roll);
            idx = findRoll(arr, n, roll);
            if (idx < 0) printf("Not found.\n");
            else printf("%s (%s) -> Seat %s, Hall %d\n", arr[idx].studentName, arr[idx].rollNumber,
                        arr[idx].seatNumber, arr[idx].hallNumber);
        } else if (choice == 4) {
            displayPlan(arr, n, cap);
        } else if (choice != 0) printf("Invalid choice.\n");
    } while (choice != 0);

    if (n > 0) displayPlan(arr, n, cap);

    for (i = 0; i < n; i++) free(arr[i].studentName);
    free(arr);
    return 0;
}
