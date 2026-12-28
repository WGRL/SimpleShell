#ifndef PARSER_H
#define PARSER_H

#include "macros.h"
#include "types.h"
#include <fcntl.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

void print_commands(command *comm, int size);

int parse(char input[INPUT_SIZE], command comm[COMM_PER_LINE]);

#endif
