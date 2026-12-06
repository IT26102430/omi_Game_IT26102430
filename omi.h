#include "structures.h"

void
createDeck(struct Card deck[]);

void
shuffleDeck(struct Card deck[]);

void
dealCards(
    struct Game *g,
    struct Card deck[],
    int start,
    int amount
);

void
writeCard(FILE *f, struct Card c);

void
writeSuitName(FILE *f, char suit);

void
writePlayer(FILE *f, int player);

void
sortHand(struct Card hand[], int n);

void
removeCard(struct Card hand[], int *n, int index);



int
readNumber(int min, int max);

void
showHand(struct Card hand[], int n);

char
chooseTrumpHuman(struct Game *g);

char
chooseTrumpComputer(struct Game *g, int player);

int
getValidMoves(struct Card hand[], int n, char led, int valid[]);

int
humanMove(struct Game *g, char led);

int
beats(struct Game *g, struct Card a, struct Card b);

int
trickWinner(struct Game *g, struct Card trick[], int count);

void
updateScores(struct Game *g);

void
playMatch(struct Game *g);


struct Card
partnerMove(struct Game *g, struct Card trick[], int who[], int count);

struct Card
opponentMove(
    struct Game *g,
    int player,
    struct Card trick[],
    int who[],
    int count
);


int
savePartnerCards(struct Game *g);

int
loadPartnerCards(struct Card hand[]);

int
removeFromPartnerFile(struct Card card);

void
writeResult(struct Game *g);
