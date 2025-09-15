#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>

#define FILE_PATH "records.dat"
#define REC_SIZE 100
#define TOTAL_RECS 3

void lock_record(int fd, int rec_no, short lock_type, const char *msg) {
    struct flock fl;
    fl.l_type = lock_type;
    fl.l_whence = SEEK_SET;
    fl.l_start = rec_no * REC_SIZE;
    fl.l_len = REC_SIZE;
    fl.l_pid = getpid();

    if (fcntl(fd, (lock_type == F_UNLCK ? F_SETLK : F_SETLKW), &fl) == -1) {
        perror(msg);
        exit(EXIT_FAILURE);
    }
    printf("%s record %d\n", msg, rec_no);
}

int main() {
    int fd = open(FILE_PATH, O_RDWR | O_CREAT, 0644);
    if (fd < 0) {
        perror("Open failed");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < TOTAL_RECS; i++) {
        lseek(fd, i * REC_SIZE, SEEK_SET);
        char rec[REC_SIZE];
        memset(rec, 'A' + i, REC_SIZE);
        if (write(fd, rec, REC_SIZE) != REC_SIZE) {
            perror("Write failed");
            close(fd);
            exit(EXIT_FAILURE);
        }
    }

    int target_rec = 1;
    lock_record(fd, target_rec, F_WRLCK, "Write lock applied on");

    lseek(fd, target_rec * REC_SIZE, SEEK_SET);
    char buffer[REC_SIZE];
    if (read(fd, buffer, REC_SIZE) != REC_SIZE) {
        perror("Read failed");
        close(fd);
        exit(EXIT_FAILURE);
    }

    memset(buffer, 'Z', REC_SIZE);
    lseek(fd, target_rec * REC_SIZE, SEEK_SET);
    if (write(fd, buffer, REC_SIZE) != REC_SIZE) {
        perror("Write failed");
        close(fd);
        exit(EXIT_FAILURE);
    }

    printf("Record %d modified successfully.\n", target_rec);
    lock_record(fd, target_rec, F_UNLCK, "Unlocked");

    close(fd);
    return 0;
}
