/*
============================================================================
Name : 3.c
Author : Uttkarsh Ranjan
Description : Write a program to create a file and print the file descriptor value. Use creat ( ) system call
Date: 4th Sep, 2025.
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>

void createFile(const char *fileName) {
    int fd = creat(fileName, 0666);
    if (fd == -1) {
        perror("Error creating file");
        exit(EXIT_FAILURE);
    }
    printf("File created, FD: %d\n", fd);
    close(fd);
}

int main() {
    const char *newFile = "3.txt";
    createFile(newFile);

    return 0;
}

/*
============================================================================
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/3$ gcc 3.c
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/3$ ./a.out
File created, FD: 3

uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/3$ ls -l
total 20
-rwxrwxr-x 1 uttkarsh-ranjan uttkarsh-ranjan 16168 Sep  4 10:37 a.out
-rw-rw-r-- 1 uttkarsh-ranjan uttkarsh-ranjan   629 Sep  4 10:38 3.c
-rw-rw-r-- 1 uttkarsh-ranjan uttkarsh-ranjan     0 Sep  4 10:37 3.txt
============================================================================
*/
