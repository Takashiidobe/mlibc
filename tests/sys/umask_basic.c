#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

/* Verifies umask() reports the previous mask and affects subsequent creations. */
int main(void) {
    static const char path1[] = "/tmp/mlibc-umask-one";
    static const char path2[] = "/tmp/mlibc-umask-two";
    struct stat sb;
    mode_t original = umask(0);

    if (original == (mode_t)-1) {
        return 1;
    }

    unlink(path1);
    unlink(path2);

    if (creat(path1, 0777) < 0) {
        umask(original);
        return 2;
    }
    if (stat(path1, &sb) != 0) {
        umask(original);
        unlink(path1);
        return 3;
    }
    if ((sb.st_mode & 0777) != 0777) {
        umask(original);
        unlink(path1);
        return 4;
    }
    unlink(path1);

    if (umask(0022) == (mode_t)-1) {
        umask(original);
        return 5;
    }
    if (creat(path2, 0777) < 0) {
        umask(original);
        return 6;
    }
    if (stat(path2, &sb) != 0) {
        umask(original);
        unlink(path2);
        return 7;
    }
    if ((sb.st_mode & 0777) != 0755) {
        umask(original);
        unlink(path2);
        return 8;
    }
    unlink(path2);

    if (umask(original) == (mode_t)-1) {
        return 9;
    }

    return 0;
}
