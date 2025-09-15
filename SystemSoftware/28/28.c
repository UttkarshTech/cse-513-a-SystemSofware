/*
============================================================================
Name : 28.c
Author : Uttkarsh Ranjan
Description : Write a program to get maximum and minimum real time priority.
Date: 5th Sep, 2025.
============================================================================
*/

#include <stdio.h>
#include <sched.h>

void print_policy_limits(int policy, const char *name) {
    int max_prio = sched_get_priority_max(policy);
    int min_prio = sched_get_priority_min(policy);
    printf("%s: Max priority = %d, Min priority = %d\n", name, max_prio, min_prio);
}

int main() {
    print_policy_limits(SCHED_FIFO, "SCHED_FIFO");
    print_policy_limits(SCHED_RR, "SCHED_RR");
    return 0;
}

/*
============================================================================
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/28$ gcc 28.c
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/28$ ./a.out
SCHED_FIFO: Max priority = 99, Min priority = 1
SCHED_RR: Max priority = 99, Min priority = 1
============================================================================
*/