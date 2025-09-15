/*
============================================================================
Name : 23.c
Author : Uttkarsh Ranjan
Description : Write a program to create a Zombie state of the running program.
Date: 5th Sep, 2025.
============================================================================
*/


#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>

int main() {
    pid_t child_pid = fork();

    if (child_pid < 0) {
        perror("Fork failed");
        exit(EXIT_FAILURE);
    } else if (child_pid == 0) {
        printf("Child process (PID=%d) exiting immediately.\n", getpid());
        exit(0);
    } else {
        printf("Parent process (PID=%d) sleeping. Child PID=%d is now a zombie.\n", getpid(), child_pid);
        sleep(30);
        printf("Parent process exiting...\n");
    }

    return 0;
}

/*
============================================================================
---TEMRINAL 1---
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/23$ gcc 23.c
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/23$ ./a.out
Parent process (PID=10173) sleeping. Child PID=10174 is now a zombie.
Child process (PID=10174) exiting immediately.

---TERMINAL 2---
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/23$ ps -elf | grep Z
F S UID          PID    PPID  C PRI  NI ADDR SZ WCHAN  STIME TTY          TIME CMD
1 Z uttkars+   10174   10173  0  80   0 -     0 -      16:23 pts/2    00:00:00 [a.out] <defunct>
0 S uttkars+   10176   10066  0  80   0 -  4453 pipe_r 16:23 pts/3    00:00:00 grep --color=auto Z

---TEMRINAL 1---
Parent process exiting...
============================================================================
*/
