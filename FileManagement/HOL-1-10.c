#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>

void writeWithOffset(int fd, const char *data, size_t size, off_t offset, int whence) {
    if (lseek(fd, offset, whence) == (off_t)-1) {
        perror("Seek failed");
        close(fd);
        exit(1);
    }
    if (write(fd, data, size) != (ssize_t)size) {
        perror("Write failed");
        close(fd);
        exit(1);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <file>\n", argv[0]);
        return 1;
    }

    int fd = open(argv[1], O_RDWR | O_CREAT | O_TRUNC, 0644);
    if (fd < 0) {
        perror("Open failed");
        return 1;
    }

    char blockA[] = "AAAAAAAAAA";
    char blockB[] = "BBBBBBBBBB";

    writeWithOffset(fd, blockA, 10, 0, SEEK_SET);
    off_t currentPos = lseek(fd, 10, SEEK_CUR);
    if (currentPos == (off_t)-1) {
        perror("Seek failed");
        close(fd);
        exit(1);
    }
    printf("File pointer after lseek: %ld\n", (long)currentPos);

    writeWithOffset(fd, blockB, 10, 0, SEEK_CUR);

    close(fd);
    return 0;
}
