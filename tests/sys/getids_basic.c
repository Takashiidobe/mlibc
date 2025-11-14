#include <sys/types.h>
#include <unistd.h>

/* Ensures basic identity queries return plausible values. */
int main(void) {
    pid_t ppid = getppid();
    uid_t uid = getuid();
    gid_t gid = getgid();

    if (ppid <= 0) {
        return 1;
    }
    if (uid == (uid_t)-1) {
        return 2;
    }
    if (gid == (gid_t)-1) {
        return 3;
    }

    return 0;
}
