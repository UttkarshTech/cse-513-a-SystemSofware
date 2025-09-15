#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>

void set_lock(int fd, short type, const char *msg) {
    struct flock fl;
    fl.l_type = type;
    fl.l_whence = SEEK_SET;
    fl.l_start = 0;
    fl.l_len = 0;

    if (fcntl(fd, F_SETLKW, &fl) == -1) {
        perror(msg);
        exit(EXIT_FAILURE);
    }
    printf("%s\n", msg);
}

void release_lock(int fd) {
    struct flock fl;
    fl.l_type = F_UNLCK;
    fl.l_whence = SEEK_SET;
    fl.l_start = 0;
    fl.l_len = 0;

    if (fcntl(fd, F_SETLK, &fl) == -1) {
        perror("Unlock failed");
        exit(EXIT_FAILURE);
    }
    printf("Lock released.\n");
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <file> <r/w>\n", argv[0]);
        return 1;
    }

    int fd = open(argv[1], O_RDWR);
    if (fd < 0) {
        perror("Open failed");
        return 1;
    }

    if (argv[2][0] == 'w') {
        set_lock(fd, F_WRLCK, "Write lock applied.");
        printf("Writing to file. Press Enter to release lock...\n");
        getchar();
    } else if (argv[2][0] == 'r') {
        set_lock(fd, F_RDLCK, "Read lock applied.");
        printf("Reading from file. Press Enter to release lock...\n");
        getchar();
    } else {
        fprintf(stderr, "Invalid option. Use 'r' or 'w'.\n");
        close(fd);
        return 1;
    }

    release_lock(fd);
    close(fd);
    return 0;
}
