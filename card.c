#include <stdlib.h>
#include "omi.h"

void createDeck(struct Card deck[])
{
    char suits[] = {'C', 'D', 'H', 'S'};
    int k = 0;

    for (int s = 0; s < 4; s++)
        for (int r = 7; r <= 14; r++) {
            deck[k].suit = suits[s];
            deck[k].rank = r;
            k++;
        }
}

void shuffleDeck(struct Card deck[])
{
    for (int i = 32 - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        struct Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void dealCards(struct Game *g, struct Card deck[], int start, int amount)
{
    int k = start;
    for (int c = 0; c < amount; c++)
        for (int p = 0; p < 4; p++)
            g->hands[p][g->handCount[p]++] = deck[k++];
}

void writeCard(FILE *f, struct Card c)
{
    if (c.rank <= 10) fprintf(f, "%d", c.rank);
    else fprintf(f, "%c", "JQKA"[c.rank - 11]);
    fprintf(f, "%c", c.suit);
}

void writeSuitName(FILE *f, char suit)
{
    switch (suit) {
        case 'C': fprintf(f, "Clubs"); break;
        case 'D': fprintf(f, "Diamonds"); break;
        case 'H': fprintf(f, "Hearts"); break;
        case 'S': fprintf(f, "Spades"); break;
        default: fprintf(f, "Unknown");
    }
}

void writePlayer(FILE *f, int player)
{
    if (player == 0) fprintf(f, "Player 1 (You)");
    else if (player == 1) fprintf(f, "Player 2 (Opponent)");
    else if (player == 2) fprintf(f, "Player 3 (Partner)");
    else fprintf(f, "Player 4 (Opponent)");
}

void sortHand(struct Card hand[], int n)
{
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
            if (hand[j].suit > hand[j + 1].suit ||
               (hand[j].suit == hand[j + 1].suit && hand[j].rank < hand[j + 1].rank)) {
                struct Card temp = hand[j];
                hand[j] = hand[j + 1];
                hand[j + 1] = temp;
            }
}

void removeCard(struct Card hand[], int *n, int index)
{
    for (int i = index; i < *n - 1; i++) hand[i] = hand[i + 1];
    (*n)--;
}
