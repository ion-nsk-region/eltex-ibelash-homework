#include "client.h"

int join_chat(struct chat_msg *input_shm, sem_t *input_updated,
              sem_t *input_read) {
  int err = 0;
  size_t nickname_length = 0;
  struct chat_msg *msg = malloc(sizeof(struct chat_msg) + MAX_NICKNAME_LENGTH);
  if (NULL == msg) {
    perror("join_chat > malloc");
    return -1;
  }

  err = nickname_prompt(msg->content, &nickname_length);
  if (0 == err) {  // подключаемся к чату
    msg->sender = getpid();
    msg->cmd = JOIN;
    // TODO округлять размер до кратного 8, чтобы не снижало производительность
    msg->msg_size =
        sizeof(struct chat_msg) + nickname_length + 1;  // +1 для конца строки
    err = send_msg(input_shm, msg, input_updated, input_read);
    free(msg);
  }

  return err;
}
