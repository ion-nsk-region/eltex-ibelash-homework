#include "client.h"

int run(struct user *users, struct chat_history *history, sem_t *data_updated, sem_t *count_reads, sem_t *next_turn, struct ui *ui) {
    int err = 0, n_users = 0;

    update_users_list(users, &n_users, ui->users);
    read_history(history, ui->history);

    do {
            refresh_windows(ui);
            sem_wait(data_updated);
            handle_msg(users, &n_users, history, ui);
            sem_post(count_reads);
            sem_wait(next_turn);
    } while (QUIT != msg.cmd);

    return err;
}
