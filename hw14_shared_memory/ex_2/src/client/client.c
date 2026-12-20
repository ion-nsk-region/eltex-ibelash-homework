#include "client.h"

int main(void) {
  int err = 0;
  struct user *users = NULL;
  struct chat_history *history = NULL;
  struct chat_msg *input_msg = NULL;
  sem_t *data_updated = NULL, *count_reads = NULL, *next_turn = NULL,
        *input_updated = NULL, *input_read = NULL;
  struct ui ui = {NULL, NULL, NULL};
  pthread_t input_tid = pthread_self();

  err = init_client(&input_msg, &input_updated, &input_read, &users, &history,
                    &data_updated, &count_reads, &next_turn, &ui);
  if (0 != err) goto exit;

  err = spawn_input_thread(input_msg, input_updated, input_read, ui.msg_input,
                           &input_tid);
  if (0 != err) goto client_cleanup;

  err = run(users, history, data_updated, count_reads, next_turn, &ui);
  if (0 != err) {
    fprintf(
        stderr,
        "Ошибка основного цикла. См. подробности в предыдущих сообщениях.\n");
  }

  err = close_input_thread(input_tid);
  if (0 != err) {
    fprintf(stderr,
            "Ошибка при закрытии потока обработки ввода. См. подробности в "
            "предыдущих сообщениях.\n");
  }

client_cleanup:
  client_cleanup(&input_msg, &input_updated, &input_read, &users, &history,
                 &data_updated, &count_reads, &next_turn, &ui);

exit:
  return err;
}
