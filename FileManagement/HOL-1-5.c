#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>

#define TOTAL_FILES 5

void createAndOpenFiles(int fds[], int count) {
    char fname[30];
    for (int i = 0; i < count; i++) {
        sprintf(fname, "document%d.txt", i + 1);
        fds[i] = open(fname, O_CREAT | O_RDWR, 0666);
        if (fds[i] == -1) {
            perror("Error opening file");
            exit(EXIT_FAILURE);
        }
        printf("File created, FD = %d\n", fds[i]);
    }
}

int main() {
    int fds[TOTAL_FILES];

    createAndOpenFiles(fds, TOTAL_FILES);
    printf("PID: %d\n", getpid());
    
    while (1) {
        sleep(5);
    }

    return 0;
}
