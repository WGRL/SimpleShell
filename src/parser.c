#include "../include/parser.h"

void print_commands(command *comm, int size) {
  for (int i = 0; i <= size; i++) {
    printf("command : %s\n", comm[i].comm);
    for (int j = 0; j < comm[i].args_num; j++) {
      printf("arg : %s\n", comm[i].args[j]);
    }
    printf("in file : %s\n", comm[i].in_file);
    printf("out file : %s\n", comm[i].out_file);
    printf("pipe in : %d\n", comm[i].pipe_in);
    printf("pipe out : %d", comm[i].pipe_out);
  }
  printf("\n");
}

int parse(char input[INPUT_SIZE], command comm[COMM_PER_LINE]) {
  int comm_idx = 0;

  bool command_flag = 1;

  memset(comm, 0, sizeof(command) * COMM_PER_LINE);

  char *space = " ";
  char *token = strtok(input, space);
  char *token2;
  bool piping = false;

  while (token != NULL) {
    if (command_flag == 1) {
      command_flag = 0;
      if (piping)
        comm[comm_idx].pipe_in = true;
      snprintf(comm[comm_idx].comm, sizeof(comm[comm_idx].comm), "%s", token);
    } else if (token[0] == '<') {
      token = strtok(0, space);
      if (token == NULL) {
        printf("cant find file after <\n");
        return 1;
      }

      snprintf(comm[comm_idx].in_file, sizeof(comm[comm_idx].in_file), "%s",
               token);
    } else if (token[0] == '>') {
      token = strtok(0, space);
      if (token == NULL) {
        printf("cant find file after >\n");
        return 1;
      }
      snprintf(comm[comm_idx].out_file, sizeof(comm[comm_idx].out_file), "%s",
               token);
    } else if (token[0] == '|') {
      comm[comm_idx].pipe_out = true;
      piping = true;
      comm_idx++;
      comm[comm_idx].args_num = 0;
      command_flag = 1;
    } else {
      snprintf(comm[comm_idx].args[comm[comm_idx].args_num],
               sizeof(comm[comm_idx].args[comm[comm_idx].args_num]), "%s",
               token);
      comm[comm_idx].args_num++;
    }

    token = strtok(0, space);
  }

  // print_commands(comm, comm_idx);

  return 0;
}
