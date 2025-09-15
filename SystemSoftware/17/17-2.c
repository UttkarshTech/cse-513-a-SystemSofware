/*
============================================================================
Name : 17-2.c
Author : Uttkarsh Ranjan
Description : Write a program to simulate online ticket reservation. Implement write lock
Write a program to open a file, store a ticket number and exit. Write a separate program, to
open the file, implement write lock, read the ticket number, increment the number and print
the new ticket number then close the file.
Date: 4th Sep, 2025.
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>

void apply_write_lock(int fd) {
    struct flock fl;
    fl.l_type = F_WRLCK;
    fl.l_whence = SEEK_SET;
    fl.l_start = 0;
    fl.l_len = 0;

    if (fcntl(fd, F_SETLKW, &fl) == -1) {
        perror("Lock failed");
        close(fd);
        exit(1);
    }
}

void release_lock(int fd) {
    struct flock fl;
    fl.l_type = F_UNLCK;
    fl.l_whence = SEEK_SET;
    fl.l_start = 0;
    fl.l_len = 0;

    if (fcntl(fd, F_SETLK, &fl) == -1) {
        perror("Unlock failed");
    }
}

int main() {
    const char *file_path = "17.txt";
    int fd = open(file_path, O_RDWR);
    if (fd < 0) {
        perror("Open failed");
        exit(1);
    }

    apply_write_lock(fd);

    int ticket;
    if (read(fd, &ticket, sizeof(ticket)) != sizeof(ticket)) {
        perror("Read failed");
        release_lock(fd);
        close(fd);
        exit(1);
    }

    ticket++;
    printf("Reserved ticket number: %d\n", ticket);

    if (lseek(fd, 0, SEEK_SET) == (off_t)-1) {
        perror("Seek failed");
        release_lock(fd);
        close(fd);
        exit(1);
    }

    if (write(fd, &ticket, sizeof(ticket)) != sizeof(ticket)) {
        perror("Write failed");
    }

    release_lock(fd);
    close(fd);
    return 0;
}
