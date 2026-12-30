#ifndef SIGNAL_ACTION
#define SIGNAL_ACTION

#include <signal.h>
#include <stdio.h>

extern volatile sig_atomic_t int_flag;

void sig_stop(int sig);
void sig_cont(int sig);
void sig_int(int sig);

#endif
