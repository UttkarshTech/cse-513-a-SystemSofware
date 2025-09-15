/*
============================================================================
Name : 9.c
Author : Uttkarsh Ranjan
Description : Write a program to print the following information about a given file.
                        a. inode
                        b. number of hard links
                        c. uid
                        d. gid
                        e. size
                        f. block size
                        g. number of blocks
                        h. time of last access
                        i. time of last modification
                        j. time of last change
Date: 4th Sep, 2025.
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>
#include <time.h>

void displayInfo(const char *path) {
    struct stat info;
    if (stat(path, &info) < 0) {
        perror("stat failed");
        exit(1);
    }

    printf("File: %s\n", path);
    printf("a. Inode number: %ld\n", (long) info.st_ino);
    printf("b. Number of hard links: %ld\n", (long) info.st_nlink);
    printf("c. User ID (UID): %d\n", info.st_uid);
    printf("d. Group ID (GID): %d\n", info.st_gid);
    printf("e. File size: %ld bytes\n", (long) info.st_size);
    printf("f. Block size: %ld bytes\n", (long) info.st_blksize);
    printf("g. Number of blocks: %ld\n", (long) info.st_blocks);
    printf("h. Last access:       %s", ctime(&info.st_atime));
    printf("i. Last modification: %s", ctime(&info.st_mtime));
    printf("j. Last status change:%s", ctime(&info.st_ctime));
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }
    displayInfo(argv[1]);
    return 0;
}

/*
============================================================================
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/9$ gcc 9.c
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/9$ ./a.out 9.txt
File: 9.txt
a. Inode number: 9968786
b. Number of hard links: 1
c. User ID (UID): 1000
d. Group ID (GID): 1000
e. File size: 74 bytes
f. Block size: 4096 bytes
g. Number of blocks: 8
h. Last access:       Thu Sep  4 11:08:55 2025
i. Last modification: Thu Sep  4 11:08:55 2025
j. Last status change:Thu Sep  4 11:08:55 2025
============================================================================
*/
