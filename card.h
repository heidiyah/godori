// card.h

#ifndef CARD_H
#define CARD_H

#include <stdio.h>
#include <stdlib.h> //random numbers
#include <time.h>
#include <stdbool.h>

/* macros */
#define DECK_SIZE 48

extern int card_month[48]; //May not need since cards are in order of months, currently used in 1 function

/*-------------prototypes:---------------*/
/* game prep */
void put_cards_in_deck(void);
void deal_cards(bool is_player_dealer);
void check_set_of_four(void);
void show_set_of_three(void);

/* Gameplay */
void play_card(void);
void take_card(void);
void capture_cards(void);

/* Utilities */
void choose_rand_card(bool pick_card[], bool place_card[]);    //count available cards, pick random one, mark as used
void show_hand(int card_hand);
//void show_hand(bool cards[], char location[]);

#endif