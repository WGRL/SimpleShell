#include "../include/exec.h"
#include <errno.h>
#include <stdlib.h>
#include <unistd.h>

int exec_cd(char *path) {
  if (path == NULL || path[0] == '\0') {
    chdir(getenv("HOME"));
  } else {
    int err = chdir(path);
    if (err)
      printf("not such directory : %s\n", path);
  }
  return 0;
}
int exec_pwd() {
  char cwd[PATH_LEN];
  printf("%s\n", getcwd(cwd, PATH_LEN));
  return 0;
}
int exec_set(variable var, variable vars[MAX_VARS]) {
  for (int i = 0; i < MAX_VARS; i++) {
    if (vars[i].name == NULL || strcmp(vars[i].name, var.name) == 0) {
      vars[i] = var;
      return 0;
    }
  }
  printf("not enough space for a new variable\n");
  return 1;
}
int exec_get(char *name, variable vars[MAX_VARS]) {
  if (name == NULL) {
    perror("no name provided\n");
    return 1;
  }
  for (int i = 0; i < MAX_VARS; i++) {
    if (strcmp(name, vars[i].name) == 0) {
      printf("%s\n", vars[i].value);
      return 0;
    }
  }
  printf("no such variable\n");
  return 1;
}
int exec_exit(bool *is_running) {
  *is_running = false;
  exit(0);
  return 0;
}

int exec_program(command comm, int fd[2]) {
  // free by terminating process
  char **argv = malloc((comm.args_num + 2) * sizeof(char *));
  if (!argv) {
    perror("malloc");
    return -1;
  }

  argv[0] = comm.comm;
  for (int i = 0; i < comm.args_num; i++)
    argv[i + 1] = comm.args[i];
  argv[comm.args_num + 1] = NULL;

  execvp(comm.comm, argv);
  perror("execvp errorn");
  _exit(127);

  return 0;
}

void set_descriptors(command comm, int fd[2]) {
  if (comm.pipe_in) {
    dup2(fd[FD_IN], STDIN_FILENO);
  }
  if (comm.pipe_out) {
    dup2(fd[FD_OUT], STDOUT_FILENO);
  }
  close(fd[0]);
  close(fd[1]);

  // file in/out overrides the pipe
  if (strcmp(comm.in_file, "")) {
    int fid = open(comm.in_file, O_RDONLY);
    dup2(fid, STDIN_FILENO);
    close(fid);
  }

  if (strcmp(comm.out_file, "")) {
    int fid = open(comm.out_file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    dup2(fid, STDOUT_FILENO);
    close(fid);
  }
}

int command_switch(command comm, variable vars[MAX_VARS], bool *is_running,
                   int fd[2]) {

  set_descriptors(comm, fd);

  if (strcmp(comm.comm, "cd") == 0) {
    exec_cd(comm.args[0]);
  } else if (strcmp(comm.comm, "pwd") == 0) {
    exec_pwd();
  } else if (strcmp(comm.comm, "set") == 0) {
    variable v = {strdup(comm.args[0]), strdup(comm.args[1])};
    exec_set(v, vars);
  } else if (strcmp(comm.comm, "get") == 0) {
    exec_get(comm.args[0], vars);
  } else if (strcmp(comm.comm, "exit") == 0) {
    exec_exit(is_running);
  } else {
    exec_program(comm, fd);
  }

  return 0;
}

void process_wait() {
  int status;
  pid_t done;
  while (wait(NULL) > 0) {
    if (int_flag) {
      int_flag = 0;
      break;
    }
  };
}

int execute(command comm[COMM_PER_LINE], variable vars[MAX_VARS],
            bool *is_running) {
  int i = 0;
  int fd[2];

  if (pipe(fd)) {
    perror("pipe err");
    return 1;
  }

  while (strcmp(comm[i].comm, "") != 0 && i < COMM_PER_LINE) {
    int pid = fork();
    if (pid < 0) {
      perror("couldnt fork");
      return 1;
    }
    if (pid == 0)
      command_switch(comm[i], vars, is_running, fd);
    i++;
  }

  close(fd[0]);
  close(fd[1]);

  process_wait();

  return 0;
}
