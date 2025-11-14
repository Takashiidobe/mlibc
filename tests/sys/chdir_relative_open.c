#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

/* Validates chdir() affects relative path resolution for file creation. */
int main(void) {
    static const char dir[] = "/tmp/mlibc-chdir-test";
    static const char file[] = "child";
    int fd;

    rmdir(dir);
    if (mkdir(dir, 0700) != 0) {
        return 1;
    }
    if (chdir(dir) != 0) {
        rmdir(dir);
        return 2;
    }

    fd = creat(file, 0600);
    if (fd < 0) {
        chdir("/");
        rmdir(dir);
        return 3;
    }
    close(fd);
    if (unlink(file) != 0) {
        chdir("/");
        rmdir(dir);
        return 4;
    }

    if (chdir("/") != 0) {
        rmdir(dir);
        return 5;
    }
    if (rmdir(dir) != 0) {
        return 6;
    }

    return 0;
}
