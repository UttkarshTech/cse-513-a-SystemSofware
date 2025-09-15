#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>

void print_process_info(pid_t child_pid) {
    if (child_pid == 0) {
        printf("Child Process: PID = %d, Parent PID = %d\n", getpid(), getppid());
    } else {
        printf("Parent Process: PID = %d, Child PID = %d\n", getpid(), child_pid);
    }
}

int main() {
    pid_t pid = fork();

    if (pid < 0) {
        perror("Fork failed");
        return 1;
    }

    print_process_info(pid);
    return 0;
}
