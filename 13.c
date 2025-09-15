/*
============================================================================
Name : 13.c
Author : Uttkarsh Ranjan
Description : Write a program to wait for a STDIN for 10 seconds using select. Write a proper print statement to
verify whether the data is available within 10 seconds or not (check in $man 2 select).
Date: 4th Sep, 2025.
============================================================================
*/


#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/select.h>

void waitForStdin(int seconds) {
    fd_set fds;
    FD_ZERO(&fds);
    FD_SET(STDIN_FILENO, &fds);

    struct timeval tv;
    tv.tv_sec = seconds;
    tv.tv_usec = 0;

    printf("Waiting for input on STDIN for %d seconds...\n", seconds);

    int result = select(STDIN_FILENO + 1, &fds, NULL, NULL, &tv);
    if (result < 0) {
        perror("select failed");
        exit(1);
    } else if (result == 0) {
        printf("No input received within %d seconds.\n", seconds);
    } else if (FD_ISSET(STDIN_FILENO, &fds)) {
        char buf[1024];
        ssize_t n = read(STDIN_FILENO, buf, sizeof(buf) - 1);
        if (n < 0) {
            perror("read failed");
            exit(1);
        }
        buf[n] = '\0';
        printf("Data received: %s\n", buf);
    }
}

int main() {
    waitForStdin(10);
    return 0;
}

/*
============================================================================
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/13$ gcc 13.c
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/13$ ./a.out
Waiting for input on STDIN for 10 seconds...
Hello!
Data received: Hello!

uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/13$ ./a.out
Waiting for input on STDIN for 10 seconds...
No input received within 10 seconds.
============================================================================
*/
