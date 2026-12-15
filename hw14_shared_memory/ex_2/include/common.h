#ifndef COMMON_H
#define COMMON_H

#include "shm_chat.h"

void *attach_shm_segment(const char *shm_name, size_t shm_size, int shm_flags);
void cleanup_buffer(void *arg);
int close_semaphore(sem_t *sem4_id);
void destroy_semaphore(sem_t *sem4_id, const char *sem4_name);
void destroy_shm_segment(const char *shm_name);
void detach_shm_segment(void *shm_addr, size_t shm_size);
size_t get_msg_size(struct chat_history *history, size_t msg_offset);
int is_message(struct chat_history *history, size_t msg_offset);
int pid_to_nick(struct user *users, pid_t pid, char *nickname);
int send_exit_msg(struct chat_msg *input_shm, sem_t *input_updated,
                  sem_t *input_read, pid_t sender_pid);
int send_msg(struct chat_msg *shm_addr, const struct chat_msg *msg, sem_t *sem4_input_updated, sem_t *sem4_input_read);
int wait_for(sem_t *sem4_id, long timeout_ns);

#endif // COMMON_H
