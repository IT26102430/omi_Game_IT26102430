#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "omi.h"

void showRules(void)
{
    printf("\nOMI RULES\n");
    printf("You (Player 1) and Player 3 are Team 1. Players 2 and 4 are Team 2.\n");
    printf("Each player gets 8 cards. Trump is selected after the first 4 cards.\n");
    printf("Follow the suit led when possible. Highest card or highest trump wins.\n");
    printf("The trick winner leads next. A deal has 8 tricks.\n");
    printf("The trump team gets 1 point if it wins; the other team gets 2.\n");
    printf("After a draw, the next deal gives its winner 2 points.\n");
    printf("First team to %d points wins.\n", 10);
}

int main(void)
{
    struct Game game = {0};
    int choice;
    srand((unsigned int)time(NULL));

    printf("===== OMI CARD GAME =====\n");
    do {
        printf("\n1. Start new match\n2. Show rules\n3. Exit\nChoose: ");
        choice = readNumber(1, 3);
        if (choice == 1) playMatch(&game);
        else if (choice == 2) showRules();
        else printf("Goodbye!\n");
    } while (choice != 3);
    return 0;
}
