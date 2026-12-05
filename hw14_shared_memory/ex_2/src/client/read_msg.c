#include "client.h"

void read_msg(struct chat_history *history, size_t msg_offset, size_t *msg_size,
              pid_t *sender, enum chat_command *cmd, char **content) {
  struct chat_msg *msg =
      (struct chat_msg *)((char *)history->messages + msg_offset);
  *msg_size = msg->msg_size;
  *sender = msg->sender;
  *cmd = msg->cmd;
  *content = msg->content;
  fprintf(stderr, "DEBUG: msg_size %zu, sender %d, cmd %d, content: %s\n",
          *msg_size, *sender, *cmd, *content);
}
