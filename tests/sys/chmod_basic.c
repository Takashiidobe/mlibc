#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

/* Ensures chmod() updates on-disk permissions as expected. */
int main(void) {
    static const char path[] = "/tmp/mlibc-chmod-test";
    struct stat sb;

    unlink(path);
    if (creat(path, 0600) < 0) {
        return 1;
    }
    if (chmod(path, 0644) != 0) {
        unlink(path);
        return 2;
    }
    if (stat(path, &sb) != 0) {
        unlink(path);
        return 3;
    }
    if ((sb.st_mode & 0777) != 0644) {
        unlink(path);
        return 4;
    }
    if (unlink(path) != 0) {
        return 5;
    }
    return 0;
}
