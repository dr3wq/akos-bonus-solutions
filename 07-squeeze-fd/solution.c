#define _POSIX_C_SOURCE 200809L
#include <errno.h>
#include <unistd.h>
#include <stdio.h>

int main(void) {
    char buf[1024];
    ssize_t n;
    int flag = 0;
    while ((n = read(STDIN_FILENO, buf, 1024)) > 0) {
        int i = 0;
        for (int j = 0; j < n; j++) {
            if (buf[j] == ' ' && flag) {
                continue;
            }
            flag = (buf[i] == ' ');
            buf[i++] = buf[j];
        }
        write(STDOUT_FILENO, buf, n);
    }
}
