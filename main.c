#include "include/exec.h"
#include "include/macros.h"
#include "include/parser.h"
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

bool is_running = 1;
variable vars[MAX_VARS];

int init_dir() {
  memset(vars, 0, sizeof(vars));
  return 0;
}

void get_short_dir(char dir[PATH_LEN]) {
  char dir_cpy[PATH_LEN];
  getcwd(dir_cpy, PATH_LEN);
  char *dir_sep = "/";
  char *tok = strtok(dir_cpy, dir_sep);
  char dir_short[PATH_LEN];
  while (tok != 0) {
    strcpy(dir_short, tok);
    tok = strtok(0, dir_sep);
  }

  strcpy(dir, dir_short);
}

int main(void) {
  char input[INPUT_SIZE];
  char dir_short[PATH_LEN];

  command comm[COMM_PER_LINE];

  init_dir();

  size_t input_len;
  while (is_running) {
    get_short_dir(dir_short);
    printf("%s> ", dir_short);
    fgets(input, sizeof(input), stdin);

    input_len = strlen(input);
    if (input_len >= 1)
      input[input_len - 1] = '\0';

    parse(input, comm);
    execute(comm, vars, &is_running);
  }
  return 0;
}
