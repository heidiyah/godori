/************************************************************************************
 * File: main.c                                                                   *
 * Author: Heidi                                                                    *
 * Purpose: Simulates a 2-player game of Godori (Go-Stop) with an npc, Matgo rules  *
 ************************************************************************************/

#include "godori.h"


 int main(int argc, char *argv[])
 {
   unsigned int seed;

   if (argc > 1)
      seed = (unsigned) atoi(argv[1]);   //seed given on command line, same game each run
   else {
      seed = (unsigned) time(NULL);      //no seed given, seeds with current time
      printf("Seed: %u\n", seed);        //print so a random game can be replayed
   }

   srand(seed);
   game_setup();
   game_loop();


    return 0;
 }