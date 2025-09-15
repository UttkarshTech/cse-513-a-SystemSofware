#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

void create_child(int sleep_time, int exit_code, const char *child_name) {
    pid_t pid = fork();
    if (pid < 0) {
        perror("Fork failed");
        exit(1);
    } else if (pid == 0) {
        printf("%s (PID=%d) started\n", child_name, getpid());
        sleep(sleep_time);
        printf("%s (PID=%d) exiting\n", child_name, getpid());
        exit(exit_code);
    }
}

void wait_for_child(pid_t pid, const char *child_name) {
    int status;
    pid_t wpid = waitpid(pid, &status, 0);
    if (wpid == -1) {
        perror("waitpid failed");
    } else if (WIFEXITED(status)) {
        printf("%s exited with status=%d\n", child_name, WEXITSTATUS(status));
    }
}

int main() {
    pid_t pid1, pid2, pid3;

    pid1 = fork();
    if (pid1 == 0) { create_child(3, 10, "Child 1"); }
    pid2 = fork();
    if (pid2 == 0) { create_child(2, 20, "Child 2"); }
    pid3 = fork();
    if (pid3 == 0) { create_child(1, 30, "Child 3"); }

    if (getpid() == getppid() + 1) {
        printf("Parent (PID=%d) waiting for Child 2 (PID=%d)\n", getpid(), pid2);
        wait_for_child(pid2, "Child 2");
        waitpid(pid1, NULL, 0);
        waitpid(pid3, NULL, 0);
        printf("Parent exiting\n");
    }

    return 0;
}
