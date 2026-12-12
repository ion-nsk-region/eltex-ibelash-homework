#ifndef SERVER_H
#define SERVER_H

#include "common.h"
#include "shm_chat.h"

int get_nickname(char *mtext, char *nickname, size_t *nickname_length);
void handle_disconnected_client(pid_t client, struct user *users, int *n_users);
int handle_new_client(struct chat_msg *client_msg, struct user *users,
                      int *n_users);
void history_update(const struct chat_msg *msg, struct chat_history *history);
int init_chat(void **shm_addr, sem_t **sem4_input_updated,
              sem_t **sem4_input_read, struct user **users,
              struct chat_history **history, sem_t **sem4_data_updated,
              sem_t **sem4_count_reads, sem_t **sem4_next_turn);
int notify_about_update(int n_users, sem_t *data_updated, sem_t *count_reads,
                         sem_t *next_turn);
void print_status(int n_users, sem_t *data_updated, sem_t *count_reads,
                  sem_t *next_turn, sem_t *input_updated, sem_t *input_read);
int server_cleanup(void *input_shm_addr, sem_t *input_updated,
                   sem_t *input_read, struct user *users,
                   struct chat_history *history, sem_t *data_updated,
                   sem_t *count_reads, sem_t *next_turn);
void *server_queue_handler(void *input_shm_addr);
int server_queue_handler_exit(void *input_shm_addr);
int user_add(pid_t pid, const char *nickname, size_t nickname_length,
             struct user *users, int *n_users);
void wait_for_quit(void);

#endif  // SERVER_H
