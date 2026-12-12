#include "client.h"

void update_users_list(struct user *users, WINDOW *users_list) {
  if (NULL == users) {
    fprintf(stderr, "Ошибка: Не удалось загрузить список пользователей.\n");
    return;
  }

  int users_list_width, users_list_height;
  getmaxyx(users_list, users_list_height, users_list_width);
  wmove(users_list, 0, 0);
  wclrtobot(users_list);
  mvwvline(users_list, 0, 0, ACS_VLINE, users_list_height);

  struct user *user = users;
  fprintf(stderr, "DEBUG: Считываем список пользователей:\n");

  while (0 != user->pid && MAX_CHAT_USERS >= user - users) {
    int pid_length = snprintf(NULL, 0, "%d ", user->pid);
    mvwprintw(users_list, user - users, 1, "%d %.*s", user->pid,
              users_list_width - pid_length, user->nickname);
    fprintf(stderr, "%d %s\n", user->pid, user->nickname);
    user++;
  }
}
