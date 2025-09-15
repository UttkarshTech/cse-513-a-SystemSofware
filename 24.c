/*
============================================================================
Name : 24.c
Author : Uttkarsh Ranjan
Description : Write a program to create an orphan process.
Date: 5th Sep, 2025.
============================================================================
*/


#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>

void show_child_state(pid_t child_pid, const char *msg) {
    printf("Child process (PID=%d): %s. Current parent PID=%d\n", getpid(), msg, getppid());
}

int main() {
    pid_t child_pid = fork();

    if (child_pid < 0) {
        perror("Fork failed");
        exit(EXIT_FAILURE);
    } else if (child_pid == 0) {
        show_child_state(child_pid, "started");
        sleep(30);
        show_child_state(child_pid, "now has new parent (orphaned)");
        exit(0);
    } else {
        printf("Parent process (PID=%d) exiting. Child PID=%d will become orphan.\n", getpid(), child_pid);
        exit(0);
    }

    return 0;
}

/*
============================================================================
---TERMINAL 1---
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/24$ ./a.out
Parent process (PID=10660) exiting. Child PID=10661 will become orphan.
Child process (PID=10661): started. Current parent PID=10660

---TERMINAL 2---
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/23$ ps -o pid,ppid,stat,cmd -p 10661
    PID    PPID STAT CMD
  10661    1766 S    ./a.out
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/23$ ps -p 1766 -o pid,comm
    PID COMMAND
   1766 systemd

---TEMRINAL 1---
Child process (PID=10661): now has new parent (orphaned). Current parent PID=1766
============================================================================
*/
