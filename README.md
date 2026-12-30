Simple Linux shell that executes basic shell commands and programs.

# Built-in commands
The shell recognizes `cd`, `pwd`, `set NAME VALUE`, `get NAME` and `exit`.

# Supported syntax
piping with ` | `; 
eg : `printf "ddsa" | cat` will get the input from printf and execute `cat "ddsa"`.

changing file descriptors with ` < ` and ` > `; 
eg : `printf "x" > test.txt` will save printf output in test.txt file (creates file if doesn't exit).
eg2 : `cat test.txt` will get the input from test.txt.

`< >` both override `|`.
