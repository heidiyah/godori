// card.c

#include "card.h"

/*----------macros:-----------*/
#define DEAL_TO_PLAYERS 10
#define DEAL_TO_FIELD 8

/*----------------card database/info----------------*/
/* categories in card.h: Bright = 0, Ribbon = 1, Animal = 2, Junk = 3 */

const struct card card_info[48] = 
{{"Crane", 1, 0},           {"Red Poetry", 1, 1, 'r'},      {"Chaff", 1, 3},        {"Chaff", 1, 3},
{"Nightingale", 2, 2, 'a'}, {"Red Poetry", 2, 1, 'r'},      {"Chaff", 2, 3},        {"Chaff", 2, 3},
{"Curtain", 3, 0},          {"Red Poetry", 3, 1, 'r'},      {"Chaff", 3, 3},        {"Chaff", 3, 3},
{"Cuckoo", 4, 2, 'a'},      {"Red Plain", 4, 1, 'p'},       {"Chaff", 4, 3},        {"Chaff", 4, 3},
{"Bridge", 5, 2},           {"Red Plain", 5, 1, 'p'},       {"Chaff", 5, 3},        {"Chaff", 5, 3},
{"Butterfly", 6, 2},        {"Blue Poetry", 6, 1, 'b'},     {"Chaff", 6, 3},        {"Chaff", 6, 3},
{"Boar", 7, 2},             {"Red Plain", 7, 1, 'p'},       {"Chaff", 7, 3},        {"Chaff", 7, 3},
{"Moon", 8, 0},             {"Geese", 8, 2, 'a'},           {"Chaff", 8, 3},        {"Chaff", 8, 3},
{"Sake Cup", 9, 2},         {"Blue Poetry", 9, 1, 'b'},     {"Chaff", 8, 3},        {"Chaff", 8, 3},
{"Deer", 10, 2},            {"Blue Poetry", 10, 1, 'b'},    {"Chaff", 10, 3},       {"Chaff", 10, 3},
{"Pheonix", 11, 0, 'a'},    {"Chaff", 11, 3},               {"Chaff", 11, 3},       {"Red Chaff", 11, 3, 'd'},
{"Rain Main", 12, 0},       {"Swallow", 12, 2},             {"Plain Red", 12, 1},   {"Lightning", 12, 3, 'd'}
};

/* Card/game information    */
char card_type_name[4][7] = {"Bright", "Ribbon", "Animal", "Junk"};
char month_name[12][10] = {"January", "February", "March", "April", "May", "June", "July", "August", "September", "October", "November", "December"};
char month_plant[12][15] = {"Pine", "Plum Blossom", "Cherry Blossom", "Wisteria", "Iris", "Peony", "Clover", "Pampas Grass", "Chrysanthemum", "Maple", "Paulownia", "Willow"};

/* deck and field card info */
char card_location_names[6][20] = {"Deck", "Field", "Player", "Player's Score Pile", "NPC", "NPC's Score Pile"};
int card_locations[48];

void deal_cards(bool is_player_dealer)
{
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < (DEAL_TO_FIELD / 2); j++) {
            choose_rand_card(FIELD);
        }
        if (is_player_dealer == false) {
            for (int j = 0; j < (DEAL_TO_PLAYERS / 2); j++) {
                choose_rand_card(PLAYER);
            }
            for (int j = 0; j < (DEAL_TO_PLAYERS / 2); j++) {
                choose_rand_card(NPC);
            }
        } else {
            for (int j = 0; j < (DEAL_TO_PLAYERS / 2); j++) {
                choose_rand_card(NPC);
            }
            for (int j = 0; j < (DEAL_TO_PLAYERS / 2); j++) {
                choose_rand_card(PLAYER);
            }
        }
    }

    /*
    // Check that cards are being dealt appropriately
    int a = 0, b = 0, c = 0;
    for (int i = 0; i < DECK_SIZE; i++) {
        if (card_locations[i] == FIELD) {
            ++a;
        }
        if (card_locations[i] == NPC) {
            ++b;
        }
        if (card_locations[i] == PLAYER) {
            ++c;
        }
    }
    printf("field: %d\nnpc: %d\nplayer: %d\n", a, b, c);
    */

    return;
}

void check_set_of_four(void)
{
    for (int n = 3; n < 6; n += 2) {
        for (int i = 0; i < DECK_SIZE / 4; i++) {
            int counter = 0;
            for (int j = 0; j < 4; j++) {
                if (card_locations[4 * i + j] == n) {
                    ++counter;
                } 
            }
            if (counter == 4) {
                printf("Player had 4 cards of the same month and wins the game!\n");
                return;
            }
        }
    }
    printf("checked for sets of 4\n");
    return;
}

void show_set_of_three(void)
 {
    
 }
 

 /*-------------------Utilities----------------------*/
  void show_hand(int card_hand)
 {
    int month, type;
    printf("%s cards are:\n", card_location_names[card_hand]);
    for (int i = 0; i < DECK_SIZE; i++) {
        if (card_locations[i] == card_hand) {
            month = card_info[i].month - 1; // to match indices
            printf("%s-%s: %s ", month_name[month], month_plant[month], card_info[i].name);
            switch (card_info[i].category) {
                    case 0: type = BRIGHT; break;
                    case 1: type = RIBBON; break;
                    case 2: type = ANIMAL; break;
                    case 3: type = JUNK; break;
                    default: printf("Could not determine card type.\n");
                }
                //printf("category = %d\n", card_info[4 * i + j].category);
                printf("(%s)\n", card_type_name[type]);
        }
    }

    return;
 }

  void choose_rand_card(int desired_location)
 {
    int available_cards = 0;
    int rand_card, index, i;
    srand((unsigned) time(NULL)); // seed randomizer w/ current time

    // Count available cards
    for (i = 0; i < DECK_SIZE; i++) {
        if (card_locations[i] == DECK) {
            ++available_cards;
        }
    }
    // pick random available card
    rand_card = rand() % available_cards;
    //printf("cards available: %d\n random card: %d\n", available_cards, rand_card);

    // scan back through available cards, stop at one chosen and change location
    available_cards = 0;
    for (i = 0; i < DECK_SIZE; i++)
        if (card_locations[i] == DECK) {
            ++available_cards;
            if ((available_cards - 1) == rand_card) {
                //printf("available card #: %d\n random card index: %d\n", available_cards, i);
                card_locations[i] = desired_location;
                return;
            }
        }
 }

 void put_cards_in_deck(void)
{
    //set cards_in_deck to all true (present) to begin with
    for (int i = 0; i < DECK_SIZE; i++)
        card_locations[i] = DECK;

    return;
}