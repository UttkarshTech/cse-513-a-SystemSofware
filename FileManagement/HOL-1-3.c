#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>

void createFile(const char *fileName) {
    int fd = creat(fileName, 0666);
    if (fd == -1) {
        perror("Error creating file");
        exit(EXIT_FAILURE);
    }
    printf("File created, FD: %d\n", fd);
    close(fd);
}

int main() {
    const char *newFile = "myfile.txt";
    createFile(newFile);

    return 0;
}
