/*
============================================================================
Name : 21.c
Author : Uttkarsh Ranjan
Description : Write a program, call fork and print the parent and child process id.
Date: 5th Sep, 2025.
============================================================================
*/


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


/*
============================================================================
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/21$ gcc 21.c
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/21$ ./a.out
Parent Process: PID = 9831, Child PID = 9832
Child Process: PID = 9832, Parent PID = 9831
============================================================================
*/
