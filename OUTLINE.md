Goal: Program a 2-person Godori (Go-Stop) game without betting and with the computer as one player. Begin with no graphics, introduce them later for more complexity. (also start with no jokers)


Game Prep:
1. Ask player for desired rounds: 3, 6, 12, or first to reach 50 points (save for later, complicated).
2. bimilnajjang - each player draws a random card, if after 8pm earliest month goes first, if during day goes last.
3. Deal - 10 cards to each player, 8 to field, rest to draw pile.
3.1: Check field for set of 4, if so re-deal.
4. Check hands for sets of 4 - win or draw if both players have sets. Check field for set of 3, stack together.
5. If no win, can choose to reveal set of 3 (doubles points, multiplies)

Gameplay:
1. Choose card in hand to play (card/s must match month, cards remain on field)
    a. If set of 3 play all (bombs the field).  
    b. If 2 cards are a match player gets to choose which they want.
    c. If no month lay upright along others in field.
    d. Can lay a card that doesn't match in the field.
2. Take a card from the draw pile
    a. If it belongs to the same month as another card in the field take both cards.
    b. If it matches 2 cards, player chooses which to take.
    c. If the card matches 3 cards, take all.
    d. If no match, lay in field.
3. Matched cards are placed in player's score pile
    a. special events are checked (involve stealing junk card).
4. Score pile is checked
    a. If minimum point requirement is met, player decides to Stop or Go
        i. Go - play resumes, cannot call again until points increase.
        ii. Stop - Scores are calculated.

Special Events:
1. Player bombs the field
2. Player captures a stack of 3
3. Only 2 cards left in field (in the middle of a round), player takes both in turn. Either same month or different.
4. Player plays card in step 2 then captures it in step 3.

Scoring:
Score = (total of player's yaku + bonus points) * multipliers

1. Only the player that said Stop gains points, unless no one said it and reached the minimum points. No one gets points if the minimum was not reached, or if someone said Go and did not increase their score.
2. If winner called Go, 1 bonus point/Go up to 2 Go's
3. x2 multiplier for:
    a. Each triplet revealed during the round
    b. Capturing 7 or more animal cards
    c. Each bomb on the field
    d. If winner scores with bright cards and opponent has none
    e. If previous game had no winner (stacks)
    f. For each Go said by winner (3 and up) 2x multiplier for each one
    g. If winner has at least 10 junk cards and opponent has less than 5

Track score until end of rounds.

*************************************************************************************************************************************

Coding to do:
x get multiple files working
x avoid using card_month and instead structure of card order
x complete show_set_of_three:
    x log decision to show set as final score multiplier
        x decide on score structure/tracking
    x add hidden npc decision (random) to also show or hide set of show_set_of_three
- develop game_loop()
    - fnc for play a card:
        - show player their cards, assign #'s to choose from
            - further specify if 2 cards on field in same month of chosen card
        - if no card in field lay chosen in field (add confirmation message if there are cards that match)
        



- Implement rounds (after base game is completed)