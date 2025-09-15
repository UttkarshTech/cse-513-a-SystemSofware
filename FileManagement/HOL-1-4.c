#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>

void openFileReadWrite(const char *fileName) {
    int fd = open(fileName, O_RDWR);
    if (fd == -1) {
        perror("Failed to open file in read-write mode");
        exit(EXIT_FAILURE);
    }
    printf("Opened file in read-write mode (O_RDWR)\n");
    close(fd);
}

void createFileExclusive(const char *fileName) {
    int fd = open(fileName, O_RDWR | O_CREAT | O_EXCL, 0666);
    if (fd == -1) {
        perror("Failed to create file exclusively");
    } else {
        printf("File created O_CREAT | O_EXCL\n");
        close(fd);
    }
}

int main() {
    const char *myFile = "file.txt";

    openFileReadWrite(myFile);
    createFileExclusive(myFile);

    return 0;
}
