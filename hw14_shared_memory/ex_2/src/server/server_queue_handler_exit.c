#include <stddef.h>

#include "server.h"

int server_queue_handler_exit(void *input_shm_addr) {
  int err = 0;

  errno = 0;
  sem_t *sem4_input_updated = sem_open(SEM4_INPUT_UPDATED, 0);
  if (SEM_FAILED == sem4_input_updated) {
    perror("sem_open");
    err = -1;
  }

  errno = 0;
  sem_t *sem4_input_read = sem_open(SEM4_INPUT_READ, 0);
  if (SEM_FAILED == sem4_input_read) {
    perror("sem_open");
    err = -1;
  }

  if (0 == err) {
    err = send_exit_msg(input_shm_addr, sem4_input_updated, sem4_input_read, 1);
    if (0 != err) {
      printf(
          "Ошибка: не удалось отправить сообщение потоку о выходе. "
          "См. подробности в stderr.\n");
    }
  }

  return err;
}
