#include <stdio.h>
#include <sys/resource.h>
#include <unistd.h>

void show_process_priority(pid_t pid) {
    int prio = getpriority(PRIO_PROCESS, pid);
    printf("Process %d priority (nice value): %d\n", pid, prio);
}

int main() {
    pid_t current_pid = getpid();
    show_process_priority(current_pid);

    printf("Modify priority using shell:\n");
    printf("  nice -n 5 ./your_program       # lower priority\n");
    printf("  sudo nice -n -5 ./your_program # higher priority (requires root)\n");

    return 0;
}
