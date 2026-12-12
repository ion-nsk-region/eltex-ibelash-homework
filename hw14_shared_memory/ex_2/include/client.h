#ifndef CLIENT_H
#define CLIENT_H

#include "client_ui.h"
#include "common.h"
#include "shm_chat.h"

struct input_args {
   struct chat_msg *msg; ///< разделяемая память для отправки сообщений на сервер
   sem_t *input_updated; ///< уведомление серверу о новом сообщении
   sem_t *input_read;    ///< уведомление от сервера о готовности принимать данные
   WINDOW *input_window; ///< поле ввода сообщения в интерфейсе клиента
   WINDOW *history_window; ///< окно истории в интерфейсе клиента
   WINDOW *users_list_window; ///< список пользователей в интерфейсе клиента
};

void client_cleanup(struct chat_msg **msg, sem_t **input_updated,
                   sem_t **input_read, struct user **users,
                   struct chat_history **history, sem_t **data_updated,
                   sem_t **count_reads, sem_t **next_turn, const struct ui *ui);
int close_input_thread(pthread_t input_tid);
int init_client(struct chat_msg **msg, sem_t **input_updated,
                sem_t **input_read, struct user **users,
                struct chat_history **history, sem_t **data_updated,
                sem_t **count_reads, sem_t **next_turn, struct ui *ui);
int join_chat(struct chat_msg *input, sem_t *input_updated, sem_t *input_read);
void *input(void *arg);
int nickname_prompt(char *nickname, size_t *nickname_length);
void on_key_backspace(WINDOW *input, struct chat_msg *input_buf);
void on_key_enter(struct chat_msg *input, sem_t *input_updated,
                  sem_t *input_read, WINDOW *input_window, struct chat_msg *input_buf);
void read_msg(struct chat_history *history, size_t msg_offset, size_t *msg_size, pid_t *sender, enum chat_command *cmd, char **content);
int run(struct user *users, struct chat_history *history, sem_t *data_updated, sem_t *count_reads, sem_t *next_turn, struct ui *ui);
int spawn_input_thread(struct chat_msg *msg, sem_t *input_updated, sem_t *input_read, WINDOW *input_window, pthread_t *input_tid);
void update_users_list(struct user *users, WINDOW *users_list);

#endif // CLIENT_H
