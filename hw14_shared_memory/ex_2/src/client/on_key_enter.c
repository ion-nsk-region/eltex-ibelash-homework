#include "client.h"

void on_key_enter(struct chat_msg *input, sem_t *input_updated,
                  sem_t *input_read, WINDOW *input_window,
                  struct chat_msg *input_buf) {
  if (0 < input_buf->msg_size) {
    int err;
    err = send_msg(input, input_buf, input_updated, input_read);
    if (0 != err) {
      fprintf(stderr, "Ошибка send_msg: %d\n", err);
    }

    wmove(input_window, 1, 0);
    wclrtobot(input_window);
    input_buf->msg_size = sizeof(struct chat_msg);
    input_buf->content[0] = '\0';
  }
}
