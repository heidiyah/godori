// godori.h

#ifndef GODORI_H
#define GODORI_H

#include <stdio.h>
#include <stdlib.h> //random numbers
#include <time.h>
#include <stdbool.h>

/*----------macros:-----------*/


/*-------------prototypes:---------------*/
/* main */
void game_setup(void);
void game_loop(void);
void game_end(void);

/* game prep */
void select_rounds(void);
void determine_dealer(void);

/* Gameplay */
void calculate_score(void);

/* Utilities */
void deal_loop(void);




#endif