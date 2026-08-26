/************************************************************************************
 * File: main.c                                                                   *
 * Author: Heidi                                                                    *
 * Purpose: Simulates a 2-player game of Godori (Go-Stop) with an npc, Matgo rules  *
 ************************************************************************************/

#include "godori.h"

#define PLAYER 0
#define NPC 1
#define FIELD 2
#define DECK 3

char card_locations[4][7] = {"Player", "NPC", "Field", "Deck"};

/* npc card info */
bool npc_hand[48] = {false};
bool npc_captured[48] = {false};

/* player card info */
bool player_hand[48] = {false};
bool player_captured[48] = {false};

 int main(void) 
 {
    // Game setup
    put_cards_in_deck();
    
    select_rounds(); // NOT IMPLEMENTED YET IN GAMEPLAY
    determine_dealer(); // calls choose_rand_card()
    deal_cards();
    check_set_of_four();

    show_hand(player_hand, card_locations[PLAYER]);
    //show_set_of_three();


    return 0;
 }