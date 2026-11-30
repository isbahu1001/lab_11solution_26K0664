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

/* Task 1: Coffee Shop Loyalty Card (Structure) */
typedef struct {
    char  customerName[30];
    int   cardNumber;
    int   cupsBought;
    float totalSpent;
} LoyaltyCard;

void printCard(LoyaltyCard c)
{
    printf("============================\n");
    printf("   BREW HAVEN LOYALTY CARD\n");
    printf("============================\n");
    printf("Name   : %s\n", c.customerName);
    printf("Card # : %d\n", c.cardNumber);
    printf("Cups   : %d\n", c.cupsBought);
    printf("Spent  : Rs. %.2f\n", c.totalSpent);
    printf("============================\n");
}

void addCups(LoyaltyCard *c, int cups, float pricePerCup)
{
    c->cupsBought += cups;
    c->totalSpent += cups * pricePerCup;
}

int main(void)
{
    LoyaltyCard c1, c2;
    LoyaltyCard *cards[2] = { &c1, &c2 };
    int i;

    /* take details for both cards */
    for (i = 0; i < 2; i++) {
        printf("\n--- Card %d ---\n", i + 1);
        readStr("Customer name : ", cards[i]->customerName, 30);
        cards[i]->cardNumber = readInt("Card number   : ");
        do {
            cards[i]->cupsBought = readInt("Cups bought   : ");
        } while (cards[i]->cupsBought < 0);
        do {
            cards[i]->totalSpent = readFloat("Total spent Rs: ");
        } while (cards[i]->totalSpent < 0);
    }

    /* compare cups */
    printf("\n");
    if (c1.cupsBought > c2.cupsBought)
        printf("%s has bought more cups (%d vs %d).\n", c1.customerName, c1.cupsBought, c2.cupsBought);
    else if (c2.cupsBought > c1.cupsBought)
        printf("%s has bought more cups (%d vs %d).\n", c2.customerName, c2.cupsBought, c1.cupsBought);
    else
        printf("Both customers have bought the same number of cups (%d).\n", c1.cupsBought);

    printf("\n");
    printCard(c1);
    printf("\n");
    printCard(c2);

    /* average spent per cup */
    printf("\n");
    for (i = 0; i < 2; i++) {
        if (cards[i]->cupsBought > 0)
            printf("%s: average spent per cup = Rs. %.2f\n", cards[i]->customerName,
                   cards[i]->totalSpent / cards[i]->cupsBought);
        else
            printf("%s: no cups bought yet, average not available.\n", cards[i]->customerName);
    }

    /* tiers using switch */
    printf("\n");
    for (i = 0; i < 2; i++) {
        int cups = cards[i]->cupsBought;
        int band = (cups < 10) ? 0 : (cups < 25) ? 1 : (cups < 50) ? 2 : 3;
        const char *tier;
        switch (band) {
            case 0:  tier = "Bronze";   break;
            case 1:  tier = "Silver";   break;
            case 2:  tier = "Gold";     break;
            default: tier = "Platinum"; break;
        }
        printf("%s's tier: %s\n", cards[i]->customerName, tier);
    }

    /* addCups via pointer, once for each card */
    printf("\n--- Today's extra purchases ---\n");
    for (i = 0; i < 2; i++) {
        int extra; float price;
        printf("%s:\n", cards[i]->customerName);
        do { extra = readInt("  Extra cups bought : "); } while (extra < 0);
        do { price = readFloat("  Price per cup (Rs): "); } while (price < 0);
        addCups(cards[i], extra, price);
    }

    /* bonus cups: every 10 cups earns 1 free cup, repeat until none left */
    printf("\n--- Bonus cups ---\n");
    for (i = 0; i < 2; i++) {
        int pool = cards[i]->cupsBought;   /* cups that can still earn a bonus */
        int totalBonus = 0;
        while (pool >= 10) {
            int bonus = pool / 10;
            cards[i]->cupsBought += bonus;
            totalBonus += bonus;
            pool = pool % 10 + bonus;      /* leftovers + the new free cups */
        }
        printf("%s earned %d bonus cup(s).\n", cards[i]->customerName, totalBonus);
    }

    printf("\n--- Cards after bonus update ---\n");
    printCard(c1);
    printf("\n");
    printCard(c2);
    return 0;
}
