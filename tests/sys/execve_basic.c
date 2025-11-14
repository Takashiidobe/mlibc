#include <string.h>
#include <unistd.h>

/* Verifies execve can re-run the same binary with new arguments. */
int main(int argc, char *argv[]) {
    if (argc == 2 && strcmp(argv[1], "child") == 0) {
        return 0;
    }

    char *child_argv[] = {argv[0], "child", NULL};
    char *child_env[] = {NULL};

    if (execve(argv[0], child_argv, child_env) != 0) {
        return 1;
    }

    return 1;
}
