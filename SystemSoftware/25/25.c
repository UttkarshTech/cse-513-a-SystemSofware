/*
============================================================================
Name : 25.c
Author : Uttkarsh Ranjan
Description : Write a program to create three child processes. The parent should wait for a particular child (use
waitpid system call).
Date: 5th Sep, 2025.
============================================================================
*/


#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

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
    pid_t par, pid1, pid2, pid3;
    par = getpid();
    pid1 = fork();
    if (pid1 < 0) {
        perror("Fork Failed");
        exit(1);
    } else if (pid1 == 0) {
        printf("%s (PID=%d) started\n", "Child 1", getpid());
        sleep(3);
        printf("%s (PID=%d) exiting\n", "Child 1", getpid());
        exit(0);
    }
    pid2 = fork();
    if (pid2 < 0) {
        perror("Fork Failed");
        exit(1);
    } else if (pid2 == 0) {
        printf("%s (PID=%d) started\n", "Child 2", getpid());
        sleep(3);
        printf("%s (PID=%d) exiting\n", "Child 2", getpid());
        exit(0);
    }
    pid3 = fork();
    if (pid3 < 0) {
        perror("Fork Failed");
        exit(1);
    } else if (pid3 == 0) {
        printf("%s (PID=%d) started\n", "Child 3", getpid());
        sleep(3);
        printf("%s (PID=%d) exiting\n", "Child 3", getpid());
        exit(0);
    }

    if (getpid() == par) {
        printf("Parent (PID=%d) waiting for Child 2 (PID=%d)\n", getpid(), pid2);
        wait_for_child(pid2, "Child 2");
        waitpid(pid1, NULL, 0);
        waitpid(pid3, NULL, 0);
        printf("Parent exiting\n");
    }

    return 0;
}

/*
============================================================================
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/25$ gcc 25.c
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/25$ ./a.out
Child 1 (PID=11770) started
Child 2 (PID=11771) started
Parent (PID=11769) waiting for Child 2 (PID=11771)
Child 3 (PID=11772) started
Child 1 (PID=11770) exiting
Child 2 (PID=11771) exiting
Child 3 (PID=11772) exiting
Child 2 exited with status=0
Parent exiting
============================================================================
*/
