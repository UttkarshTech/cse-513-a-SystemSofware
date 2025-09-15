/*
============================================================================
Name : 7.c
Author : Uttkarsh Ranjan
Description : Write a program to copy file1 into file2 ($cp file1 file2).
Date: 4th Sep, 2025.
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>

#define CHUNK 4096

void copyContent(int src, int dest) {
    char temp[CHUNK];
    ssize_t r, w;
    while ((r = read(src, temp, CHUNK)) > 0) {
        w = write(dest, temp, r);
        if (w != r) {
            perror("Write failed");
            close(src);
            close(dest);
            exit(1);
        }
    }
    if (r < 0) {
        perror("Read failed");
        close(src);
        close(dest);
        exit(1);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <input> <output>\n", argv[0]);
        return 1;
    }

    int fdIn = open(argv[1], O_RDONLY);
    if (fdIn < 0) {
        perror("Open input failed");
        return 1;
    }

    int fdOut = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fdOut < 0) {
        perror("Open output failed");
        close(fdIn);
        return 1;
    }

    copyContent(fdIn, fdOut);

    close(fdIn);
    close(fdOut);
    return 0;
}


/*
============================================================================
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/7$ gcc 7.c
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/7$ touch 7_1.txt 7_2.txt
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/7$ echo "Hands On List Question 7!" > 7_1.txt
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/7$ ./a.out 7_1.txt 7_2.txt
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/7$ cat 7_2.txt
Hands On List Question 7!
============================================================================
*/