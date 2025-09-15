/*
============================================================================
Name : 29.c
Author : Uttkarsh Ranjan
Description : Write a program to get scheduling policy and modify the scheduling policy (SCHED_FIFO,
SCHED_RR).
Date: 5th Sep, 2025.
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <sched.h>
#include <unistd.h>

void display_policy(int policy) {
    switch (policy) {
        case SCHED_OTHER: printf("SCHED_OTHER\n"); break;
        case SCHED_FIFO:  printf("SCHED_FIFO\n"); break;
        case SCHED_RR:    printf("SCHED_RR\n"); break;
        default:          printf("UNKNOWN\n"); break;
    }
}

int main() {
    pid_t current_pid = getpid();

    int current_policy = sched_getscheduler(current_pid);
    if (current_policy == -1) {
        perror("sched_getscheduler failed");
        exit(EXIT_FAILURE);
    }

    printf("Current scheduling policy: ");
    display_policy(current_policy);

    struct sched_param new_param;
    new_param.sched_priority = sched_get_priority_max(SCHED_FIFO);

    if (sched_setscheduler(current_pid, SCHED_FIFO, &new_param) == -1) {
        perror("sched_setscheduler failed");
        printf("Try running as root to set real-time policies.\n");
        exit(EXIT_FAILURE);
    }

    printf("Scheduling policy changed to: ");
    display_policy(sched_getscheduler(current_pid));

    return 0;
}

/*
============================================================================
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/29$ gcc 29.c
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/29$ ./a.out
Current scheduling policy: SCHED_OTHER
sched_setscheduler failed: Operation not permitted
Try running as root to set real-time policies.
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/29$ sudo ./a.out
[sudo] password for uttkarsh-ranjan: 
Current scheduling policy: SCHED_OTHER
Scheduling policy changed to: SCHED_FIFO
============================================================================
*/