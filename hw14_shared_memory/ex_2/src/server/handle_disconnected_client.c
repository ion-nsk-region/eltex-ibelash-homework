#include "server.h"

void handle_disconnected_client(pid_t client, struct user *users,
                                int *n_users) {
  struct user *user = users;
  while (user - users < (*n_users - 1) && user->pid != client) {
    ++user;
  }

  if (user->pid != client) {
    fprintf(stderr, "Предупреждение: пользователь с pid %d не найден.\n",
            client);
  } else {
    //    fprintf(stderr, "DEBUG: клиент %s покидает чат.\n", user->nickname);
    struct user *last_user = users + *n_users - 1;
    if (user->pid == last_user->pid) {
      user->pid = 0;
      user->nickname[0] = '\0';
    } else {  // заменяем искомого на последнего пользователя
      user->pid = last_user->pid;
      size_t nickname_len = strlen(last_user->nickname) + 1;
      strncpy(user->nickname, last_user->nickname, nickname_len);
      last_user->pid = 0;
      last_user->nickname[0] = '\0';
    }

    --(*n_users);
  }
}
