#ifndef MLIBC_START_H
#define MLIBC_START_H

extern char **environ;

int __mlibc_start_main(int argc, char **argv, char **envp);

#endif /* MLIBC_START_H */
