#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/param.h"
#define BUFSIZE 2048

int main(int argc, char *argv[]) {
    char *nargv[MAXARG];
    int nargc = argc - 1;
    for (int i = 1; i < argc; i++) {
        nargv[i - 1] = argv[i];
    }
    char input[BUFSIZE + 1];
    int size = 0, len;
    while (size < BUFSIZE && (len = read(0, input + size, BUFSIZE - size))) {
        size += len;
    }
    input[size] = 0;
    if (size) nargv[nargc++] = input;
    for (int i = 0; i < size; i++) {
        if (input[i] == '\n') {
            input[i] = 0;
            nargv[nargc++] = input + i + 1;
        }
    }
    nargv[nargc] = 0;
    if (fork() == 0) {
        exec(nargv[0], nargv);
    } else {
        wait(0);
    }
    exit(0);
}