#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>

#define BUFFER_SIZE 1024

int main() {
    char buff[BUFFER_SIZE];
    ssize_t bytes;

    while ((bytes = read(STDIN_FILENO, buff, BUFFER_SIZE)) > 0) {
        if (write(STDOUT_FILENO, buff, bytes) != bytes) {
            perror("Error writing to STDOUT");
            exit(EXIT_FAILURE);
        }
    }
    if (bytes < 0) {
        perror("Error reading from STDIN");
        exit(EXIT_FAILURE);
    }
    return 0;
}
