#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int main(int argc, char *argv[]) {
    int p1[2], p2[2];
    pipe(p1);
    pipe(p2);
    if (fork() == 0) {
        close(p1[1]);
        close(p2[0]);
        int pid = getpid();
        char c;
        read(p1[0], &c, 1);
        printf("%d: received ping\n", pid);
        write(p2[1], (void*)'e', 1);
    } else {
        close(p1[0]);
        close(p2[1]);
        int pid = getpid();
        write(p1[1], (void*)'h', 1);
        char c;
        read(p2[0], &c, 1);
        printf("%d: received pong\n", pid);
    }
    exit(0);
}