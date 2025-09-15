/*
============================================================================
Name : 14.c
Author : Uttkarsh Ranjan
Description : Write a program to find the type of a file.
                        a. Input should be taken from command line.
                        b. program should be able to identify any type of a file.
Date: 4th Sep, 2025.
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>

void displayFileType(mode_t m) {
    if (S_ISREG(m))         printf("Regular file\n");
    else if (S_ISDIR(m))    printf("Directory\n");
    else if (S_ISCHR(m))    printf("Character device\n");
    else if (S_ISBLK(m))    printf("Block device\n");
    else if (S_ISFIFO(m))   printf("FIFO/Named pipe\n");
    else if (S_ISLNK(m))    printf("Symbolic link\n");
    else if (S_ISSOCK(m))   printf("Socket\n");
    else                     printf("Unknown file type\n");
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <path>\n", argv[0]);
        return 1;
    }

    struct stat info;
    if (lstat(argv[1], &info) < 0) {
        perror("lstat failed");
        return 1;
    }

    printf("File '%s' type: ", argv[1]);
    displayFileType(info.st_mode);

    return 0;
}

/*
============================================================================
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/14$ gcc 14.c

uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/14$ ./a.out 14.txt
File '14.txt' type: Regular file
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/14$ ./a.out /etc/passwd
File '/etc/passwd' type: Regular file
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/14$ ./a.out /etc
File '/etc' type: Directory
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/14$ ./a.out ../HOL-1-1/softlink.txt
File '../HOL-1-1/softlink.txt' type: Symbolic link
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/14$ ./a.out ../HOL-1-1/hardlink.txt
File '../HOL-1-1/hardlink.txt' type: Regular file
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/14$ ./a.out ../HOL-1-1/myfifo
File '../HOL-1-1/myfifo' type: FIFO/Named pipe
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/14$ ./a.out /dev/sda
File '/dev/sda' type: Block device
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/14$ ./a.out /dev/tty
File '/dev/tty' type: Character device
============================================================================
*/
