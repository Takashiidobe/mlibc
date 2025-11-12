#include "mlibc/start.h"

extern int main(int argc, char **argv, char **envp);

char **environ;

int __mlibc_start_main(int argc, char **argv, char **envp) {
    environ = envp;
    return main(argc, argv, envp);
}
