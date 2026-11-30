#include "client.h"

int handle_msg(struct user *users, int *n_users, struct chat_history *history, struct ui *ui) {
  int err = 0;
  size_t msg_size = 0;
  pid_t sender = 0, my_pid = getpid();
  enum chat_cmd cmd = NO_COMMAND;
  char *content = NULL;
  char nickname[MAX_NICKNAME_LENGTH] = {};

  get_last_msg(history, &msg_size, &sender, &cmd, content);
  err = pid_to_nick(users, *n_users, sender, nickname);
  if (0 != err) goto exit;

  switch (msg->cmd) {
    case MSG:
      wprintw(ui.history, "%s: %s\n", nickname, content);
      break;
    case JOIN:
      wprintw(ui.history, "%s присоединился к чату\n", nickname);
      (*n_users)++;
      update_users_list(users, n_users, ui->users);
      break;
    case QUIT:
      if (sender == my_pid || 1 == my_pid) {
        // мы выходим
      } else {
        wprintw(ui.history, "%s покинул чат\n", nickname);
        (*n_users)--;
        update_users_list(users, n_users, ui->users);
      }
      break;
    default:
      fprintf(stderr,
              "Предупреждение: сообщение неизвестного типа\n"
              "Отправитель [%d] %s, тип %d,\n"
              "содержимое: %s.\n",
              sender, nickname, cmd, content);
      wprintw(ui.history,
              "Предупреждение: сообщение неизвестного типа\n"
              "Отправитель [%d] %s, тип %d,\n"
              "содержимое: %s.\n",
              sender, nickname, cmd, content);
  }

  if (NULL != content) free(content);

exit:  
  return err;
}
