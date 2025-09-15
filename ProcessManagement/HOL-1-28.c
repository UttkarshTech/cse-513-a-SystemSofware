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
