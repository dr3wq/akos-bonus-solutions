#define _POSIX_C_SOURCE 200809L
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>
#include <stdio.h>

int main(int argc, char **argv) {
    if (argc != 2) {
        return 67;
    }
    int fd = open(argv[1], O_RDONLY);
    if (fd == -1) {
        return 1;
    }
    struct stat st;
    if (fstat(fd, &st) == -1) {
        close(fd);
        return 1;
    }
    size_t size = st.st_size;
    if (size == 0) {
        printf("0 0\n");
        close(fd);
        return 0;
    }
    char *map = mmap(NULL, size, PROT_READ, MAP_PRIVATE, fd, 0);
    if (map == MAP_FAILED) {
        close(fd);
        return 1;
    }
    close(fd);
    size_t len = 0;
    size_t mxlen = 0;
    size_t n = 1;
    size_t maxn = 1;
    for (size_t i = 0; i < size; i++) {
        if (map[i] == '\n') {
            if (len > mxlen) {
                mxlen = len;
                maxn = n;
            }
            len = 0;
            n++;
        } else {
            len++;
        }
    }
    if (len > mxlen) {
        mxlen = len;
        maxn = n;
    }
    printf("%zu %zu\n", mxlen, maxn);
    munmap(map, size);
    return 0;
}
