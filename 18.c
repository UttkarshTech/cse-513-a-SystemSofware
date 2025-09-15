/*
============================================================================
Name : 18.c
Author : Uttkarsh Ranjan
Description : Write a program to perform Record locking.
                        a. Implement write lock
                        b. Implement read lock
            Create three records in a file. Whenever you access a particular record, first lock it then modify/access
            to avoid race condition.
Date: 4th Sep, 2025.
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>

#define FILE_PATH "18.dat"
#define REC_SIZE 1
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

void init_records(int fd) {
    // Only write records if file is empty
    off_t size = lseek(fd, 0, SEEK_END);
    if (size == 0) {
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
        printf("Initialized file with %d records.\n", TOTAL_RECS);
    }
}

int main(int argc, char *argv[]) {

    if (argc == 1){
        int fd = open(FILE_PATH, O_RDWR | O_CREAT, 0644);
        init_records(fd);
        close(fd);
        return 0;
    }

    if (argc != 3) {
        printf("Usage: %s <record_no> <r/w>\n", argv[0]);
        return 1;
    }

    int target_rec = atoi(argv[1]);
    if (target_rec < 0 || target_rec >= TOTAL_RECS) {
        printf("Record number must be between 0 and %d\n", TOTAL_RECS - 1);
        return 1;
    }

    int fd = open(FILE_PATH, O_RDWR | O_CREAT, 0644);
    if (fd < 0) {
        perror("Open failed");
        exit(EXIT_FAILURE);
    }

    if (argv[2][0] == 'w') {
        lock_record(fd, target_rec, F_WRLCK, "Write lock applied on");
        lseek(fd, target_rec * REC_SIZE, SEEK_SET);
        char buffer[REC_SIZE];
        memset(buffer, 'Z', REC_SIZE);
        if (write(fd, buffer, REC_SIZE) != REC_SIZE) {
            perror("Write failed");
            close(fd);
            exit(EXIT_FAILURE);
        }
        printf("Record %d modified successfully.\n", target_rec);

    } else if (argv[2][0] == 'r') {
        lock_record(fd, target_rec, F_RDLCK, "Read lock applied on");
        lseek(fd, target_rec * REC_SIZE, SEEK_SET);
        char buffer[REC_SIZE + 1];
        if (read(fd, buffer, REC_SIZE) != REC_SIZE) {
            perror("Read failed");
            close(fd);
            exit(EXIT_FAILURE);
        }
        buffer[REC_SIZE] = '\0';
        printf("Record %d contents: %.20s...\n", target_rec, buffer);

    } else {
        printf("Invalid option. Use 'r' for read or 'w' for write.\n");
        close(fd);
        return 1;
    }

    printf("Press Enter to release lock...\n");
    getchar();

    lock_record(fd, target_rec, F_UNLCK, "Unlocked");

    close(fd);
    return 0;
}


/*
============================================================================
---TERMINAL 1---
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/18$ gcc 18.c 
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/18$ gcc 18.c 
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/18$ ./a.out
Initialized file with 3 records.
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/18$ ./a.out 0 r
Read lock applied on record 0
Record 0 contents: A...
Press Enter to release lock...

---TERMINAL 2---
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/18$ ./a.out 1 r
Read lock applied on record 1
Record 1 contents: B...
Press Enter to release lock...

Unlocked record 1
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/18$ ./a.out 0 r
Read lock applied on record 0
Record 0 contents: A...
Press Enter to release lock...

Unlocked record 0
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/18$ ./a.out 0 w
<<<NO OUTPUT>>>

---TERMINAL 1---
<<<PRESSED ENTER>>>

Unlocked record 0

---TERMINAL 2---
Record 0 modified successfully.
Press Enter to release lock...
<<<PRESSED ENTER>>>

Unlocked record 0
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/18$ 

---TERMINAL 1---
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/18$ od -c 18.dat
0000000   Z   B   C
0000003
============================================================================
*/