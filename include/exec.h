#ifndef EXEC_H
#define EXEC_H

#include "macros.h"
#include "signal_action.h"
#include "types.h"
#include <fcntl.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>

int exec_cd(char *path);
int exec_pwd();
int exec_set(variable var, variable vars[MAX_VARS]);
int exec_get(char *name, variable vars[MAX_VARS]);
int exec_exit(bool *is_running);
int exec_program(command comm, int fd[2]);

int execute(command comm[COMM_PER_LINE], variable vars[MAX_VARS],
            bool *is_running);

#endif
