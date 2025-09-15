/*
============================================================================
Name : 5.c
Author : Uttkarsh Ranjan
Description : Write a program to create five new files with infinite loop. Execute the program in the background
and check the file descriptor table at /proc/pid/fd.
Date: 4th Sep, 2025.
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>

#define TOTAL_FILES 5

void createAndOpenFiles(int fds[], int count) {
    char fname[30];
    for (int i = 0; i < count; i++) {
        sprintf(fname, "5_%d.txt", i + 1);
        fds[i] = open(fname, O_CREAT | O_RDWR, 0666);
        if (fds[i] == -1) {
            perror("Error opening file");
            exit(EXIT_FAILURE);
        }
        printf("File created, FD = %d\n", fds[i]);
    }
}

int main() {
    int fds[TOTAL_FILES];

    createAndOpenFiles(fds, TOTAL_FILES);
    printf("PID: %d\n", getpid());
    
    while (1) {
        sleep(5);
    }

    return 0;
}


/*
============================================================================
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/5$ gcc 5.c
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/5$ ./a.out &
[1] 10963
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/5$ File created, FD = 3
File created, FD = 4
File created, FD = 5
File created, FD = 6
File created, FD = 7
PID: 10963

uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/5$ ls
a.out  5_1.txt  5_2.txt  5_3.txt  5_4.txt  5_5.txt  5.c


uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:/proc/10619$ cd /proc/10963
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:/proc/10963$ ls
arch_status  clear_refs          cpuset   fdinfo             latency    mem         ns             pagemap      sched      smaps_rollup  syscall         uid_map
attr         cmdline             cwd      gid_map            limits     mountinfo   numa_maps      patch_state  schedstat  stack         task            wchan
autogroup    comm                environ  io                 loginuid   mounts      oom_adj        personality  sessionid  stat          timens_offsets
auxv         coredump_filter     exe      ksm_merging_pages  map_files  mountstats  oom_score      projid_map   setgroups  statm         timers
cgroup       cpu_resctrl_groups  fd       ksm_stat           maps       net         oom_score_adj  root         smaps      status        timerslack_ns
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:/proc/10963$ ls -l fd
total 0
lrwx------ 1 uttkarsh-ranjan uttkarsh-ranjan 64 Sep  4 10:49 0 -> /dev/pts/2
lrwx------ 1 uttkarsh-ranjan uttkarsh-ranjan 64 Sep  4 10:49 1 -> /dev/pts/2
lrwx------ 1 uttkarsh-ranjan uttkarsh-ranjan 64 Sep  4 10:49 2 -> /dev/pts/2
lrwx------ 1 uttkarsh-ranjan uttkarsh-ranjan 64 Sep  4 10:49 3 -> /home/uttkarsh-ranjan/Desktop/SystemSoftware/5/5_1.txt
lrwx------ 1 uttkarsh-ranjan uttkarsh-ranjan 64 Sep  4 10:49 4 -> /home/uttkarsh-ranjan/Desktop/SystemSoftware/5/5_2.txt
lrwx------ 1 uttkarsh-ranjan uttkarsh-ranjan 64 Sep  4 10:49 5 -> /home/uttkarsh-ranjan/Desktop/SystemSoftware/5/5_3.txt
lrwx------ 1 uttkarsh-ranjan uttkarsh-ranjan 64 Sep  4 10:49 6 -> /home/uttkarsh-ranjan/Desktop/SystemSoftware/5/5_4.txt
lrwx------ 1 uttkarsh-ranjan uttkarsh-ranjan 64 Sep  4 10:49 7 -> /home/uttkarsh-ranjan/Desktop/SystemSoftware/5/5_5.txt

uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/5$ kill 10963
[1]+  Terminated              ./a.out
============================================================================
*/