#ifndef _UNISTD_H
#define _UNISTD_H

#include <stddef.h>
#include <sys/types.h>

int pipe(int fds[2]);
int dup(int oldfd);
int dup2(int oldfd, int newfd);
int close(int fd);
ssize_t read(int fd, void *buf, size_t count);
ssize_t write(int fd, const void *buf, size_t count);
pid_t fork(void);
int kill(pid_t pid, int sig);
int unlink(const char *pathname);
int link(const char *oldpath, const char *newpath);
int symlink(const char *target, const char *linkpath);
ssize_t readlink(const char *restrict path, char *restrict buf, size_t bufsiz);
int rename(const char *oldpath, const char *newpath);
int rmdir(const char *pathname);
int chdir(const char *path);
char *getcwd(char *buf, size_t size);
int access(const char *pathname, int mode);
int chmod(const char *pathname, mode_t mode);
pid_t getpid(void);
pid_t getppid(void);
uid_t getuid(void);
gid_t getgid(void);
int setuid(uid_t uid);
int setgid(gid_t gid);
mode_t umask(mode_t mask);
pid_t waitpid(pid_t pid, int *status, int options);
int execve(const char *pathname, char *const argv[], char *const envp[]);
off_t lseek(int fd, off_t offset, int whence);
int truncate(const char *path, off_t length);
int ftruncate(int fd, off_t length);
unsigned int sleep(unsigned int seconds);
int usleep(useconds_t usec);

#define SEEK_SET 0
#define SEEK_CUR 1
#define SEEK_END 2

#define R_OK 4
#define W_OK 2
#define X_OK 1
#define F_OK 0

#endif /* _UNISTD_H */
