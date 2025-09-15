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
        sleep(10);
        show_child_state(child_pid, "now has new parent (orphaned)");
        exit(0);
    } else {
        printf("Parent process (PID=%d) exiting. Child PID=%d will become orphan.\n", getpid(), child_pid);
        exit(0);
    }

    return 0;
}
