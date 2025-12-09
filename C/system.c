#include <stdio.h>
#include <unistd.h>
#include <sched.h>
int main() {
    pid_t pid;

    pid = fork();

    if (pid == 0) {
        printf("I love OS\n");
    }

    printf("I love OS\n");

    return 0;
}
