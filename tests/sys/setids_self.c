#include <sys/types.h>
#include <unistd.h>

/* Confirms setuid/setgid accept setting identities to the current values. */
int main(void) {
    uid_t uid = getuid();
    gid_t gid = getgid();

    if (setuid(uid) != 0) {
        return 1;
    }
    if (setgid(gid) != 0) {
        return 2;
    }

    return 0;
}
