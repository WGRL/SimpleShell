#include "../include/exec.h"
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
  return 0;
}

int exec_program(command comm) {
  int uuid = fork();
  if (uuid < 0) {
    perror("couldnt fork\n");
    return 1;
  }

  char **argv = malloc((comm.args_num + 2) * sizeof(char *));
  argv[0] = comm.comm;

  for (int i = 0; i < comm.args_num; i++)
    argv[i + 1] = comm.args[i];
  argv[comm.args_num + 1] = NULL;

  if (!argv) {
    perror("malloc");
    return -1;
  }

  if (uuid == 0) {
    execvp(comm.comm, argv);
    perror("execvp error\n"); // tu dochodzimy tylko przy błędzie
    _exit(127);
  }
  free(argv);
  int status;
  if (waitpid(uuid, &status, 0) < 0) {
    perror("waitpid");
    return -1;
  }
  return 0;
}

int command_switch(command comm, variable vars[MAX_VARS], bool *is_running) {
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
    exec_program(comm);
  }

  return 0;
}

int execute(command comm[COMM_PER_LINE], variable vars[MAX_VARS],
            bool *is_running) {
  int i = 0;
  int fd[2];
  bool pipe_open = false;

  while (comm[i].comm[0] != '\0') {

    if (comm[i].pipe) {
      if (pipe(fd) < 0) {
        perror("pipe init error\n");
        exit(1);
      }

      dup2(fd[1], STDOUT_FILENO);
      close(fd[0]);
      close(fd[1]);
      pipe_open = true;
    }
    command_switch(comm[i], vars, is_running);
    if (pipe_open && !comm[i].pipe) {
      dup2(1, STDOUT_FILENO);
    }

    i++;
  }
  return 0;
}
