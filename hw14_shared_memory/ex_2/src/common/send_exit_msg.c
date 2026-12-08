#include "common.h"

int send_exit_msg(struct chat_msg *input_shm, sem_t *input_updated,
                  sem_t *input_read, pid_t sender_pid) {
  int err = 0;
  struct chat_msg *msg = malloc(sizeof(struct chat_msg) + 1);
  if (NULL == msg) {
    perror("send_exit_msg > malloc");
    return -1;
  }

  msg->sender = sender_pid;
  msg->cmd = QUIT;
  msg->content[0] = '\0';
  // TODO округлять размер до кратного 8, чтобы не снижало производительность
  msg->msg_size = sizeof(struct chat_msg) + 1;

  err = send_msg(input_shm, msg, input_updated, input_read);

  free(msg);

  return err;
}
