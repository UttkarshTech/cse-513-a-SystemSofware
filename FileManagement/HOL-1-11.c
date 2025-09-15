#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>

void safe_write(int fd, const char *msg) {
    if (write(fd, msg, strlen(msg)) != (ssize_t)strlen(msg)) {
        perror("write failed");
        exit(EXIT_FAILURE);
    }
}

int open_file_append(const char *path) {
    int fd = open(path, O_WRONLY | O_CREAT | O_APPEND, 0644);
    if (fd < 0) {
        perror("open failed");
        exit(EXIT_FAILURE);
    }
    return fd;
}

void dup_demo(int fd, const char *msg1, const char *msg2) {
    int new_fd = dup(fd);
    if (new_fd < 0) {
        perror("dup failed");
        close(fd);
        exit(EXIT_FAILURE);
    }
    safe_write(fd, msg1);
    safe_write(new_fd, msg2);
    close(new_fd);
}

void dup2_demo(int fd, int target_fd, const char *msg1, const char *msg2) {
    int new_fd = dup2(fd, target_fd);
    if (new_fd < 0) {
        perror("dup2 failed");
        close(fd);
        exit(EXIT_FAILURE);
    }
    safe_write(fd, msg1);
    safe_write(new_fd, msg2);
    close(new_fd);
}

void fcntl_demo(int fd, const char *msg1, const char *msg2) {
    int new_fd = fcntl(fd, F_DUPFD, 0);
    if (new_fd < 0) {
        perror("fcntl failed");
        close(fd);
        exit(EXIT_FAILURE);
    }
    safe_write(fd, msg1);
    safe_write(new_fd, msg2);
    close(new_fd);
}

int main() {
    const char *file_path = "dup_test.txt";

    int fd = open_file_append(file_path);
    dup_demo(fd, "Hello from fd (dup)\n", "Hello from dup fd (dup)\n");
    close(fd);

    fd = open_file_append(file_path);
    dup2_demo(fd, 10, "Hello from fd (dup2)\n", "Hello from fd 10 (dup2)\n");
    close(fd);

    fd = open_file_append(file_path);
    fcntl_demo(fd, "Hello from fd (fcntl)\n", "Hello from dup fd (fcntl)\n");
    close(fd);

    printf("All writes completed. Check '%s' for results.\n", file_path);
    return 0;
}
