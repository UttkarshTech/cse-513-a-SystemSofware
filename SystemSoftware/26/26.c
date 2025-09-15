/*
============================================================================
Name : 26.c
Author : Uttkarsh Ranjan
Description : Write a program to execute an executable program.
                        a. use some executable program
                        b. pass some input to an executable program. (for example execute an executable of $./a.out name)
Date: 5th Sep, 2025.
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

void run_program(const char *prog, const char *arg) {
    char *args[] = {(char *)prog, (char *)arg, NULL};
    printf("Executing '%s' with argument '%s'\n", prog, arg);

    if (execv(prog, args) == -1) {
        perror("Execution failed");
        exit(EXIT_FAILURE);
    }
}

int main() {
    const char *program_path = "./26_aux.out";
    const char *argument = "Uttkarsh";

    run_program(program_path, argument);

    printf("This line will not print if execv succeeds.\n");
    return 0;
}

/*
============================================================================
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/26$ gcc 26_aux.c -o 26_aux.out
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/26$ gcc 26.c
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/26$ ./a.out
Executing './26_aux.out' with argument 'Uttkarsh'
Hello World! I am Uttkarsh.
============================================================================
*/