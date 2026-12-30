#include "include/exec.h"
#include "include/macros.h"
#include "include/parser.h"
#include "include/signal_action.h"
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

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

void set_signals() {
  signal(SIGTSTP, sig_stop);
  signal(SIGINT, sig_int);
  signal(SIGCONT, sig_cont);
}

int main(void) {
  set_signals();

  bool is_running = 1;
  variable vars[MAX_VARS];

  char input[INPUT_SIZE];
  char dir_short[PATH_LEN];
  size_t input_len;

  command comm[COMM_PER_LINE];
  memset(vars, 0, sizeof(vars));

  while (is_running) {
    printf("%d", is_running);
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
