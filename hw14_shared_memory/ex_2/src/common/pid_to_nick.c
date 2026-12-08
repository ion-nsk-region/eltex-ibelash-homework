#include "shm_chat.h"

int pid_to_nick(struct user *users, pid_t pid, char *nickname) {
  int err = 0;
  if (NULL == users || NULL == nickname) {
    err = -1;
    return err;
  }

  if (1 == pid) {  // server
    snprintf(nickname, 7, "server");
  } else {  // ищем по списку
    struct user *user = users;
    while (!(pid == user->pid || 0 == user->pid)) {
      ++user;
    }
    if (pid == user->pid) {
      snprintf(nickname, strlen(user->nickname) + 1, "%s", user->nickname);
    }
  }

  if ('\0' == nickname[0]) {  // отключился, битые данные
    int nickname_length = snprintf(NULL, 0, "[%d]Not found", pid) + 1;
    snprintf(nickname, nickname_length, "[%d]Not found", pid);

    fprintf(stderr,
            "Не найден ник пользователя %d.\n"
            "Пользователь уже отключился?!\n",
            pid);
  }

  return err;
}
