#include <unistd.h>

/* Confirms getpid() returns a positive identifier. */
int main(void) {
    pid_t pid = getpid();
    return pid > 0 ? 0 : 1;
}
