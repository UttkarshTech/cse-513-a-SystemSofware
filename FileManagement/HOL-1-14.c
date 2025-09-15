#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>

void displayFileType(mode_t m) {
    if (S_ISREG(m))         printf("Regular file\n");
    else if (S_ISDIR(m))    printf("Directory\n");
    else if (S_ISCHR(m))    printf("Character device\n");
    else if (S_ISBLK(m))    printf("Block device\n");
    else if (S_ISFIFO(m))   printf("FIFO/Named pipe\n");
    else if (S_ISLNK(m))    printf("Symbolic link\n");
    else if (S_ISSOCK(m))   printf("Socket\n");
    else                     printf("Unknown file type\n");
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <path>\n", argv[0]);
        return 1;
    }

    struct stat info;
    if (lstat(argv[1], &info) < 0) {
        perror("lstat failed");
        return 1;
    }

    printf("File '%s' type: ", argv[1]);
    displayFileType(info.st_mode);

    return 0;
}
