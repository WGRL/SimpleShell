#ifndef TYPES_H
#define TYPES_H

#include "macros.h"
#include <stdbool.h>

typedef struct {
  char comm[50];
  char args[10][50];
  int args_num;
  char in_file[50];
  char out_file[50];
  bool pipe_in;
  bool pipe_out;
} command;

typedef struct {
  char *name;
  char *value;
} variable;

typedef struct {
  command comm[COMM_PER_LINE];
  variable vars[MAX_VARS];
  bool *is_running;
} exec_params;

#endif
