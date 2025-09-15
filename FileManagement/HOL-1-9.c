#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>
#include <time.h>

void displayInfo(const char *path) {
    struct stat info;
    if (stat(path, &info) < 0) {
        perror("stat failed");
        exit(1);
    }

    printf("File: %s\n", path);
    printf("a. Inode number: %ld\n", (long) info.st_ino);
    printf("b. Number of hard links: %ld\n", (long) info.st_nlink);
    printf("c. User ID (UID): %d\n", info.st_uid);
    printf("d. Group ID (GID): %d\n", info.st_gid);
    printf("e. File size: %ld bytes\n", (long) info.st_size);
    printf("f. Block size: %ld bytes\n", (long) info.st_blksize);
    printf("g. Number of blocks: %ld\n", (long) info.st_blocks);
    printf("h. Last access:       %s", ctime(&info.st_atime));
    printf("i. Last modification: %s", ctime(&info.st_mtime));
    printf("j. Last status change:%s", ctime(&info.st_ctime));
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <file>\n", argv[0]);
        return 1;
    }
    displayInfo(argv[1]);
    return 0;
}
