// card.h

#ifndef CARD_H
#define CARD_H

#include <stdio.h>
#include <stdlib.h> //random numbers
#include <time.h>
#include <stdbool.h>

/* macros */
#define DECK_SIZE 48

enum category {BRIGHT, RIBBON, ANIMAL, JUNK};
enum location {DECK, FIELD, PLAYER, PLAYER_CAPTURED, NPC, NPC_CAPTURED};

/* categories in card.h: Bright = 0, Ribbon = 1, Animal = 2, Junk = 3 */
struct card {
    char *name;
    int month;
    int category;
    char sub_category;
};
extern const struct card card_info[48];

/* player and npc score info */
struct score {
    int multiplier;
    int yaku;
    int bonus;
    int num_of_gos;
};
extern struct score participant_scores[2];

/*-------------prototypes:---------------*/
/* game prep */
bool deal_cards(bool is_player_dealer);
void check_set_of_four(void);
void show_set_of_three(void);


/* Gameplay */
/*
void play_card(void);
void take_card(void);
void capture_cards(void);
*/

/* Utilities */
void show_hand(int card_hand);
void choose_rand_card(int desired_location);    //count available cards, pick random one, mark as used
void put_cards_in_deck(void);
void tally_months(int tally[], int size, int location);

#endif