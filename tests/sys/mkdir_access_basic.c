#include <sys/stat.h>
#include <unistd.h>

/* Validates mkdir creates a directory and access() reflects its presence. */
int main(void) {
    static const char path[] = "/tmp/mlibc-mkdir-test";

    if (mkdir(path, 0755) != 0) {
        return 1;
    }
    if (access(path, F_OK) != 0) {
        rmdir(path);
        return 2;
    }

    struct stat sb;
    if (stat(path, &sb) != 0 || !S_ISDIR(sb.st_mode)) {
        rmdir(path);
        return 3;
    }

    if (rmdir(path) != 0) {
        return 4;
    }
    if (access(path, F_OK) == 0) {
        return 5;
    }

    return 0;
}
