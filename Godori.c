/************************************************************************************
 * File: Godori.c                                                                   *
 * Author: Heidi                                                                    *
 * Purpose: Simulates a 2-player game of Godori (Go-Stop) with an npc, Matgo rules  *
 ************************************************************************************/

#include <stdio.h>
#include <stdlib.h> //random numbers
#include <time.h>
#include <stdbool.h>

/* #define here */
#define MAX_CARDS 48
#define DEAL_TO_PLAYERS 10
#define DEAL_TO_FIELD 8
/* Types and Point Cards */
#define CRANE 0     //brights
#define CURTAIN 8
#define MOON 28
#define PHEONIX 40
#define RAIN_MAN 44

#define NIGHTINGALE 4   //birds
#define GEESE 29
#define CUCKOO 12

#define PINE_RED_RIBBON 1   //red poetry ribbons
#define PLUM_RED_RIBBON 5
#define CHERRY_RED_RIBBON 13
#define PEONY_BLUE_RIBBON 25    //blue poetry ribbons
#define CHRYSANTHEMUM_BLUE_RIBBON 33
#define MAPLE_BLUE_RIBBON 37
#define WISTERIA_PLAIN_RIBBON 17    //red plain ribbons
#define PAULOWNIA_PLAIN_RIBBON 21
#define CLOVER_PLAIN_RIBBON 29

#define PAULOWNIA_CHAFF 43  //double junk cards
#define WILLOW_CHAFF 47

/* ---------------external variables here:--------------------- */
/* Card/game information    */
char card_name[48][12] = {"Crane", "Red Poetry", "Chaff", "Chaff", 
    "Nightingale", "Red Poetry", "Chaff", "Chaff", 
    "Curtain", "Red Poetry", "Chaff", "Chaff", 
    "Cuckoo", "Red Plain", "Chaff", "Chaff", 
    "Bridge", "Red Plain", "Chaff", "Chaff", 
    "Butterfly", "Blue Poetry", "Chaff", "Chaff",
    "Boar", "Red Plain", "Chaff", "Chaff",
    "Moon", "Geese", "Chaff", "Chaff",
    "Sake Cup", "Blue Poetry", "Chaff", "Chaff",
    "Deer", "Blue Poetry", "Chaff", "Chaff",
    "Pheonix", "Chaff", "Chaff", "Red Chaff",
    "Rain Man", "Swallow", "Plain Red", "Lightning"};
char card_type[48] = {'b', 'r', 'j', 'j', 
                        'a', 'r', 'j', 'j', 
                        'b', 'r', 'j', 'j', 
                        'a', 'r', 'j', 'j', 
                        'a', 'r', 'j', 'j', 
                        'a', 'r', 'j', 'j', 
                        'a', 'r', 'j', 'j', 
                        'b', 'a', 'j', 'j', 
                        'a', 'r', 'j', 'j', 
                        'a', 'r', 'j', 'j', 
                        'b', 'j', 'j', 'j', 
                        'b', 'a', 'r', 'j'};
char card_type_name[4][7] = {"Bright", "Ribbon", "Animal", "Junk"};  //strings for the abbreviations b, r, a, & j in the array above
int card_month[48] = {1, 1, 1, 1, 2, 2, 2, 2, 3, 3, 3, 3, 4, 4, 4, 4, 5, 5, 5, 5, 6, 6, 6, 6, 7, 7, 7, 7, 8, 8, 8, 8, 9, 9, 9, 9, 10, 10, 10, 10, 11, 11, 11, 11, 12, 12, 12, 12};
char month_name[12][10] = {"January", "February", "March", "April", "May", "June", "July", "August", "September", "October", "November", "December"};
char month_plant[12][15] = {"Pine", "Plum Blossom", "Cherry Blossom", "Wisteria", "Iris", "Peony", "Clover", "Pampas Grass", "Chrysanthemum", "Maple", "Paulownia", "Willow"};
bool cards_in_deck[48];    //for all card trackers, true if present and false if absent
bool cards_in_field[48] = {false};
int num_rounds[3] = {3, 6, 12};

/* npc card info */
bool npc_hand[48] = {false};
bool npc_captured[48] = {false};

/* player card info */
bool player_hand[48] = {false};
bool player_captured[48] = {false};

/* counters/variables */
bool players_turn;
bool is_player_dealer;
int desired_rounds = 1;

/* prototypes */
void game_setup(void);
void play_card(void);
void take_card(void);
void capture_cards(void);
void calculate_score(void);
void choose_rand_card(bool pick_card[], bool place_card[]);    //count available cards, pick random one, mark as used

/**************************************************************************************
 * main: calls game_setup, play_card, take_card, capture_cards, and calculate_score.  *
 * Loops play_card to calculate_score until minimum score is met,                     *
 * asks player to stop or go, resume or end.                                          *
 ************************************************************************************/

 int main(void) 
 {
    game_setup();


    return 0;
 }

/*------------Set up game: determine rounds, first player, and deals--------------------*/
 void game_setup(void) 
 {
    //set cards_in_deck to all true (present) to begin with
    for (int i = 0; i < MAX_CARDS; i++)
        cards_in_deck[i] = true;
    
    /*
    //select number of rounds
    if (desired_rounds == 1) {
        printf("Let's start a game of Godori!\n How many rounds would you like to play?\n");
        printf("Enter 0 for 3 rounds, 1 for 6 rounds, or 2 for 12 rounds: ");
        scanf("%d", &desired_rounds);
        printf("Great! We'll play for %d rounds.\n", num_rounds[desired_rounds]);
    }

    //Select random card to determine dealer
    printf("Now let's see who goes first. We'll pick a random card.\n");

    srand((unsigned) time(NULL));   //seeds with current time
    int guess1, guess2;
    do {
        guess1 = rand() % MAX_CARDS;
        guess2 = rand() % MAX_CARDS;
    } while (guess1 == guess2);

    players_turn = card_month[guess1] > card_month[guess2];     //IMPLEMENT LATER: change order if before 8PM
    is_player_dealer != players_turn;   //dealer goes 2nd
    
    if (players_turn == true)
        printf("You get to go first!\n");
    else
        printf("The npc goes first!\n");
*/
    //Deal cards
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < (DEAL_TO_FIELD / 2); j++) {
            choose_rand_card(cards_in_deck, cards_in_field);
        }
        if (is_player_dealer == false) {
            for (int j = 0; j < (DEAL_TO_PLAYERS / 2); j++) {
                choose_rand_card(cards_in_deck, player_hand);
            }
            for (int j = 0; j < (DEAL_TO_PLAYERS / 2); j++) {
                choose_rand_card(cards_in_deck, npc_hand);
            }
        } else {
            for (int j = 0; j < (DEAL_TO_PLAYERS / 2); j++) {
                choose_rand_card(cards_in_deck, npc_hand);
            }
            for (int j = 0; j < (DEAL_TO_PLAYERS / 2); j++) {
                choose_rand_card(cards_in_deck, player_hand);
            }
        }
    }
    
    /*   Check that cards are being dealt appropriately
    int a = 0, b = 0, c = 0;
    for (int i = 0; i < MAX_CARDS; i++) {
        if (cards_in_field[i] == true) {
            ++a;
        }
        if (npc_hand[i] == true) {
            ++b;
        }
        if (player_hand[i] == true) {
            ++c;
        }
    }
    printf("field: %d\nnpc: %d\nplayer: %d\n", a, b, c);
    */

    //Check hands for sets of 4 (automatically win)
    for (int i = 0; i < MAX_CARDS / 4; i++) {
        int counter = 0;
        for (int j = 0; j < 4; j++) {
            if (player_hand[4 * i + j] == true) {
                ++counter;
            } 
        }
        if (counter == 4) {
            printf("Player had 4 cards of the same month and wins the game!\n");
            return;
        }
    }

    printf("The cards have been dealt, your hand is:");


 }

 /*--------------Scan available cards and choose a random one--------------------*/
 void choose_rand_card(bool pick_card[], bool place_card[])
 {
    int available_cards = 0;
    int rand_card, index, i;
    srand((unsigned) time(NULL));

    for (i = 0; i < MAX_CARDS; i++) {
        if (pick_card[i] == true) {
            ++available_cards;
        }
    }

    rand_card = rand() % available_cards;
    //printf("cards available: %d\n random card: %d\n", available_cards, rand_card);

    available_cards = 0;
    for (i = 0; i < MAX_CARDS; i++)
        if (pick_card[i] == true) {
            ++available_cards;
            if ((available_cards - 1) == rand_card) {
                //printf("available card #: %d\n random card index: %d\n", available_cards, i);
                pick_card[i] = false;
                place_card[i] = true;
                return;
            }
        }
 }