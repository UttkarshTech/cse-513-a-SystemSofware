/*
============================================================================
Name : 30.c
Author : Uttkarsh Ranjan
Description : Write a program to run a script at a specific time using a Daemon process.
Date: 5th Sep, 2025.
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <time.h>
#include <fcntl.h>
#include <signal.h>

void create_daemon() {
    pid_t pid = fork();
    if (pid < 0) exit(EXIT_FAILURE);
    if (pid > 0) exit(0);

    if (setsid() < 0) exit(EXIT_FAILURE);

    signal(SIGHUP, SIG_IGN);

    pid = fork();
    if (pid < 0) exit(EXIT_FAILURE);
    if (pid > 0) exit(0);

    chdir("/");

    close(STDIN_FILENO);
    close(STDOUT_FILENO);
    close(STDERR_FILENO);

    open("/dev/null", O_RDONLY);
    open("/dev/null", O_WRONLY);
    open("/dev/null", O_RDWR);
}

int main() {
    create_daemon();

    int run_hour = 18;
    int run_minute = 32;

    while (1) {
        time_t current_time = time(NULL);
        struct tm *local_tm = localtime(&current_time);
        printf("%d \n", local_tm->tm_hour);
        if (local_tm->tm_hour == run_hour && local_tm->tm_min == run_minute) {
            system("/home/uttkarsh-ranjan/Desktop/SystemSoftware/30/30_aux.sh");
            sleep(60);
        }

        sleep(1);
    }

    return 0;
}

/*
============================================================================
---at 18:31---
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/30$ gcc 30.c
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/30$ ./a.out
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/30$ cat 30.txt
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/30$ ps -el | grep a.out

---at 18:32---
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/30$ cat 30.txt
The Daemon Process ran this Script at 18:32!
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/30$ ps -el | grep a.out
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/30$ ps -el | grep a.out
1 S  1000   13335    1766  0  80   0 -   670 hrtime ?        00:00:00 a.out
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/30$ kill 13335
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/30$ ps -el | grep a.out
============================================================================
*/