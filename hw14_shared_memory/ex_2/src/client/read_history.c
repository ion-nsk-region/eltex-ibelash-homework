#include "client.h"

int read_history(struct chat_history *history, WINDOW *history_win,
                 struct user *users) {
  int err = 0;
  size_t msg_size = 0, msg_offset = history->first_msg;
  pid_t sender = 0;
  enum chat_command cmd = NO_COMMAND;
  char *content = NULL;
  char nickname[MAX_NICKNAME_LENGTH] = {};

  fprintf(stderr, "DEBUG: Считываем историю:\n");
  do {
    read_msg(history, msg_offset, &msg_size, &sender, &cmd, &content);
    fprintf(stderr, "%d %d %s\n", sender, cmd, content);
    if (msg_offset == history->last_msg && 0 == msg_offset && 0 == msg_size) {
      // история пуста
      goto exit;
    }
    err = pid_to_nick(users, sender, nickname);
    if (0 != err) goto exit;

    if (MSG == cmd) {
      wprintw(history_win, "%s: %s\n", nickname, content);
    }

    if (0 != history->edge_msg && msg_offset == history->edge_msg) {
      msg_offset = 0;
    } else {
      msg_offset += msg_size;
    }
  } while (msg_offset != (history->last_msg + msg_size));

exit:
  return err;
}
