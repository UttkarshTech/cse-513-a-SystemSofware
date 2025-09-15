#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>

void show_process_state(pid_t child_pid) {
    printf("Parent process (PID=%d) sleeping. Child PID=%d is now a zombie.\n", getpid(), child_pid);
    printf("Use 'ps -l' to check zombie processes.\n");
}

int main() {
    pid_t child_pid = fork();

    if (child_pid < 0) {
        perror("Fork failed");
        exit(EXIT_FAILURE);
    } else if (child_pid == 0) {
        printf("Child process (PID=%d) exiting immediately.\n", getpid());
        exit(0);
    } else {
        show_process_state(child_pid);
        sleep(30);
        printf("Parent process exiting...\n");
    }

    return 0;
}
