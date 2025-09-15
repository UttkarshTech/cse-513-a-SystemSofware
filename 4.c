/*
============================================================================
Name : 4.c
Author : Uttkarsh Ranjan
Description : Write a program to open an existing file with read write mode. Try O_EXCL flag also.
Date: 4th Sep, 2025.
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>

void openFileReadWrite(const char *fileName) {
    int fd = open(fileName, O_RDWR);
    if (fd == -1) {
        perror("Failed to open file in read-write mode");
        exit(EXIT_FAILURE);
    }
    printf("Opened file in read-write mode (O_RDWR)\n");
    close(fd);
}

void createFileExclusive(const char *fileName) {
    int fd = open(fileName, O_RDWR | O_CREAT | O_EXCL, 0666);
    if (fd == -1) {
        perror("Failed to create file exclusively");
    } else {
        printf("File created O_CREAT | O_EXCL\n");
        close(fd);
    }
}

int main() {
    const char *myFile = "4.txt";
    const char *myFile2 = "4_2.txt";

    openFileReadWrite(myFile);
    createFileExclusive(myFile2);

    return 0;
}


/*
============================================================================
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/4$ gcc 4.c
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/4$ touch 4.txt
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/4$ echo "HANDS ON LIST QUESTION 4!" > 4.txt

uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/4$ ./a.out
Opened file in read-write mode (O_RDWR)
File created O_CREAT | O_EXCL

uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/4$ ls
a.out  4_2.txt  4.txt  4.c
============================================================================
*/
