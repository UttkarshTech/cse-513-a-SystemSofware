/*
============================================================================
Name : 19.c
Author : Uttkarsh Ranjan
Description : Write a program to find out time taken to execute getpid system call. Use time stamp counter.
Date: 5th Sep, 2025.
============================================================================
*/


#include <stdio.h>
#include <unistd.h>
#include <stdint.h>
#include<sys/types.h>

static inline uint64_t read_tsc() {
    unsigned int lo, hi;
    __asm__ __volatile__("rdtsc" : "=a"(lo), "=d"(hi));
    return ((uint64_t)hi << 32) | lo;
}

int main() {
    uint64_t t_start, t_end;
    pid_t process_id;

    t_start = read_tsc();
    process_id = getpid();
    t_end = read_tsc();

    printf("PID: %d\n", process_id);
    printf("CPU cycles for getpid(): %llu\n", (unsigned long long)(t_end - t_start));

    return 0;
}

/*
============================================================================
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/19$ gcc 19.c
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/19$ ./a.out
PID: 9524
CPU cycles for getpid(): 4620
============================================================================
*/
