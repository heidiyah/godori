// godori.c
// contains full gameplay

#include "godori.h"
#include "card.h"

/*----------#define here:-----------*/

int num_rounds[3] = {3, 6, 12};

/* counters/variables */
bool players_turn;
bool is_player_dealer;
bool redeal;

/*------------Set up game: determine rounds, first player, and deals--------------------*/
void game_setup(void)
{
    //select_rounds(); // NOT IMPLEMENTED YET IN GAMEPLAY
    participant_scores[PLAYER/2 - 1].multiplier = 1;
    participant_scores[NPC/2 - 1].multiplier = 1;
    deal_loop(); // puts cards in deck, picks dealer, deals, checks if redeal is needed
    check_set_of_four();
    printf("\n");
    show_hand(PLAYER);
    printf("\n");
    show_hand(FIELD);
    printf("\n");
    show_set_of_three();

    printf("Completed startup\n");

    return;
}

void game_loop(void)
{
    



    return;
}




/*------------------gameplay functions------------------*/
void select_rounds(void)
{
    int enable_rounds;
    printf("Let's start a game of Godori!\n How many rounds would you like to play?\n");
    printf("Enter 0 for 3 rounds, 1 for 6 rounds, or 2 for 12 rounds: ");
    scanf("%d", &enable_rounds);
    printf("Great! We'll play for %d rounds.\n", num_rounds[enable_rounds]);
    
    return;
}

void determine_dealer(void)
{
    printf("Let's see who goes first. We'll pick a random card.\n");

    int guess1, guess2;
    do {
        guess1 = rand() % DECK_SIZE;
        guess2 = rand() % DECK_SIZE;
    } while (guess1 == guess2);

    players_turn = card_info[guess1].month > card_info[guess2].month; //IMPLEMENT LATER: change order if before 8PM
    is_player_dealer = !players_turn;   //dealer goes 2nd
    
    if (players_turn == true)
        printf("You get to go first!\n");
    else
        printf("The npc goes first!\n");

    return;
}

/*-------------------Utilities---------------------*/
void deal_loop(void)
{
    do {
        redeal = false;
        put_cards_in_deck();
        //printf("Cards are in deck\n");
        determine_dealer(); // calls choose_rand_card()
        //printf("Dealer determined\n");
        redeal = deal_cards(is_player_dealer);
        //printf("%d", redeal);
    } while (redeal == true);
    
    return;
}
