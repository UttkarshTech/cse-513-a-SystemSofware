/*
============================================================================
Name : 27d.c
Author : Uttkarsh Ranjan
Description : Write a program to execute ls -Rl by the following system calls
                        a. execl
                        b. execlp
                        c. execle
                        d. execv
                        e. execvp
Date: 5th Sep, 2025.
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main() {
    const char *path = "/bin/ls";
    char *args[] = { "ls", "-Rl", NULL };

    printf("Executing '%s' using execv...\n", args[0]);

    if (execv(path, args) == -1) {
        perror("execv failed");
        exit(EXIT_FAILURE);
    }
    return 0;
}

/*
============================================================================
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/27$ gcc 27d.c
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/27$ ./a.out
Executing 'ls' using execv...
.:
total 36
-rw-rw-r-- 1 uttkarsh-ranjan uttkarsh-ranjan  1568 Sep  5 17:47 27a.c
-rw-rw-r-- 1 uttkarsh-ranjan uttkarsh-ranjan  1559 Sep  5 17:49 27b.c
-rw-rw-r-- 1 uttkarsh-ranjan uttkarsh-ranjan  1691 Sep  5 17:50 27c.c
-rw-rw-r-- 1 uttkarsh-ranjan uttkarsh-ranjan   950 Sep  5 17:49 27d.c
-rw-rw-r-- 1 uttkarsh-ranjan uttkarsh-ranjan   965 Sep  5 17:49 27e.c
-rwxrwxr-x 1 uttkarsh-ranjan uttkarsh-ranjan 16136 Sep  5 17:50 a.out
============================================================================
*/