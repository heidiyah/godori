// card.c

#include "card.h"

/*----------macros:-----------*/
#define DEAL_TO_PLAYERS 10
#define DEAL_TO_FIELD 8

/* Point Cards */
/*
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
*/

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
/*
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
                        */
char card_type_name[4][7] = {"Bright", "Ribbon", "Animal", "Junk"};  //strings for the abbreviations b, r, a, & j in the array above
//int card_month[48] = {1, 1, 1, 1, 2, 2, 2, 2, 3, 3, 3, 3, 4, 4, 4, 4, 5, 5, 5, 5, 6, 6, 6, 6, 7, 7, 7, 7, 8, 8, 8, 8, 9, 9, 9, 9, 10, 10, 10, 10, 11, 11, 11, 11, 12, 12, 12, 12};
char month_name[12][10] = {"January", "February", "March", "April", "May", "June", "July", "August", "September", "October", "November", "December"};
char month_plant[12][15] = {"Pine", "Plum Blossom", "Cherry Blossom", "Wisteria", "Iris", "Peony", "Clover", "Pampas Grass", "Chrysanthemum", "Maple", "Paulownia", "Willow"};

/* deck and field card info */
enum location {DECK, FIELD, PLAYER, PLAYER_CAPTURED, NPC, NPC_CAPTURED};
char card_location_names[6][20] = {"Deck", "Field", "Player", "Player's Score Pile", "NPC", "NPC's Score Pile"};
int card_locations[48];
/*
bool cards_in_deck[48];    //for all card trackers, true if present and false if absent
bool cards_in_field[48] = {false};

/* npc card info */
/*
bool npc_hand[48] = {false};
bool npc_captured[48] = {false};

/* player card info */
/*
bool player_hand[48] = {false};
bool player_captured[48] = {false};
*/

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
  //void show_hand(bool cards[], char locations[])
  void show_hand(int card_hand)
 {
   /* printf("%s cards are:\n", card_locations[card_hand]);
    for (int i = 0; i < DECK_SIZE / 4; i++) {
        for (int j = 0; j < 4; j++) {
            if (cards[4 * i + j] == true) {
                printf("%s-%s: %s ", month_name[i], month_plant[i], card_name[4 * i + j]);
                int type;
                switch (card_type[4 * i + j]) {
                    case 'b': type = BRIGHT; break;
                    case 'r': type = RIBBON; break;
                    case 'a': type = ANIMAL; break;
                    case 'j': type = JUNK; break;
                    default:  printf("Could not determine card type.\n");
                }
                printf("(%s)\n", card_type_name[type]);
            }
        }
    }*/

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
        card_locations[i] = 0;

    return;
}