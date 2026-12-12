#include "client.h"

int handle_msg(struct user *users, struct chat_history *history, struct ui *ui,
               int *is_running) {
  int err = 0;
  size_t msg_size = 0;
  pid_t sender = 0, my_pid = getpid();
  enum chat_command cmd = NO_COMMAND;
  char *content = NULL;
  char nickname[MAX_NICKNAME_LENGTH] = {};

  read_msg(history, history->last_msg, &msg_size, &sender, &cmd, &content);
  fprintf(stderr, "last: %d %d %s\n", sender, cmd, content);
  if (0 != sender) {
    err = pid_to_nick(users, sender, nickname);
    if (0 != err) goto exit;
  }

  switch (cmd) {
    case MSG:
      wprintw(ui->history, "\n%s: %s", nickname, content);
      break;
    case JOIN:
      wprintw(ui->history, "\n%s присоединился к чату", nickname);
      update_users_list(users, ui->users_list);
      break;
    case QUIT:
      if (sender == my_pid || 1 == sender) {
        // мы выходим
        *is_running = 0;
      } else {
        wprintw(ui->history, "\n%s покинул чат", nickname);
        update_users_list(users, ui->users_list);
      }
      break;
    case NO_COMMAND:
      // ничего не делаем.
      break;
    default:
      fprintf(stderr,
              "Предупреждение: сообщение неизвестного типа\n"
              "Отправитель [%d] %s, тип %d,\n"
              "содержимое: %s.\n",
              sender, nickname, cmd, content);
      wprintw(ui->history,
              "Предупреждение: сообщение неизвестного типа\n"
              "Отправитель [%d] %s, тип %d,\n"
              "содержимое: %s.\n",
              sender, nickname, cmd, content);
  }

exit:
  return err;
}
