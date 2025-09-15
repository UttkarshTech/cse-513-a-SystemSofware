/*
============================================================================
Name : 27a.c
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
    const char *name = "ls";

    printf("Executing ls using execl...\n");

    if (execl(path, name, "-Rl", (char *)NULL) == -1) {
        perror("execl failed");
        exit(EXIT_FAILURE);
    }
    return 0;
}

/*
============================================================================
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/27$ gcc 27a.c
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/27$ ./a.out
Executing ls using execl...
.:
total 36
-rw-rw-r-- 1 uttkarsh-ranjan uttkarsh-ranjan   948 Sep  5 17:46 27a.c
-rw-rw-r-- 1 uttkarsh-ranjan uttkarsh-ranjan   983 Sep  5 18:01 27b.c
-rw-rw-r-- 1 uttkarsh-ranjan uttkarsh-ranjan  1095 Sep  5 18:01 27c.c
-rw-rw-r-- 1 uttkarsh-ranjan uttkarsh-ranjan   995 Sep  5 18:01 27d.c
-rw-rw-r-- 1 uttkarsh-ranjan uttkarsh-ranjan  1012 Sep  5 18:01 27e.c
-rwxrwxr-x 1 uttkarsh-ranjan uttkarsh-ranjan 16088 Sep  5 17:46 a.out
============================================================================
*/