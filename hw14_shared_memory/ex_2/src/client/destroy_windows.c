#include "client_ui.h"

void destroy_windows(struct ui ui) {
  if (ERR == cleanup_window(ui.history) ||
      ERR == cleanup_window(ui.users_list) ||
      ERR == cleanup_window(ui.msg_input)) {
    fprintf(stderr,
            "Ошибка: не удалось освободить память "
            "выделенную для окон.\n"
            "Рекомендуется перезапустить терминал.\n");
  }

  if (NULL != stdscr && ERR == endwin()) {
    fprintf(stderr,
            "Ошибка: не удалось вернуть настройки терминала "
            "в исходное состояние.\n"
            "Рекомендуется перезапустить терминал.\n");
  }
  exit_curses(0);
}
