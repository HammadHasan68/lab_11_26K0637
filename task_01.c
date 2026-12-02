#include <stdio.h>

struct LoyaltyCard
{
    char customerName[30];
    int cardNumber;
    int cupsBought;
    float totalSpent;
};

void printCard(struct LoyaltyCard c)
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

void addCups(struct LoyaltyCard *c, int cups, float pricePerCup)
{
    c->cupsBought += cups;
    c->totalSpent += cups * pricePerCup;
}

int main(void)
{
    struct LoyaltyCard card1, card2;
    int c, i;
    int stamps, bonus1, bonus2;

    printf("Enter customer name for card 1: ");
    fgets(card1.customerName, sizeof(card1.customerName), stdin);
    for (i = 0; card1.customerName[i] != '\0'; i++)
        if (card1.customerName[i] == '\n')
            card1.customerName[i] = '\0';
    card1.cardNumber = 1001;
    printf("Enter number of cups bought for card 1: ");
    scanf("%d", &card1.cupsBought);
    printf("Enter total amount spent for card 1: ");
    scanf("%f", &card1.totalSpent);
    while ((c = getchar()) != '\n' && c != EOF)
        ;

    printf("Enter customer name for card 2: ");
    fgets(card2.customerName, sizeof(card2.customerName), stdin);
    for (i = 0; card2.customerName[i] != '\0'; i++)
        if (card2.customerName[i] == '\n')
            card2.customerName[i] = '\0';
    card2.cardNumber = 1002;
    printf("Enter number of cups bought for card 2: ");
    scanf("%d", &card2.cupsBought);
    printf("Enter total amount spent for card 2: ");
    scanf("%f", &card2.totalSpent);
    while ((c = getchar()) != '\n' && c != EOF)
        ;

    /* Compare cups */
    if (card1.cupsBought > card2.cupsBought)
        printf("%s has bought more cups.\n", card1.customerName);
    else if (card1.cupsBought < card2.cupsBought)
        printf("%s has bought more cups.\n", card2.customerName);
    else
        printf("Both customers have bought the same number of cups.\n");

    printCard(card1);
    printCard(card2);

    /* Average spent per cup (avoid divide by zero) */
    if (card1.cupsBought > 0)
        printf("Average spent per cup for %s: Rs. %.2f\n",
               card1.customerName, card1.totalSpent / card1.cupsBought);
    else
        printf("%s has no cups yet, so no average.\n", card1.customerName);

    if (card2.cupsBought > 0)
        printf("Average spent per cup for %s: Rs. %.2f\n",
               card2.customerName, card2.totalSpent / card2.cupsBought);
    else
        printf("%s has no cups yet, so no average.\n", card2.customerName);

    /* Tiers: switch cannot check ranges, so use if / else if */
    if (card1.cupsBought < 10)
        printf("%s tier: Bronze\n", card1.customerName);
    else if (card1.cupsBought <= 24)
        printf("%s tier: Silver\n", card1.customerName);
    else if (card1.cupsBought <= 49)
        printf("%s tier: Gold\n", card1.customerName);
    else
        printf("%s tier: Platinum\n", card1.customerName);

    if (card2.cupsBought < 10)
        printf("%s tier: Bronze\n", card2.customerName);
    else if (card2.cupsBought <= 24)
        printf("%s tier: Silver\n", card2.customerName);
    else if (card2.cupsBought <= 49)
        printf("%s tier: Gold\n", card2.customerName);
    else
        printf("%s tier: Platinum\n", card2.customerName);

    /* Add the new purchases */
    addCups(&card1, 2, 3.50f);
    addCups(&card2, 3, 4.00f);

    /* Bonus for card 1: 1 free cup per 10 cups, repeat until no more */
    stamps = card1.cupsBought;
    bonus1 = 0;
    while (stamps >= 10)
    {
        stamps -= 10; /* use 10 cups            */
        stamps += 1;  /* earn 1 free cup        */
        bonus1++;
    }
    card1.cupsBought += bonus1;

    /* Bonus for card 2 */
    stamps = card2.cupsBought;
    bonus2 = 0;
    while (stamps >= 10)
    {
        stamps -= 10;
        stamps += 1;
        bonus2++;
    }
    card2.cupsBought += bonus2;

    printf("\nBonus cups: %s got %d, %s got %d\n",
        card1.customerName, bonus1, card2.customerName, bonus2);

    printCard(card1);
    printCard(card2);

    return 0;
}