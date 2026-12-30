#include "../include/signal_action.h"

volatile sig_atomic_t int_flag;

void sig_stop(int sig) {}
void sig_cont(int sig) {}
void sig_int(int sig) {
  if (int_flag)
    printf("\ntype 'exit' to terminate the shell\n");
  int_flag = 1;
}
