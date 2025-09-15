/*
============================================================================
Name : 1.c
Author : Uttkarsh Ranjan
Description : Create the following types of a files using (i) shell command (ii) system call
                        a. soft link (symlink system call)
                        b. hard link (link system call)
                        c. FIFO (mkfifo Library Function or mknod system call)
Date: 4th Sep, 2025.
============================================================================
*/


#define _XOPEN_SOURCE 700

#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>


void createSoftlink(const char *source, const char *dest) {
    if (symlink(source, dest) != 0) {
        perror("Failed to create soft link\n");
        exit(EXIT_FAILURE);
    }
    printf("SoftLink successfully created: '%s' -> '%s'\n", dest, source);
}

void createHardLink(const char *source, const char *dest){
    if (link(source, dest) != 0) {
        perror("Failed to create hard link\n");
        exit(EXIT_FAILURE);
    }
    printf("HardLink successfully created: '%s' -> '%s'\n", dest, source);
}

void createFIFO() {
    if (mkfifo("1fifo1", 0666) != 0) {
        perror("Failed to create FIFO\n");
        exit(EXIT_FAILURE);
    }
    printf("FIFO file '1fifo1' successfully created\n");
}

void mknodFIFO() {
    if (mknod("1fifo2", S_IFIFO | 0666, 0) != 0) {
        perror("Failed to create FIFO via mknod\n");
        exit(EXIT_FAILURE);
    }
    printf("FIFO file '1fifo2' successfully created with mknod\n");
}

int main() {
    const char *source = "1.txt";
    const char *sftLinkName = "Soft1.txt";
    const char *hrdLinkName = "Hard1.txt";

    createSoftlink(source, sftLinkName);
    createHardLink(source, hrdLinkName);
    createFIFO();
    mknodFIFO();


    return 0;
}
 /*
 ============================================================================
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/1$ gcc 1.c
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/1$ ls -l
total 24
-rw-rw-r-- 1 uttkarsh-ranjan uttkarsh-ranjan  1355 Sep  4 16:05 1.c
-rwxrwxr-x 1 uttkarsh-ranjan uttkarsh-ranjan 16384 Sep  4 16:05 a.out
-rw-rw-r-- 5 uttkarsh-ranjan uttkarsh-ranjan    44 Sep  4 09:51 1.txt
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/1$ ./a.out
SoftLink successfully created: 'Soft1.txt' -> '1.txt'
HardLink successfully created: 'Hard1.txt' -> '1.txt'
FIFO file '1fifo1' successfully created
FIFO file '1fifo2' successfully created with mknod
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/1$ ls -l
total 28
-rw-rw-r-- 1 uttkarsh-ranjan uttkarsh-ranjan  1355 Sep  4 16:05 1.c
-rwxrwxr-x 1 uttkarsh-ranjan uttkarsh-ranjan 16384 Sep  4 16:05 a.out
-rw-rw-r-- 6 uttkarsh-ranjan uttkarsh-ranjan    44 Sep  4 09:51 Hard1.txt
prw-rw-r-- 1 uttkarsh-ranjan uttkarsh-ranjan     0 Sep  4 16:05 1fifo1
prw-rw-r-- 1 uttkarsh-ranjan uttkarsh-ranjan     0 Sep  4 16:05 1fifo2
lrwxrwxrwx 1 uttkarsh-ranjan uttkarsh-ranjan    10 Sep  4 16:05 Soft1.txt -> 1.txt
-rw-rw-r-- 6 uttkarsh-ranjan uttkarsh-ranjan    44 Sep  4 09:51 1.txt
============================================================================
*/