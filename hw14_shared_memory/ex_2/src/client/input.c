#include <wctype.h>

#include "client.h"

void *input(void *arg) {
  int ch = 0;
  struct input_args args = *(struct input_args *)arg;
  free(arg);

  struct ui ui;
  ui.history = args.history_window;
  ui.users_list = args.users_list_window;
  ui.msg_input = args.input_window;

  size_t max_msg_size =
      ((size_t)sysconf(_SC_PAGESIZE) - sizeof(struct chat_history)) /
      3;  // Самое большое сообщение это треть страницы памяти. Почему? Просто
          // мне так захотелось.

  struct chat_msg *input_buf = malloc(max_msg_size);
  if (NULL == input_buf) {
    perror("malloc");
    return (void *)-1;
  }
  pid_t my_pid = getpid();
  input_buf->sender = my_pid;
  input_buf->cmd = MSG;
  input_buf->msg_size = sizeof(struct chat_msg);
  *((char *)input_buf + input_buf->msg_size) = '\0';

  pthread_cleanup_push(cleanup_buffer, input_buf);

  while (!(EOF == ch || '\x1B' == ch)) {
    // while (EOF != (ch = wgetch(args.input_window))) {  // TODO перейти
    // на wgetch, чтобы забирать управляющие клавиши, включая KEY_RESIZE.
    // Однако, с wgetch была какая-то проблема, которую я нигде не описал.
    ch = wgetch(args.input_window);
    fprintf(stderr, "%c", ch);
    switch (ch) {
      case KEY_ENTER:
      case '\r':
      case '\n':
        on_key_enter(args.msg, args.input_updated, args.input_read,
                     args.input_window, input_buf);
        break;
      case KEY_RESIZE:  // не работает без wgetch
        handle_resize(ui);
        break;
      case KEY_BACKSPACE:
      case '\b':
      case '\x7F':  // DEL более известный как Backspace на современных
                    // клавиатурах и терминалах
        on_key_backspace(args.input_window, input_buf);
        break;
      case '\x1b':  // Esc
        // выходим из цикла
        break;
      default:
        if (iswprint(ch) && input_buf->msg_size < (max_msg_size - 1)) {
          waddch(args.input_window, ch);
          // Дополняем буфер сообщения для отправки
          *((char *)input_buf + input_buf->msg_size) = ch;
          ++(input_buf->msg_size);
        }
    }  // switch (ch)
    wnoutrefresh(args.input_window);
    doupdate();
  }  // while (EOF != (ch = getchar()))

  pthread_cleanup_pop(1);

  fprintf(stderr, "DEBUG: поток input выходит.\n");
  send_exit_msg(args.msg, args.input_updated, args.input_read, my_pid);


  return (void *)0;
}
