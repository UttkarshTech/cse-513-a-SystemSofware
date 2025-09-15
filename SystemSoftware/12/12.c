/*
============================================================================
Name : 12.c
Author : Uttkarsh Ranjan
Description : Write a program to find out the opening mode of a file. Use fcntl.
Date: 4th Sep, 2025.
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>

void showFileFlags(const char *path) {
    int fd = open(path, O_RDWR | O_APPEND);
    if (fd < 0) {
        perror("open failed");
        exit(1);
    }

    int fl = fcntl(fd, F_GETFL);
    if (fl < 0) {
        perror("fcntl failed");
        close(fd);
        exit(1);
    }

    int mode = fl & O_ACCMODE;
    printf("File '%s' opened in mode: ", path);
    switch (mode) {
        case O_RDONLY: printf("read-only"); break;
        case O_WRONLY: printf("write-only"); break;
        case O_RDWR:   printf("read-write"); break;
        default:       printf("unknown"); break;
    }

    if (fl & O_APPEND) printf(" - append");
    if (fl & O_NONBLOCK) printf(" - non-blocking");
    if (fl & O_SYNC) printf(" - synchronous writes");
    printf("\n");

    close(fd);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }

    showFileFlags(argv[1]);
    return 0;
}

/*
============================================================================
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/12$ gcc 12.c
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/12$ ./a.out 12.txt
File '12.txt' opened in mode: read-write - append
============================================================================
*/
