#include "client.h"

int join_chat(struct chat_msg *input, sem_t *input_updated, sem_t *input_read) {
  int err = 0;
  size_t nickname_length = 0;
  struct chat_msg msg;
  msg.sender = getpid();
  msg.cmd = JOIN;

  err = nickname_prompt(msg.content, &nickname_length);
  if (0 == err) {  // подключаемся к чату
    // TODO округлять размер до кратного 8, чтобы не снижало производительность
    msg.msg_size = sizeof(struct chat_msg) + nickname_length;
    err = send_msg(input, &msg, input_updated, input_read);
  }

  return err;
}
