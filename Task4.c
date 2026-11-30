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

/* Task 4: Smart Home Device Controller (Pointer to Structure) */
#define RATE_PER_KWH 15.0f

typedef struct {
    char  deviceName[30];
    char  deviceType;    /* 'L' Light, 'F' Fan, 'C' AC */
    float powerRating;   /* watts when ON */
    int   isOn;          /* 1 = ON, 0 = OFF */
    int   level;         /* 0-5 */
    float hoursUsed;
} Device;

const char *typeName(char t)
{
    return t == 'L' ? "Light" : t == 'F' ? "Fan" : "AC";
}

void toggleDevice(Device *d)
{
    if (d->isOn) { d->isOn = 0; d->level = 0; }
    else         { d->isOn = 1; d->level = 3; }
}

void setLevel(Device *d, int newLevel)
{
    if (newLevel < 0 || newLevel > 5) { printf("Rejected: level must be 0-5.\n"); return; }
    if (!d->isOn) { printf("Rejected: %s is OFF. Turn it ON first.\n", d->deviceName); return; }
    d->level = newLevel;
}

float calculatePowerUsage(Device *d, float hours)
{
    return d->isOn ? d->powerRating * hours * (d->level / 5.0f) : 0.0f;   /* watt-hours */
}

void updateHours(Device *d, float hours)
{
    if (d->isOn) d->hoursUsed += hours;
    else printf("Not updated: %s is OFF.\n", d->deviceName);
}

void printDeviceStatus(Device *d)
{
    printf("%s [%s] : %s (Level %d) : %.0fW : %.1f hrs\n", d->deviceName, typeName(d->deviceType),
           d->isOn ? "ON" : "OFF", d->level, d->powerRating, d->hoursUsed);
}

void masterOff(Device *devices, int n)
{
    Device *p;
    for (p = devices; p < devices + n; p++) { p->isOn = 0; p->level = 0; }
}

void analyse(Device *devices, int n)
{
    Device *ptr, *maxPower = devices, *maxHours = devices;
    int onCount = 0;
    float total = 0.0f, maxUsage = -1.0f;

    for (ptr = devices; ptr < devices + n; ptr++) {
        float usage = calculatePowerUsage(ptr, ptr->hoursUsed);   /* Wh */
        if (ptr->isOn) onCount++;
        total += usage;
        if (usage > maxUsage) { maxUsage = usage; maxPower = ptr; }
        if (ptr->hoursUsed > maxHours->hoursUsed) maxHours = ptr;
    }
    printf("\nDevices ON            : %d of %d\n", onCount, n);
    printf("Most power consumed   : %s (%.2f Wh)\n", maxPower->deviceName, maxUsage);
    printf("Total consumption     : %.2f Wh (%.3f kWh)\n", total, total / 1000.0f);
    printf("Highest hours used    : %s (%.1f hrs)\n", maxHours->deviceName, maxHours->hoursUsed);
    if (maxHours->hoursUsed > 8.0f)
        printf("WARNING: %s has been used for more than 8 hours!\n", maxHours->deviceName);
    printf("Total daily energy cost: Rs. %.2f (at Rs. %.0f per kWh)\n",
           total / 1000.0f * RATE_PER_KWH, RATE_PER_KWH);
}

int pickDevice(Device *devices, int n)
{
    int i, idx;
    for (i = 0; i < n; i++) printf("  %d) %s\n", i + 1, devices[i].deviceName);
    do { idx = readInt("Select device number: "); } while (idx < 1 || idx > n);
    return idx - 1;
}

int main(void)
{
    int n, i, choice;
    Device *devices;

    do { n = readInt("How many devices? "); } while (n < 1);
    devices = malloc(n * sizeof(Device));
    if (!devices) return 1;

    for (i = 0; i < n; i++) {
        Device *d = &devices[i];
        char t;
        printf("\n--- Device %d ---\n", i + 1);
        readStr("Name: ", d->deviceName, 30);
        do { t = (char)toupper((unsigned char)readChar("Type (L=Light, F=Fan, C=AC): ")); }
        while (t != 'L' && t != 'F' && t != 'C');
        d->deviceType = t;
        do { d->powerRating = readFloat("Power rating (W): "); } while (d->powerRating < 0);
        do { d->isOn = readInt("Is ON? (1=ON, 0=OFF): "); } while (d->isOn != 0 && d->isOn != 1);
        if (d->isOn) { do { d->level = readInt("Level (0-5): "); } while (d->level < 0 || d->level > 5); }
        else d->level = 0;
        do { d->hoursUsed = readFloat("Hours used today: "); } while (d->hoursUsed < 0);
    }

    do {
        printf("\n===== MENU =====\n1. Toggle device\n2. Set level\n3. Add hours used\n"
               "4. Show all device status\n5. Analysis report\n6. Master OFF\n0. Exit\n");
        choice = readInt("Choice: ");
        switch (choice) {
            case 1: toggleDevice(&devices[pickDevice(devices, n)]); break;
            case 2: { int k = pickDevice(devices, n);
                      setLevel(&devices[k], readInt("New level (0-5): ")); break; }
            case 3: { int k = pickDevice(devices, n);
                      updateHours(&devices[k], readFloat("Hours to add: ")); break; }
            case 4: { Device *p; for (p = devices; p < devices + n; p++) printDeviceStatus(p); break; }
            case 5: analyse(devices, n); break;
            case 6: masterOff(devices, n); printf("All devices turned OFF.\n"); break;
            case 0: break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 0);

    free(devices);
    return 0;
}
