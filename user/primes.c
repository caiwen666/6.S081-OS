#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

void child(int fd) {
    int flag = -1, n, flag2 = 0, p[2];
    while(read(fd, &n, 4)) {
        if (flag == -1) {
            printf("prime %d\n", n);
            flag = n;
        } else {
            if (n % flag) {
                if (flag2 == 0) {
                    pipe(p);
                    if (fork() == 0) {
                        close(fd);
                        close(p[1]);
                        child(p[0]);
                        exit(0);
                    } else {
                        close(p[0]);
                    }
                    flag2 = 1;
                }
                write(p[1], &n, 4);
            }
        }
    }
    if (flag2) {
        close(p[1]);
    }
    // 子进程结束之后，其孙子进程会由 init 进程接管，因此不能指望着只靠父进程回收所有进程
    while(wait(0) != -1);
}

int main() {
    int p[2];
    pipe(p);
    if (fork() == 0) {
        close(p[1]);
        child(p[0]);
    } else {
        close(p[0]);
        printf("prime 2\n");
        for (int i = 3; i <= 35; i+=2) {
            write(p[1], &i, 4);
        }
        close(p[1]);
        while (wait(0) != -1);
    }
    exit(0);
}