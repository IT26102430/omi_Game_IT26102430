#include <stdlib.h>
#include "omi.h"

int cardValue(struct Game *g, struct Card c)
{
    return c.rank + (c.suit == g->trump ? 100 : 0);
}

int lowestCard(struct Game *g, struct Card hand[], int valid[], int count)
{
    int best = valid[0];
    for (int i = 1; i < count; i++)
        if (cardValue(g, hand[valid[i]]) < cardValue(g, hand[best])) best = valid[i];
    return best;
}

int highestNonTrump(struct Game *g, struct Card hand[], int n)
{
    int best = -1;
    for (int i = 0; i < n; i++)
        if (hand[i].suit != g->trump && (best == -1 || hand[i].rank > hand[best].rank)) best = i;
    return best;
}

int chooseFollowCard(struct Game *g, struct Card hand[], int n, int player,
                     struct Card trick[], int who[], int count)
{
    int valid[8];
    int total = getValidMoves(hand, n, trick[0].suit, valid);
    int winner = trickWinner(g, trick, count), best = -1;

    if (who[winner] % 2 == player % 2) return lowestCard(g, hand, valid, total);

    for (int i = 0; i < total; i++) {
        int index = valid[i];
        if (beats(g, hand[index], trick[winner]) &&
            (best == -1 || cardValue(g, hand[index]) < cardValue(g, hand[best]))) best = index;
    }
    return best == -1 ? lowestCard(g, hand, valid, total) : best;
}

struct Card partnerMove(struct Game *g, struct Card trick[], int who[], int count)
{
    struct Card hand[8], chosen;
    int n = loadPartnerCards(hand), index;
    if (n == 0) {
        printf("Error: partner card file is empty or missing.\n");
        exit(1);
    }

    if (count == 0) {
        index = highestNonTrump(g, hand, n);
        if (index == -1) index = 0;
    } else index = chooseFollowCard(g, hand, n, 2, trick, who, count);

    chosen = hand[index];
    if (!removeFromPartnerFile(chosen)) {
        printf("Error: could not update partner_cards.txt\n");
        exit(1);
    }
    return chosen;
}

struct Card opponentMove(struct Game *g, int player, struct Card trick[], int who[], int count)
{
    int n = g->handCount[player], index;
    struct Card chosen;

    if (count > 0) index = chooseFollowCard(g, g->hands[player], n, player, trick, who, count);
    else {
        int trumpCount = 0;
        for (int i = 0; i < n; i++) if (g->hands[player][i].suit == g->trump) trumpCount++;
        index = highestNonTrump(g, g->hands[player], n);
        if (trumpCount >= 3) {
            index = -1;
            for (int i = 0; i < n; i++)
                if (g->hands[player][i].suit == g->trump &&
                    (index == -1 || g->hands[player][i].rank > g->hands[player][index].rank)) index = i;
        }
        if (index == -1) index = 0;
    }
    chosen = g->hands[player][index];
    removeCard(g->hands[player], &g->handCount[player], index);
    return chosen;
}
