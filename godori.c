// godori.c
// contains full gameplay

#include "godori.h"
#include "card.h"

/*----------#define here:-----------*/
#define PLAYER 0
#define NPC 1
#define FIELD 2
#define DECK 3

int num_rounds[3] = {3, 6, 12};

/* counters/variables */
bool players_turn;
bool is_player_dealer;

/*------------Set up game: determine rounds, first player, and deals--------------------*/
void game_setup(void)
{
    // Game setup
    put_cards_in_deck();
    
    //select_rounds(); // NOT IMPLEMENTED YET IN GAMEPLAY
    determine_dealer(); // calls choose_rand_card()
    deal_cards(is_player_dealer);
    check_set_of_four();
    printf("Completed program\n");
    //show_hand(PLAYER);
    //show_hand(player_hand, card_locations[PLAYER]);
    //show_set_of_three();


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
    printf("Now let's see who goes first. We'll pick a random card.\n");

    srand((unsigned) time(NULL));   //seeds with current time
    int guess1, guess2;
    do {
        guess1 = rand() % DECK_SIZE;
        guess2 = rand() % DECK_SIZE;
    } while (guess1 == guess2);

    players_turn = card_month[guess1] > card_month[guess2];     //IMPLEMENT LATER: change order if before 8PM
    is_player_dealer != players_turn;   //dealer goes 2nd
    
    if (players_turn == true)
        printf("You get to go first!\n");
    else
        printf("The npc goes first!\n");

    return;
}
