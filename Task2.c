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

/* Task 2: Pizza Delivery Order with Address & Timestamp (Nested Structure) */
struct Address {
    char street[40];
    char city[30];
    char postalCode[10];
};
struct TimeStamp {
    int hour, minute, second;
};
struct PizzaOrder {
    int orderID;
    char customerName[30];
    struct Address address;
    struct TimeStamp orderTime;
    struct TimeStamp deliveryTime;
    char pizzaSize;
    float price;
};

void swapOrders(struct PizzaOrder *a, struct PizzaOrder *b)
{
    struct PizzaOrder temp = *a;
    *a = *b;
    *b = temp;
}

void printComparison(struct PizzaOrder *a, struct PizzaOrder *b)
{
    printf("\n%-16s | %-20s | %-20s\n", "Field", "Order A", "Order B");
    printf("-----------------+----------------------+---------------------\n");
    printf("%-16s | %-20d | %-20d\n", "Order ID", a->orderID, b->orderID);
    printf("%-16s | %-20s | %-20s\n", "Customer", a->customerName, b->customerName);
    printf("%-16s | %-20s | %-20s\n", "Street", a->address.street, b->address.street);
    printf("%-16s | %-20s | %-20s\n", "City", a->address.city, b->address.city);
    printf("%-16s | %-20s | %-20s\n", "Postal code", a->address.postalCode, b->address.postalCode);
    printf("%-16s | %02d:%02d:%02d             | %02d:%02d:%02d\n", "Order time",
           a->orderTime.hour, a->orderTime.minute, a->orderTime.second,
           b->orderTime.hour, b->orderTime.minute, b->orderTime.second);
    printf("%-16s | %02d:%02d:%02d             | %02d:%02d:%02d\n", "Delivery time",
           a->deliveryTime.hour, a->deliveryTime.minute, a->deliveryTime.second,
           b->deliveryTime.hour, b->deliveryTime.minute, b->deliveryTime.second);
    printf("%-16s | %-20c | %-20c\n", "Pizza size", a->pizzaSize, b->pizzaSize);
    printf("%-16s | %-20.2f | %-20.2f\n", "Price (Rs)", a->price, b->price);
}

int readRange(const char *p, int lo, int hi)
{
    int v;
    do {
        v = readInt(p);
        if (v < lo || v > hi) printf("Enter a value between %d and %d.\n", lo, hi);
    } while (v < lo || v > hi);
    return v;
}

int main(void)
{
    struct PizzaOrder o[2];
    int i, k;

    for (i = 0; i < 2; i++) {
        char sz;
        printf("\n--- Order %d ---\n", i + 1);
        o[i].orderID = readInt("Order ID      : ");
        readStr("Customer name : ", o[i].customerName, 30);
        readStr("Street        : ", o[i].address.street, 40);
        readStr("City          : ", o[i].address.city, 30);
        readStr("Postal code   : ", o[i].address.postalCode, 10);
        o[i].orderTime.hour   = readRange("Order hour (0-23)  : ", 0, 23);
        o[i].orderTime.minute = readRange("Order minute (0-59): ", 0, 59);
        o[i].orderTime.second = readRange("Order second (0-59): ", 0, 59);
        do {
            sz = (char)toupper((unsigned char)readChar("Pizza size (S/M/L): "));
        } while (sz != 'S' && sz != 'M' && sz != 'L');
        o[i].pizzaSize = sz;
        do { o[i].price = readFloat("Price (Rs): "); } while (o[i].price < 0);
        o[i].deliveryTime = o[i].orderTime;
    }

    /* 1. compare the two city names letter by letter */
    {
        const char *c1 = o[0].address.city, *c2 = o[1].address.city;
        int result = 0;
        for (i = 0; c1[i] != '\0' || c2[i] != '\0'; i++) {
            int x = tolower((unsigned char)c1[i]);
            int y = tolower((unsigned char)c2[i]);
            if (x != y) { result = (x < y) ? -1 : 1; break; }
        }
        printf("\n");
        if (result < 0)      printf("City \"%s\" comes first alphabetically.\n", c1);
        else if (result > 0) printf("City \"%s\" comes first alphabetically.\n", c2);
        else                 printf("Both orders are in the same city (\"%s\").\n", c1);
    }

    /* 2. postal code check using while, then earlier order using if-else */
    for (k = 0; k < 2; k++) {
        int idx = 0, bad = 0;
        while (o[k].address.postalCode[idx] != '\0') {
            if (!isdigit((unsigned char)o[k].address.postalCode[idx])) bad = 1;
            idx++;
        }
        if (bad) printf("Order %d postal code: Invalid\n", o[k].orderID);
        else     printf("Order %d postal code: valid\n", o[k].orderID);
    }
    {
        int s0 = o[0].orderTime.hour * 3600 + o[0].orderTime.minute * 60 + o[0].orderTime.second;
        int s1 = o[1].orderTime.hour * 3600 + o[1].orderTime.minute * 60 + o[1].orderTime.second;
        if (s0 < s1)      printf("Order %d was placed earlier.\n", o[0].orderID);
        else if (s1 < s0) printf("Order %d was placed earlier.\n", o[1].orderID);
        else              printf("Both orders were placed at the same time.\n");
    }

    /* 3. swap */
    printf("\nNames before swap: %s | %s\n", o[0].customerName, o[1].customerName);
    swapOrders(&o[0], &o[1]);
    printf("Names after swap : %s | %s\n", o[0].customerName, o[1].customerName);

    /* 4. add minutes -> deliveryTime */
    {
        int mins;
        do {
            mins = readInt("\nMinutes to add for delivery (1-120): ");
            if (mins < 1 || mins > 120) printf("Must be between 1 and 120.\n");
        } while (mins < 1 || mins > 120);

        for (i = 0; i < 2; i++) {
            o[i].deliveryTime = o[i].orderTime;
            o[i].deliveryTime.minute += mins;
            while (o[i].deliveryTime.minute >= 60) {
                o[i].deliveryTime.minute -= 60;
                o[i].deliveryTime.hour += 1;
                if (o[i].deliveryTime.hour == 24) {
                    o[i].deliveryTime.hour = 0;
                    printf("Order %d: Next day delivery\n", o[i].orderID);
                }
            }
        }
    }

    /* 5. side-by-side table, then highest price */
    printComparison(&o[0], &o[1]);
    {
        int best = 0;
        for (i = 1; i < 2; i++)
            if (o[i].price > o[best].price) best = i;
        printf("\n");
        if (o[0].price == o[1].price)
            printf("Both orders have the same price.\n");
        else
            printf("Order %d has the higher price; difference = Rs. %.2f\n",
                   o[best].orderID, o[best].price - o[1 - best].price);
    }
    return 0;
}
