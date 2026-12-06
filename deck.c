#include "omi.h"

void create_deck(struct Card deck[]) {
    int k = 0;
    for (int s = 0; s < 4; s++) {
        for (int r = 0; r < 8; r++) {
            deck[k].suit = s;
            deck[k].rank = r;
            k++;
        }
    }
}

void shuffle_deck(struct Card deck[]) {
    for (int i = 0; i < 32; i++) {
        int r = rand() % 32;
        struct Card temp = deck[i];
        deck[i] = deck[r];
        deck[r] = temp;
    }
}

void deal_cards(struct Card deck[], struct Player p[], int start, int amount) {
    int pos = start;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < amount; j++) {
            p[i].hand[p[i].count] = deck[pos];
            p[i].count++;
            pos++;
        }
    }
}

char* suit_to_str(int s) {
    switch (s) {
        case 0: return "Clubs";
        case 1: return "Diamonds";
        case 2: return "Hearts";
        case 3: return "Spades";
        default: return "Unknown";
    }
}

char* rank_to_str(int r) {
    switch (r) {
        case 0: return "7";
        case 1: return "8";
        case 2: return "9";
        case 3: return "10";
        case 4: return "J";
        case 5: return "Q";
        case 6: return "K";
        case 7: return "A";
        default: return "?";
    }
}

void print_card(struct Card c) {
    printf("%s of %s", rank_to_str(c.rank), suit_to_str(c.suit));
}

void show_my_hand(struct Player p) {
    printf("\nYour Hand:\n");
    for (int i = 0; i < p.count; i++) {
        printf("  %d. ", i + 1);
        print_card(p.hand[i]);
        printf("\n");
    }
}
