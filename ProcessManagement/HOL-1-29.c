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
    printf("Priority set to %d\n", new_param.sched_priority);

    return 0;
}
