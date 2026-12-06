#include <stdio.h>
#include <stdlib.h>
#include "omi.h"

int readNumber(int min, int max)
{
    int number, result, ch;
    while (1) {
        result = scanf("%d", &number);
        if (result == EOF) exit(0);
        if (result != 1) {
            while ((ch = getchar()) != '\n' && ch != EOF) { }
            printf("Please enter a number from %d to %d: ", min, max);
        } else if (number < min || number > max)
            printf("Please enter a number from %d to %d: ", min, max);
        else return number;
    }
}

void showHand(struct Card hand[], int n)
{
    printf("Your cards: ");
    for (int i = 0; i < n; i++) {
        printf("[%d] ", i + 1);
        writeCard(stdout, hand[i]);
        printf("  ");
    }
    printf("\n");
}

char chooseTrumpHuman(struct Game *g)
{
    showHand(g->hands[0], g->handCount[0]);
    printf("Choose trump: 1.Clubs  2.Diamonds  3.Hearts  4.Spades: ");
    switch (readNumber(1, 4)) {
        case 1: return 'C';
        case 2: return 'D';
        case 3: return 'H';
        default: return 'S';
    }
}

char chooseTrumpComputer(struct Game *g, int player)
{
    char suits[] = {'C', 'D', 'H', 'S'}, bestSuit = 'C';
    int best = -1;
    for (int s = 0; s < 4; s++) {
        int count = 0;
        for (int i = 0; i < g->handCount[player]; i++)
            if (g->hands[player][i].suit == suits[s]) count++;
        if (count > best) {
            best = count;
            bestSuit = suits[s];
        }
    }
    return bestSuit;
}

int getValidMoves(struct Card hand[], int n, char led, int valid[])
{
    int count = 0;
    for (int i = 0; i < n; i++)
        if (led == 0 || hand[i].suit == led) valid[count++] = i;
    if (count == 0)
        for (int i = 0; i < n; i++) valid[count++] = i;
    return count;
}

int humanMove(struct Game *g, char led)
{
    int valid[8], count = getValidMoves(g->hands[0], g->handCount[0], led, valid);
    int choice;
    while (1) {
        printf("Choose a card number: ");
        choice = readNumber(1, g->handCount[0]) - 1;
        for (int i = 0; i < count; i++) if (valid[i] == choice) return choice;
        printf("You must follow the suit led.\n");
    }
}

int beats(struct Game *g, struct Card a, struct Card b)
{
    if (a.suit == b.suit) return a.rank > b.rank;
    return a.suit == g->trump;
}

int trickWinner(struct Game *g, struct Card trick[], int count)
{
    int best = 0;
    for (int i = 1; i < count; i++)
        if (beats(g, trick[i], trick[best])) best = i;
    return best;
}

void updateScores(struct Game *g)
{
    int winner, points;
    int trumpTeam = g->trumpPlayer % 2;

    printf("\nTricks: Team 1 = %d, Team 2 = %d\n", g->tricksWon[0], g->tricksWon[1]);
    fprintf(g->logFile, "Deal %d tricks: Team 1 = %d, Team 2 = %d\n",
            g->dealNumber, g->tricksWon[0], g->tricksWon[1]);

    if (g->tricksWon[0] == g->tricksWon[1]) {
        g->specialDeal = 1;
        printf("Draw. The next deal is a special deal.\n");
        fprintf(g->logFile, "Draw. Next deal is special.\n");
        return;
    }
    winner = g->tricksWon[0] > g->tricksWon[1] ? 0 : 1;
    if (g->specialDeal) {
        points = 2;
        g->specialDeal = 0;
    } else points = winner == trumpTeam ? 1 : 2;

    g->score[winner] += points;
    printf("Team %d wins the deal and gets %d point(s).\n", winner + 1, points);
    printf("Score: Team 1 = %d | Team 2 = %d\n", g->score[0], g->score[1]);
    fprintf(g->logFile, "Team %d gets %d point(s). Score: %d - %d\n",
            winner + 1, points, g->score[0], g->score[1]);
}

int playTrick(struct Game *g, int leader, int trickNo)
{
    struct Card trick[4], played;
    int who[4], count = 0, player, index;
    char led = 0;

    printf("\n--- Trick %d | Trump: ", trickNo);
    writeSuitName(stdout, g->trump);
    printf(" ---\n");
    fprintf(g->logFile, "Trick %d, leader: ", trickNo);
    writePlayer(g->logFile, leader);
    fprintf(g->logFile, "\n");

    for (int i = 0; i < 4; i++) {
        player = (leader + i) % 4;
        if (player == 0) {
            showHand(g->hands[0], g->handCount[0]);
            if (led) {
                printf("Suit led: ");
                writeSuitName(stdout, led);
                printf("\n");
            }
            index = humanMove(g, led);
            played = g->hands[0][index];
            removeCard(g->hands[0], &g->handCount[0], index);
        } else if (player == 2) played = partnerMove(g, trick, who, count);
        else played = opponentMove(g, player, trick, who, count);

        trick[count] = played;
        who[count] = player;
        if (count == 0) led = played.suit;
        count++;

        writePlayer(stdout, player);
        printf(" plays ");
        writeCard(stdout, played);
        printf("\n");
        fprintf(g->logFile, "  ");
        writePlayer(g->logFile, player);
        fprintf(g->logFile, " played ");
        writeCard(g->logFile, played);
        fprintf(g->logFile, "\n");
    }

    player = who[trickWinner(g, trick, 4)];
    g->tricksWon[player % 2]++;
    printf("Player %d wins the trick.\n", player + 1);
    fprintf(g->logFile, "Trick winner: Player %d\n", player + 1);
    return player;
}

void playDeal(struct Game *g)
{
    struct Card deck[32];
    int leader;
    g->dealNumber++;
    g->tricksWon[0] = g->tricksWon[1] = 0;
    for (int p = 0; p < 4; p++) g->handCount[p] = 0;

    printf("\n========== DEAL %d ==========\n", g->dealNumber);
    if (g->specialDeal) printf("Special deal: winner gets 2 points.\n");
    fprintf(g->logFile, "\n--- Deal %d ---\n", g->dealNumber);

    createDeck(deck);
    shuffleDeck(deck);
    dealCards(g, deck, 0, 4);
    sortHand(g->hands[g->trumpPlayer], g->handCount[g->trumpPlayer]);
    g->trump = g->trumpPlayer == 0 ? chooseTrumpHuman(g) : chooseTrumpComputer(g, g->trumpPlayer);

    writePlayer(stdout, g->trumpPlayer);
    printf(" selects ");
    writeSuitName(stdout, g->trump);
    printf(" as trump.\n");
    writePlayer(g->logFile, g->trumpPlayer);
    fprintf(g->logFile, " selected trump: %c\n", g->trump);

    dealCards(g, deck, 16, 4);
    for (int p = 0; p < 4; p++) sortHand(g->hands[p], g->handCount[p]);
    if (!savePartnerCards(g)) {
        printf("Could not save partner cards.\n");
        exit(1);
    }
    g->handCount[2] = 0;

    leader = g->trumpPlayer;
    for (int t = 1; t <= 8; t++) leader = playTrick(g, leader, t);
    updateScores(g);
}

void playMatch(struct Game *g)
{
    g->score[0] = g->score[1] = 0;
    g->specialDeal = g->dealNumber = 0;
    g->trumpPlayer = 0;
    g->logFile = fopen("game_log.txt", "w");
    if (g->logFile == NULL) {
        printf("Could not create game_log.txt\n");
        return;
    }
    fprintf(g->logFile, "OMI GAME LOG\n");

    while (g->score[0] < 10 && g->score[1] < 10) {
        playDeal(g);
        g->trumpPlayer = (g->trumpPlayer + 1) % 4;
    }

    printf("\n========== MATCH OVER ==========\nTeam 1: %d | Team 2: %d\n", g->score[0], g->score[1]);

    printf("Team %d wins the match!\n", g->score[0] >= 10 ? 1 : 2);

    fprintf(g->logFile, "\nMATCH WINNER: Team %d (%d - %d)\n", g->score[0] >= 10 ? 1 : 2, g->score[0], g->score[1]);
    fclose(g->logFile);
    writeResult(g);
}
