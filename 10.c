/*
============================================================================
Name : 10.c
Author : Uttkarsh Ranjan
Description : Write a program to open a file with read write mode, write 10 bytes, move the file pointer by 10
bytes (use lseek) and write again 10 bytes.
                        a. check the return value of lseek
                        b. open the file with od and check the empty spaces in between the data.
Date: 4th Sep, 2025.
============================================================================
*/

#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>

void writeWithOffset(int fd, const char *data, size_t size, off_t offset, int whence) {
    if (lseek(fd, offset, whence) == (off_t)-1) {
        perror("Seek failed");
        close(fd);
        exit(1);
    }
    if (write(fd, data, size) != (ssize_t)size) {
        perror("Write failed");
        close(fd);
        exit(1);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }

    int fd = open(argv[1], O_RDWR | O_CREAT | O_TRUNC, 0644);
    if (fd < 0) {
        perror("Open failed");
        return 1;
    }

    char blockA[] = "AAAAAAAAAA";
    char blockB[] = "BBBBBBBBBB";

    writeWithOffset(fd, blockA, 10, 0, SEEK_SET);
    off_t currentPos = lseek(fd, 10, SEEK_CUR);
    if (currentPos == (off_t)-1) {
        perror("Seek failed");
        close(fd);
        exit(1);
    }
    printf("File pointer after lseek: %ld\n", (long)currentPos);

    writeWithOffset(fd, blockB, 10, 0, SEEK_CUR);

    close(fd);
    return 0;
}


/*
============================================================================
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/10$ ls -l
total 20
-rwxrwxr-x 1 uttkarsh-ranjan uttkarsh-ranjan 16376 Sep  4 11:12 a.out
-rw-rw-r-- 1 uttkarsh-ranjan uttkarsh-ranjan  1113 Sep  3 18:18 10.c
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/10$ gcc 10.c
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/10$ ./a.out 10.txt
File pointer after lseek: 20
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/10$ ls -l 10.txt
-rw-r--r-- 1 uttkarsh-ranjan uttkarsh-ranjan 30 Sep  4 11:14 10.txt
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/10$ od -c 10.txt
0000000   A   A   A   A   A   A   A   A   A   A  \0  \0  \0  \0  \0  \0
0000020  \0  \0  \0  \0   B   B   B   B   B   B   B   B   B   B
0000036
============================================================================
*/