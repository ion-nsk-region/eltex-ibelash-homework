#include "client.h"

int run(struct user *users, struct chat_history *history, sem_t *data_updated,
        sem_t *count_reads, sem_t *next_turn, struct ui *ui) {
  int err = 0, n_users = 0, is_running = 1;

  update_users_list(users, &n_users, ui->users_list);
  read_history(history, ui->history, users, n_users);

  do {
    refresh_windows(*ui);
    sem_wait(data_updated);
    err = handle_msg(users, &n_users, history, ui, &is_running);
    if (1 == is_running) {
      sem_post(count_reads);
      sem_wait(next_turn);
    }
  } while (0 == err && 1 == is_running);

  return err;
}
