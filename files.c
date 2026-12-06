#include "omi.h"

int savePartnerCards(struct Game *g)
{
    FILE *fp = fopen("partner_cards.txt", "w");
    if (fp == NULL) return 0;
    for (int i = 0; i < g->handCount[2]; i++)
        fprintf(fp, "%d %c\n", g->hands[2][i].rank, g->hands[2][i].suit);
    fclose(fp);
    return 1;
}

int loadPartnerCards(struct Card hand[])
{
    FILE *fp = fopen("partner_cards.txt", "r");
    int n = 0, rank;
    char suit;
    if (fp == NULL) return 0;
    while (n < 8 && fscanf(fp, "%d %c", &rank, &suit) == 2) {
        hand[n].rank = rank;
        hand[n].suit = suit;
        n++;
    }
    fclose(fp);
    return n;
}

int removeFromPartnerFile(struct Card card)
{
    struct Card hand[8];
    int n = loadPartnerCards(hand), removed = 0;
    FILE *fp = fopen("partner_cards.txt", "w");
    if (fp == NULL) return 0;
    for (int i = 0; i < n; i++) {
        if (!removed && hand[i].rank == card.rank && hand[i].suit == card.suit)
            removed = 1;
        else fprintf(fp, "%d %c\n", hand[i].rank, hand[i].suit);
    }
    fclose(fp);
    return removed;
}

void writeResult(struct Game *g)
{
    FILE *fp = fopen("match_result.txt", "w");
    if (fp == NULL) {
        printf("Could not save match_result.txt\n");
        return;
    }
    fprintf(fp, "OMI MATCH RESULT\n Deals played: %d\n", g->dealNumber);
    fprintf(fp, "Team 1 score: %d\n Team 2 score: %d\n", g->score[0], g->score[1]);
    fprintf(fp, "Winner: Team %d\n", g->score[0] >= 10 ? 1 : 2);
    fclose(fp);
}
