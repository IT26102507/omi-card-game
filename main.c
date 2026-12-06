#include "omi.h"

int main() {
    srand(time(NULL));

    int choice;
    printf("===========================\n");
    printf("       OMI CARD GAME       \n");
    printf("===========================\n");
    printf("1. Start New Game\n");
    printf("2. Exit\n");
    printf("Enter choice: ");

    if (scanf("%d", &choice) != 1 || choice != 1) {
        printf("Goodbye!\n");
        return 0;
    }

    // clear old log file
    FILE *fp = fopen("game_log.txt", "w");
    if (fp != NULL) {
        fprintf(fp, "=== OMI GAME LOG ===\n");
        fclose(fp);
    }

    struct Player p[4];
    strcpy(p[0].name, "Player 1 (You)");
    strcpy(p[1].name, "Player 2 (Opp 1)");
    strcpy(p[2].name, "Player 3 (Partner)");
    strcpy(p[3].name, "Player 4 (Opp 2)");

    int t1_score = 0;
    int t2_score = 0;
    int deal = 1;
    int draw_bonus = 0;

    while (t1_score < 10 && t2_score < 10) {
        struct Card deck[32];
        char log_str[120];

        printf("\n--------- DEAL %d ---------\n", deal);
        sprintf(log_str, "\n--- DEAL %d ---", deal);
        write_log(log_str);

        for (int i = 0; i < 4; i++) {
            p[i].count = 0;
        }

        create_deck(deck);
        shuffle_deck(deck);

        // deal first 4 cards
        deal_cards(deck, p, 0, 4);

        int trump_chooser = (deal - 1) % 4;
        int trump = choose_trump(p, trump_chooser);

        // deal remaining 4 cards
        deal_cards(deck, p, 16, 4);
        save_partner_cards(p[2]);

        int t1_tricks = 0;
        int t2_tricks = 0;
        int leader = trump_chooser;

        for (int tr = 1; tr <= 8; tr++) {
            struct Card table[4];
            int order[4];
            int lead_suit = -1;

            printf("\nTrick %d (Trump: %s)\n", tr, suit_to_str(trump));

            for (int turn = 0; turn < 4; turn++) {
                int curr = (leader + turn) % 4;
                order[turn] = curr;
                struct Card played;

                if (curr == 0) {
                    int idx = human_play(&p[0], lead_suit);
                    played = p[0].hand[idx];
                    for (int k = idx; k < p[0].count - 1; k++) {
                        p[0].hand[k] = p[0].hand[k + 1];
                    }
                    p[0].count--;
                } else {
                    int is_partner = 0;
                    if (curr == 2) {
                        is_partner = 1;
                    }
                    played = computer_turn(&p[curr], lead_suit, trump, table, turn, is_partner);
                }

                if (turn == 0) {
                    lead_suit = played.suit;
                }
                table[turn] = played;

                printf("%s played ", p[curr].name);
                print_card(played);
                printf("\n");

                sprintf(log_str, "Trick %d - %s played %s of %s",
                        tr, p[curr].name, rank_to_str(played.rank), suit_to_str(played.suit));
                write_log(log_str);
            }

            int winner = find_winner(table, order, lead_suit, trump);
            printf(">> %s wins Trick %d\n", p[winner].name, tr);

            sprintf(log_str, "Trick %d Winner: %s", tr, p[winner].name);
            write_log(log_str);

            if (winner == 0 || winner == 2) {
                t1_tricks++;
            } else {
                t2_tricks++;
            }
            leader = winner;
        }

        update_score(t1_tricks, t2_tricks, trump_chooser, &t1_score, &t2_score, &draw_bonus);
        deal++;
    }

    printf("\n===========================\n");
    if (t1_score >= 10) {
        printf("Team 1 (You & Partner) Wins!\n");
        write_log("FINAL RESULT: Team 1 Wins!");
    } else {
        printf("Team 2 (Opponents) Wins!\n");
        write_log("FINAL RESULT: Team 2 Wins!");
    }
    printf("Final Score -> Team 1: %d | Team 2: %d\n", t1_score, t2_score);
    printf("===========================\n");

    return 0;
}
