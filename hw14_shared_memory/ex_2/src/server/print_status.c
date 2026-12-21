#include "server.h"

void print_status(int n_users, sem_t *data_updated, sem_t *count_reads,
                  sem_t *next_turn, sem_t *input_updated, sem_t *input_read) {
  printf("\033[4A\r\033[J"); // возвращаемся на 4 строки
  printf("Users %d\n", n_users);
  int data_updated_val, count_reads_val, next_turn_val, input_updated_val,
      input_read_val;
  sem_getvalue(data_updated, &data_updated_val);
  sem_getvalue(count_reads, &count_reads_val);
  sem_getvalue(next_turn, &next_turn_val);
  sem_getvalue(input_updated, &input_updated_val);
  sem_getvalue(input_read, &input_read_val);
  printf("data_updated %d, count_reads %d, next_turn %d,\n", data_updated_val,
         count_reads_val, next_turn_val);
  printf("input_updated %d, input_read %d\n", input_updated_val,
         input_read_val);
  printf("Введите 'q' для завершения работы.\n");
}
