#include "client.h"

void on_key_backspace(WINDOW *input_win, struct chat_msg *input_buf) {
  if (0 < input_buf->msg_size - sizeof(struct chat_msg)) {
    *((char *)input_buf + input_buf->msg_size - 1) = '\0';
    --(input_buf->msg_size);

    int y, x;
    getyx(input_win, y, x);
    if (0 < x) {
      mvwdelch(input_win, y, x - 1);
    } else if (1 < y) {
      int max_x = getmaxx(input_win);
      mvwdelch(input_win, y - 1, max_x - 1);
    }
  }
}
