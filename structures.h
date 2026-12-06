#include <stdio.h>

struct Card {
    char suit;
    int rank;
};

struct Game {
    struct Card hands[4][8];
    int handCount[4];
    char trump;
    int trumpPlayer;
    int score[2];
    int tricksWon[2];
    int specialDeal;
    int dealNumber;
    FILE *logFile;
};
