/*
============================================================================
Name : 16.c
Author : Uttkarsh Ranjan
Description : Write a program to perform mandatory locking.
                        a. Implement write lock
                        b. Implement read lock
Date: 4th Sep, 2025.
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>

void set_lock(int fd, short type, const char *msg) {
    struct flock fl;
    fl.l_type = type;
    fl.l_whence = SEEK_SET;
    fl.l_start = 0;
    fl.l_len = 0;

    if (fcntl(fd, F_SETLKW, &fl) == -1) {
        perror(msg);
        exit(EXIT_FAILURE);
    }
    printf("%s\n", msg);
}

void release_lock(int fd) {
    struct flock fl;
    fl.l_type = F_UNLCK;
    fl.l_whence = SEEK_SET;
    fl.l_start = 0;
    fl.l_len = 0;

    if (fcntl(fd, F_SETLK, &fl) == -1) {
        perror("Unlock failed");
        exit(EXIT_FAILURE);
    }
    printf("Lock released.\n");
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <file> <r/w>\n", argv[0]);
        return 1;
    }

    int fd = open(argv[1], O_RDWR);
    if (fd < 0) {
        perror("Open failed");
        return 1;
    }

    if (argv[2][0] == 'w') {
        set_lock(fd, F_WRLCK, "Write lock applied.");
        printf("Writing to file. Press Enter to release lock...\n");
        getchar();
    } else if (argv[2][0] == 'r') {
        set_lock(fd, F_RDLCK, "Read lock applied.");
        printf("Reading from file. Press Enter to release lock...\n");
        getchar();
    } else {
        printf("Invalid option. Use 'r' or 'w'.\n");
        close(fd);
        return 1;
    }

    release_lock(fd);
    close(fd);
    return 0;
}

/*
============================================================================
---TERMINAL 1---
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/16$ gcc 16.c
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/16$ touch 16.txt
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/16$ echo "Mandatory Locking Test" > 16.txt
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/16$ chmod g+s,g-x 16.txt
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/16$ ./a.out 16.txt w
Write lock applied.
Writing to file. Press Enter to release lock...

---TERMINAL 2---
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/16$ ./a.out 16.txt r
<<<<<NO OUTPUT>>>>>

---TERMINAL 1---
<<<<PRESSED ENTER>>>>>

Lock released.

---TERMINAL 2---
Read lock applied.
Reading from file. Press Enter to release lock...

---TERMINAL 1---
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/16$ ./a.out 16.txt r
Read lock applied.
Reading from file. Press Enter to release lock...
============================================================================
*/
