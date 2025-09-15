/*
============================================================================
Name : 27c.c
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
    const char *cmd = "ls";
    char *env_vars[] = { "PATH=/bin:/usr/bin", NULL };

    printf("Executing '%s' using execle with custom environment...\n", cmd);

    if (execle(path, cmd, "-Rl", (char *)NULL, env_vars) == -1) {
        perror("execle failed");
        exit(EXIT_FAILURE);
    }
    return 0;
}

/*
============================================================================
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/27$ gcc 27c.c
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/27$ ./a.out
Executing 'ls' using execle with custom environment...
.:
total 36
-rw-rw-r-- 1 uttkarsh-ranjan uttkarsh-ranjan  1568 Sep  5 17:47 27a.c
-rw-rw-r-- 1 uttkarsh-ranjan uttkarsh-ranjan  1559 Sep  5 17:49 27b.c
-rw-rw-r-- 1 uttkarsh-ranjan uttkarsh-ranjan  1044 Sep  5 17:49 27c.c
-rw-rw-r-- 1 uttkarsh-ranjan uttkarsh-ranjan   950 Sep  5 17:49 27d.c
-rw-rw-r-- 1 uttkarsh-ranjan uttkarsh-ranjan   965 Sep  5 17:49 27e.c
-rwxrwxr-x 1 uttkarsh-ranjan uttkarsh-ranjan 16136 Sep  5 17:50 a.out
============================================================================
*/