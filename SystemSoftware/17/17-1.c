/*
============================================================================
Name : 17-1.c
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
#include <fcntl.h>
#include <unistd.h>

void initialize_ticket(const char *path, int start) {
    int fd = open(path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd < 0) {
        perror("Open failed");
        exit(1);
    }

    if (write(fd, &start, sizeof(start)) != sizeof(start)) {
        perror("Write failed");
        close(fd);
        exit(1);
    }

    printf("Ticket file '%s' initialized with ticket number %d\n", path, start);
    close(fd);
}

int main() {
    initialize_ticket("17.txt", 1);
    return 0;
}


/*
============================================================================
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/17$ gcc 17-1.c
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/17$ gcc 17-2.c -o b.out
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/17$ ./a.out
Ticket file '17.txt' initialized with ticket number 1
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/17$ ./b.out
Reserved ticket number: 2
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/17$ ./b.out
Reserved ticket number: 3
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/17$ ./b.out
Reserved ticket number: 4
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/17$ ./b.out
Reserved ticket number: 5
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/17$ ./b.out
Reserved ticket number: 6
============================================================================
*/