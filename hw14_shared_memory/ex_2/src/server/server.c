#include "server.h"

int main(void) {
  int err = 0;
  pthread_t server_queue_handler_tid;
  void *input_shm_addr = NULL;

  // пишем ошибки в файл
  char log_name[25] = "";
  sprintf(log_name, "server%d_error.log", getpid());
  printf("INFO: ошибки будут записаны в %s\n", log_name);
  errno = 0;
  if (NULL == freopen(log_name, "w", stderr)) {
    perror("freopen");
  }

  // создаём поток для обработки сообщений от клиентов
  err = pthread_create(&server_queue_handler_tid, NULL, server_queue_handler,
                       &input_shm_addr);
  if (0 != err) {
    fprintf(stderr,
            "Ошибка: не удалось создать поток для обработки входящих сообщений "
            "от клиентов:\n%s\n",
            strerror(err));
  }

  if (0 == err) {
    // завершаем работу при нажатии "q"
    printf("Введите 'q' для завершения работы.\n");
    wait_for_quit();

    // отправляем сообщение потоку о выходе
    server_queue_handler_exit(input_shm_addr);

    void *status;
    err = pthread_join(server_queue_handler_tid, &status);
    if (0 == err) {
      int exit_code = (int)(intptr_t)status;
      if (0 != exit_code) {
        printf(
            "Поток обработки входящих сообщений от клиентов завершился со "
            "статусом %d\n",
            exit_code);
      }
    } else {
      fprintf(stderr, "pthread_join: %s\n", strerror(err));
    }
  }

  return err;
}
