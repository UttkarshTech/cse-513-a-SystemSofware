/*
============================================================================
Name : 8.c
Author : Uttkarsh Ranjan
Description : Write a program to open a file in read only mode, read line by line and display each line as it is read.
Close the file when end of file is reached.
Date: 4th Sep, 2025.
============================================================================
*/

#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>

#define SIZE 1024

void showFile(int fd) {
    char buf[SIZE], line[SIZE];
    ssize_t n;
    int idx = 0;
    while ((n = read(fd, buf, SIZE)) > 0) {
        for (int j = 0; j < n; j++) {
            line[idx++] = buf[j];
            if (buf[j] == '\n') {
                write(STDOUT_FILENO, line, idx);
                idx = 0;
            }
        }
    }
    if (idx > 0) write(STDOUT_FILENO, line, idx);
    if (n < 0) {
        perror("Read error");
        close(fd);
        exit(1);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }
    int f = open(argv[1], O_RDONLY);
    if (f < 0) {
        perror("Open error");
        return 1;
    }
    showFile(f);
    close(f);
    return 0;
}

/*
============================================================================
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/8$ gcc 8.c
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/8$ cat 8.txt
Hello World!
I am Uttkarh Ranjan.
I am learning System Software!
Bye Bye!
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/8$ ./a.out 8.txt
Hello World!
I am Uttkarh Ranjan.
I am learning System Software!
Bye Bye!
============================================================================
*/