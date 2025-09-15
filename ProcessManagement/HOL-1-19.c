#include <stdio.h>
#include <unistd.h>
#include <stdint.h>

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
