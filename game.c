#include "omi.h"

void write_log(char msg[]) {
    FILE *fp = fopen("game_log.txt", "a");
    if (fp == NULL) {
        return;
    }
    fprintf(fp, "%s\n", msg);
    fclose(fp);
}

void save_partner_cards(struct Player p) {
    FILE *fp = fopen("partner.txt", "w");
    if (fp == NULL) {
        printf("Error saving partner.txt\n");
        return;
    }
    for (int i = 0; i < p.count; i++) {
        fprintf(fp, "%d %d\n", p.hand[i].suit, p.hand[i].rank);
    }
    fclose(fp);
}

int read_partner_cards(struct Card cards[]) {
    FILE *fp = fopen("partner.txt", "r");
    if (fp == NULL) {
        return 0;
    }
    int n = 0;
    while (fscanf(fp, "%d %d", &cards[n].suit, &cards[n].rank) == 2) {
        n++;
        if (n == 8) {
            break;
        }
    }
    fclose(fp);
    return n;
}

void remove_partner_card(struct Card played) {
    struct Card temp[8];
    int total = read_partner_cards(temp);

    FILE *fp = fopen("partner.txt", "w");
    if (fp == NULL) {
        return;
    }

    int deleted = 0;
    for (int i = 0; i < total; i++) {
        if (deleted == 0 && temp[i].suit == played.suit && temp[i].rank == played.rank) {
            deleted = 1;
        } else {
            fprintf(fp, "%d %d\n", temp[i].suit, temp[i].rank);
        }
    }
    fclose(fp);
}

int has_suit(struct Player p, int suit) {
    for (int i = 0; i < p.count; i++) {
        if (p.hand[i].suit == suit) {
            return 1;
        }
    }
    return 0;
}

struct Card remove_card(struct Player *p, int index) {
    struct Card c = p->hand[index];
    for (int i = index; i < p->count - 1; i++) {
        p->hand[i] = p->hand[i + 1];
    }
    p->count--;
    return c;
}

// returns 1 if c1 beats c2
int card_wins(struct Card c1, struct Card c2, int lead_suit, int trump) {
    if (c1.suit == trump && c2.suit != trump) {
        return 1;
    }
    if (c1.suit != trump && c2.suit == trump) {
        return 0;
    }
    if (c1.suit == c2.suit) {
        if (c1.rank > c2.rank) {
            return 1;
        }
        return 0;
    }
    if (c1.suit == lead_suit) {
        return 1;
    }
    return 0;
}

int choose_trump(struct Player p[], int chooser) {
    int trump = 0;
    char log_str[100];

    if (chooser == 0) {
        show_my_hand(p[0]);
        printf("\nChoose Trump Suit (1:Clubs, 2:Diamonds, 3:Hearts, 4:Spades): ");
        while (1) {
            if (scanf("%d", &trump) == 1 && trump >= 1 && trump <= 4) {
                trump = trump - 1;
                break;
            }
            while (getchar() != '\n');
            printf("Invalid input. Enter 1 to 4: ");
        }
    } else {
        // computer counts which suit it has the most cards of
        int counts[4] = {0, 0, 0, 0};
        for (int i = 0; i < p[chooser].count; i++) {
            counts[p[chooser].hand[i].suit]++;
        }
        int best = 0;
        for (int i = 1; i < 4; i++) {
            if (counts[i] > counts[best]) {
                best = i;
            }
        }
        trump = best;
        printf("\n%s selected %s as Trump.\n", p[chooser].name, suit_to_str(trump));
    }

    sprintf(log_str, "Trump selected by %s: %s", p[chooser].name, suit_to_str(trump));
    write_log(log_str);
    return trump;
}

int human_play(struct Player *p, int lead_suit) {
    int choice;
    int must_follow = 0;

    if (lead_suit != -1 && has_suit(*p, lead_suit) == 1) {
        must_follow = 1;
    }

    show_my_hand(*p);
    while (1) {
        printf("Select a card (1-%d): ", p->count);
        if (scanf("%d", &choice) != 1 || choice < 1 || choice > p->count) {
            while (getchar() != '\n');
            printf("Wrong number, try again.\n");
            continue;
        }

        int idx = choice - 1;
        if (must_follow == 1 && p->hand[idx].suit != lead_suit) {
            printf("You must follow the lead suit (%s)!\n", suit_to_str(lead_suit));
            continue;
        }
        return idx;
    }
}

struct Card partner_strategy(struct Player *p, int lead_suit, int trump, struct Card table[], int played_count) {
    // read partner's cards from partner.txt
    p->count = read_partner_cards(p->hand);
    int pick = 0;

    if (lead_suit == -1) {
        // if leading, play highest card
        for (int i = 1; i < p->count; i++) {
            if (p->hand[i].rank > p->hand[pick].rank) {
                pick = i;
            }
        }
    } else if (has_suit(*p, lead_suit) == 1) {
        // must follow suit: try to beat table, else play lowest of lead suit
        int high = -1;
        int low = -1;
        for (int i = 0; i < p->count; i++) {
            if (p->hand[i].suit == lead_suit) {
                if (high == -1 || p->hand[i].rank > p->hand[high].rank) high = i;
                if (low == -1 || p->hand[i].rank < p->hand[low].rank) low = i;
            }
        }

        struct Card best_on_table = table[0];
        for (int i = 1; i < played_count; i++) {
            if (card_wins(table[i], best_on_table, lead_suit, trump) == 1) {
                best_on_table = table[i];
            }
        }

        if (card_wins(p->hand[high], best_on_table, lead_suit, trump) == 1) {
            pick = high;
        } else {
            pick = low;
        }
    } else {
        // no lead suit: cut with lowest trump if available, else dump lowest card
        int trump_idx = -1;
        int low_idx = 0;
        for (int i = 0; i < p->count; i++) {
            if (p->hand[i].suit == trump) {
                if (trump_idx == -1 || p->hand[i].rank < p->hand[trump_idx].rank) {
                    trump_idx = i;
                }
            }
            if (p->hand[i].rank < p->hand[low_idx].rank) {
                low_idx = i;
            }
        }
        if (trump_idx != -1) {
            pick = trump_idx;
        } else {
            pick = low_idx;
        }
    }

    struct Card played = remove_card(p, pick);
    remove_partner_card(played);
    return played;
}

struct Card opponent_strategy(struct Player *p, int lead_suit, int trump, struct Card table[], int played_count) {
    int pick = 0;

    if (lead_suit == -1) {
        // lead with first card or a high card
        for (int i = 1; i < p->count; i++) {
            if (p->hand[i].rank > p->hand[pick].rank) {
                pick = i;
            }
        }
    } else if (has_suit(*p, lead_suit) == 1) {
        // play highest card of the lead suit
        pick = -1;
        for (int i = 0; i < p->count; i++) {
            if (p->hand[i].suit == lead_suit) {
                if (pick == -1 || p->hand[i].rank > p->hand[pick].rank) {
                    pick = i;
                }
            }
        }
    } else {
        // if has trump, play it; otherwise play first card
        int found_trump = -1;
        for (int i = 0; i < p->count; i++) {
            if (p->hand[i].suit == trump) {
                found_trump = i;
                break;
            }
        }
        if (found_trump != -1) {
            pick = found_trump;
        } else {
            pick = 0;
        }
    }

    return remove_card(p, pick);
}

struct Card computer_turn(struct Player *p, int lead_suit, int trump, struct Card table[], int played_count, int is_partner) {
    if (is_partner == 1) {
        return partner_strategy(p, lead_suit, trump, table, played_count);
    } else {
        return opponent_strategy(p, lead_suit, trump, table, played_count);
    }
}

int find_winner(struct Card table[], int order[], int lead_suit, int trump) {
    int win = 0;
    for (int i = 1; i < 4; i++) {
        if (card_wins(table[i], table[win], lead_suit, trump) == 1) {
            win = i;
        }
    }
    return order[win];
}

void update_score(int t1_tricks, int t2_tricks, int trump_chooser, int *t1_score, int *t2_score, int *draw_bonus) {
    char log_str[120];
    int trump_team = 2;
    if (trump_chooser == 0 || trump_chooser == 2) {
        trump_team = 1;
    }

    if (t1_tricks == t2_tricks) {
        printf("\nDeal ended in a Draw (4-4)! Next deal gives 2 points.\n");
        *draw_bonus = 1;
        write_log("Deal Draw (4-4). Next deal is worth 2 points.");
        return;
    }

    int winner_team = 2;
    if (t1_tricks > t2_tricks) {
        winner_team = 1;
    }

    int pts = 1;
    if (*draw_bonus == 1) {
        pts = 2;
        *draw_bonus = 0;
    } else if (winner_team != trump_team) {
        pts = 2;
    }

    if (winner_team == 1) {
        *t1_score = *t1_score + pts;
    } else {
        *t2_score = *t2_score + pts;
    }

    printf("\nTeam %d won the deal (%d - %d) -> +%d point(s)\n", winner_team, t1_tricks, t2_tricks, pts);
    printf("Score -> Team 1: %d | Team 2: %d\n", *t1_score, *t2_score);

    sprintf(log_str, "Deal Winner: Team %d (%d-%d), +%d pts | Total: T1=%d, T2=%d",
            winner_team, t1_tricks, t2_tricks, pts, *t1_score, *t2_score);
    write_log(log_str);
}
