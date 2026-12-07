#include "client.h"

int nickname_prompt(char *nickname, size_t *nickname_length) {
  char input_buffer[BUFSIZ] = {};
  int err = 0;
  int n_attempts = 0;

  *nickname_length = 0;

  while (3 > n_attempts && !(MAX_NICKNAME_LENGTH > *nickname_length &&
                             MIN_NICKNAME_LENGTH <= *nickname_length)) {
    err = 0;
    *nickname_length = 0;
    printf(
        "Пожалуйста, введите свой никнейм (от %d до %d "
        "символов): ",
        MIN_NICKNAME_LENGTH, (MAX_NICKNAME_LENGTH - 1));
    if (NULL == fgets(input_buffer, sizeof(input_buffer), stdin)) {
      fprintf(stderr, "Ошибка при чтении данных.");
      err = -1;
    }
    if (0 == err && '\n' == *input_buffer) {
      fprintf(stderr,
              "Ошибка: Кажется ничего не введено.\n"
              "Пожалуйста, введите хоть что-нибудь.\n");
      err = -1;
    }

    if (0 == err) {
      char *nick_ptr = input_buffer;
      while ('\n' != *nick_ptr && nick_ptr - input_buffer < BUFSIZ) {
        ++nick_ptr;
      }
      *nick_ptr = '\0';

      *nickname_length = nick_ptr - input_buffer;
      if (MAX_NICKNAME_LENGTH < *nickname_length ||
          MIN_NICKNAME_LENGTH > *nickname_length) {
        fprintf(stderr,
                "Ошибка: длина ника должна быть от %d до %d байт. "
                "Введено байт: %zu.\n",
                MIN_NICKNAME_LENGTH, (MAX_NICKNAME_LENGTH - 1),
                *nickname_length);
        err = -1;
      } else {
        strncpy(nickname, input_buffer, *nickname_length + 1);
      }
    }

    ++n_attempts;
  }  // while

  return err;
}
