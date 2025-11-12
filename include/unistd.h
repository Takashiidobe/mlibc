#ifndef _UNISTD_H
#define _UNISTD_H

#include <stddef.h>

typedef long ssize_t;
typedef int pid_t;

int pipe(int fds[2]);
int dup2(int oldfd, int newfd);
int close(int fd);
ssize_t read(int fd, void *buf, size_t count);
ssize_t write(int fd, const void *buf, size_t count);
pid_t fork(void);

#endif /* _UNISTD_H */
