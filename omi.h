#ifndef OMI_H
#define OMI_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Suits: 0=Clubs, 1=Diamonds, 2=Hearts, 3=Spades
// Ranks: 0=7, 1=8, 2=9, 3=10, 4=J, 5=Q, 6=K, 7=A
struct Card {
    int suit;
    int rank;
};

struct Player {
    char name[30];
    struct Card hand[8];
    int count;
};

// deck.c
void create_deck(struct Card deck[]);
void shuffle_deck(struct Card deck[]);
void deal_cards(struct Card deck[], struct Player p[], int start, int amount);
void print_card(struct Card c);
void show_my_hand(struct Player p);
char* suit_to_str(int s);
char* rank_to_str(int r);

// game.c
void write_log(char msg[]);
void save_partner_cards(struct Player p);
int read_partner_cards(struct Card cards[]);
void remove_partner_card(struct Card played);

int choose_trump(struct Player p[], int chooser);
int human_play(struct Player *p, int lead_suit);
struct Card partner_strategy(struct Player *p, int lead_suit, int trump, struct Card table[], int played_count);
struct Card opponent_strategy(struct Player *p, int lead_suit, int trump, struct Card table[], int played_count);
struct Card computer_turn(struct Player *p, int lead_suit, int trump, struct Card table[], int played_count, int is_partner);
int find_winner(struct Card table[], int order[], int lead_suit, int trump);
void update_score(int t1_tricks, int t2_tricks, int trump_chooser, int *t1_score, int *t2_score, int *draw_bonus);

#endif
