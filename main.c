/************************************************************************************
 * File: main.c                                                                   *
 * Author: Heidi                                                                    *
 * Purpose: Simulates a 2-player game of Godori (Go-Stop) with an npc, Matgo rules  *
 ************************************************************************************/

#include "godori.h"


 int main(void) 
 {
   srand((unsigned) time(NULL));   //seeds with current time
   game_setup();
   game_loop();


    return 0;
 }