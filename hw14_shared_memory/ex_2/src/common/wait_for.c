#include <time.h>

#include "shm_chat.h"

int wait_for(sem_t *sem4_id, long timeout_ns) {
  errno = 0;
  int err = 0;

  if (0 < timeout_ns) {
    struct timespec ts;
    err = clock_gettime(CLOCK_REALTIME, &ts);
    if (-1 == err) {
      perror("clock_gettime");
      goto exit;
    }
    ts.tv_nsec += timeout_ns;
    if (ts.tv_nsec >= 1000000000) {
      ts.tv_sec += ts.tv_nsec / 1000000000;
      ts.tv_nsec = ts.tv_nsec % 1000000000;
    }
    errno = 0;
    while (-1 == (err = sem_timedwait(sem4_id, &ts)) && EINTR == errno) {
      continue;  // возобновляем ожидание, если было прервано сигналом
    }
    if (-1 == err) {
      if (ETIMEDOUT == errno) {
        err = -2;
      } else {
        perror("wait_for > sem_timedwait");
        fprintf(stderr, "timeout_ns = %ld\n", timeout_ns);
      }
    }
  } else {
    err = sem_wait(sem4_id);
    if (-1 == err) {
      perror("sem_wait");
    }
  }

exit:
  return err;
}
