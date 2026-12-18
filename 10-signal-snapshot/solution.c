#define _POSIX_C_SOURCE 200809L
#include <signal.h>
#include <sys/signalfd.h>
#include <unistd.h>
#include <stdio.h>

int main(void) {
    sigset_t msk;
    sigemptyset(&msk);
    sigaddset(&msk, SIGUSR1);
    sigaddset(&msk, SIGTERM);
    sigprocmask(SIG_BLOCK, &msk, NULL);
    int fd = signalfd(-1, &msk, 0);
    if (fd == -1) {
        return 1;
    }
    printf("%d\n", getpid());
    fflush(stdout);
    struct signalfd_siginfo info;
    int cnt = 0;
    while (1) {
        if (read(fd, &info, sizeof(info)) != sizeof(info)) {
            close(fd);
            return 1;
        }
        if (info.ssi_signo == SIGUSR1) {
            cnt++;
            printf("%d\n", cnt);
            fflush(stdout);
        } else if (info.ssi_signo == SIGTERM) {
            break;
        }
    }
    close(fd);
    return 0;
}
