#ifndef _SYS_WAIT_H
#define _SYS_WAIT_H

#include <unistd.h>

struct rusage;

pid_t wait4(pid_t pid, int *status, int options, struct rusage *rusage);
pid_t waitpid(pid_t pid, int *status, int options);

#define WIFEXITED(status) (((status) & 0x7f) == 0)
#define WEXITSTATUS(status) (((status) >> 8) & 0xff)

#endif /* _SYS_WAIT_H */
