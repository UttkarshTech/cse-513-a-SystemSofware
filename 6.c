/*
============================================================================
Name : 6.c
Author : Uttkarsh Ranjan
Description : Write a program to take input from STDIN and display on STDOUT. Use only read/write system calls.
Date: 4th Sep, 2025.
============================================================================
*/

#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>

#define BUFFER_SIZE 1024

int main() {
    char buff[BUFFER_SIZE];
    ssize_t bytes;

    while ((bytes = read(STDIN_FILENO, buff, BUFFER_SIZE)) > 0) {
        if (write(STDOUT_FILENO, buff, bytes) != bytes) {
            perror("Error writing to STDOUT");
            exit(EXIT_FAILURE);
        }
    }
    if (bytes < 0) {
        perror("Error reading from STDIN");
        exit(EXIT_FAILURE);
    }
    return 0;
}


/*
============================================================================
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/6$ gcc 6.c
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/6$ ./a.out
Hello my name is UTTKARSH RANJAN
Hello my name is UTTKARSH RANJAN
This was printed to the screen
This was printed to the screen
These are from STDIN and STDOUT
These are from STDIN and STDOUT
============================================================================
*/