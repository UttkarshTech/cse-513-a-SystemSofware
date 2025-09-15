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
    initialize_ticket("ticket.txt", 1);
    return 0;
}
