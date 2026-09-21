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

/* point info */
struct score participant_scores[2] = {{0, 0, 0, 0}, {0, 0, 0, 0}};  // will need to divide PLAYER and NPC enums by 2 and subtract 1 to get desired element

bool deal_cards(bool is_player_dealer)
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

    // check field for set of 4, if so re-deal
    int tally[12], size = 12, set_limit = 3;

    tally_months(tally, size, FIELD);
    // check for sets of 4
    for (int i = 0; i < 12; i++) {
        if (tally[i] >= set_limit) {
            printf("A set of 4 was dealt to the field, must deal again!\n");
            return true;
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

    return 0;
}

void check_set_of_four(void)
{
    int tally[12], size = 12, set_limit = 4;

    tally_months(tally, size, PLAYER);
    // check for sets of 4
    for (int i = 0; i < 12; i++) {
        if (tally[i] >= set_limit) {
            printf("You had 4 cards of the month %s and wins the game!\n", month_name[i]);
            return;
        }
    }

    // add check for npc

    return;
}

void show_set_of_three(void)
 {
    int tally[12], size = 12, set_limit = 3;
    char answer;
    // check player's hand
    tally_months(tally, size, PLAYER);

    printf("Checking Player's hand for a set of 3....\n");
    for (int i = 0; i < 12; i++) {
        if (tally[i] >= set_limit) {
            printf("You have 3 cards of the month %s, do you want to show them to double your final score? (answer y/n): ", month_name[i]);
            scanf("%c", &answer);

            switch (answer) {
                case 'y': case 'Y': participant_scores[PLAYER/2 - 1].multiplier = 2;
                    printf("The enemy has seen your disadvantage, a 2x multiplier is applied to your final score upon winning.\n");
                    break;
                case 'n': case 'N': break;
                default: printf("Invalid response\n");
            }
            goto exit_loop;
        }
    }

    // check for NPC's hand, randomly decides to show or not
    exit_loop:
        printf("Checking NPC's hand for a set of 3....\n");

    int decision_npc, month;

    tally_months(tally, size, NPC);

    for (int i = 0; i < 12; i++) {
        if (tally[i] >= set_limit) {

            month = i + 1;
            decision_npc = 1;//rand() % 2; // 2 players, change if implementing multiple players

            switch (decision_npc) {
                case 1: participant_scores[NPC/2 - 1].multiplier = 2;
                    printf("The NPC has decided to show you their set of 3 from the month %s, a 2x multiplier is applied to their final score upon winning.\n", month_name[i]);
                    break;
                case 0: break;
                default: printf("Error occurred\n");
            }
        }
    }

    if (decision_npc == 1) {
        int type;
        for (int i = 0; i < DECK_SIZE; i++) {
            /*printf("i=%d: location=%d, month=%d, target month=%d, name=%s\n",
                i,
                card_locations[i],
                card_info[i].month,
                month,
                card_info[i].name);*/

            if (card_locations[i] == NPC && card_info[i].month == month) {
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
    }

    return;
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

void tally_months(int tally[], int size, int location)
{
    int month;
    // initialize tally to zeros
    for (int i = 0; i < size; i++) {
        tally[i] = 0;
    }
    // count how many cards of each month are present for a given location
    for (int i = 0; i < DECK_SIZE; i++) {
        if (card_locations[i] == location) {
            month = card_info[i].month;
            tally[month - 1] += 1;
        }
    }

    return;
}