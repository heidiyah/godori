#ifndef GODORI_H
#define GODORI_H

#include <stdio.h>
#include <stdlib.h> //random numbers
#include <time.h>
#include <stdbool.h>

/* npc card info */
extern bool npc_hand[48];
extern bool npc_captured[48];

/* player card info */
extern bool player_hand[48];
extern bool player_captured[48];

/*-------------prototypes:---------------*/
/* game prep */
void put_cards_in_deck(void);
void select_rounds(void);
void determine_dealer(void);
void deal_cards(void);
void check_set_of_four(void);
void show_set_of_three(void);

/* Gameplay */
void play_card(void);
void take_card(void);
void capture_cards(void);
void calculate_score(void);

/* Utilities */
void show_hand(bool cards[], char location[]);
void choose_rand_card(bool pick_card[], bool place_card[]);    //count available cards, pick random one, mark as used


#endif