#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>

#define CHUNK 4096

void copyContent(int src, int dest) {
    char temp[CHUNK];
    ssize_t r, w;
    while ((r = read(src, temp, CHUNK)) > 0) {
        w = write(dest, temp, r);
        if (w != r) {
            perror("Write failed");
            close(src);
            close(dest);
            exit(1);
        }
    }
    if (r < 0) {
        perror("Read failed");
        close(src);
        close(dest);
        exit(1);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input> <output>\n", argv[0]);
        return 1;
    }

    int fdIn = open(argv[1], O_RDONLY);
    if (fdIn < 0) {
        perror("Open input failed");
        return 1;
    }

    int fdOut = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fdOut < 0) {
        perror("Open output failed");
        close(fdIn);
        return 1;
    }

    copyContent(fdIn, fdOut);

    close(fdIn);
    close(fdOut);
    return 0;
}
