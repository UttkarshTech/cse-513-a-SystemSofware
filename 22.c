/*
============================================================================
Name : 22.c
Author : Uttkarsh Ranjan
Description : Write a program, open a file, call fork, and then write to the file by both the child as well as the
parent processes. Check output of the file.
Date: 5th Sep, 2025.
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>

void write_message(int fd, const char *msg, const char *proc_name) {
    if (write(fd, msg, strlen(msg)) != (ssize_t)strlen(msg)) {
        perror(msg);
    } else {
        printf("%s wrote to file\n", proc_name);
    }
}

int main() {
    const char *file_path = "22.txt";
    int fd = open(file_path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd < 0) {
        perror("Open failed");
        exit(EXIT_FAILURE);
    }

    pid_t pid = fork();
    if (pid < 0) {
        perror("Fork failed");
        close(fd);
        exit(EXIT_FAILURE);
    } else if (pid == 0) {
        write_message(fd, "Child writing to file\n", "Child process");
    } else {
        write_message(fd, "Parent writing to file\n", "Parent process");
    }

    close(fd);
    return 0;
}


/*
============================================================================
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/22$ gcc 22.c
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/22$ cat 22.txt
cat: 22.txt: No such file or directory
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/22$ ./a.out
Parent process wrote to file
Child process wrote to file
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/22$ cat 22.txt
Parent writing to file
Child writing to file
============================================================================
*/
