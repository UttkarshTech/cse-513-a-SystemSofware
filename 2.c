/*
============================================================================
Name : 2.c
Author : Uttkarsh Ranjan
Description : Write a simple program to execute in an infinite loop at the background. Go to /proc directory and
identify all the process related information in the corresponding proc directory.
Date: 4th Sep, 2025.
============================================================================
*/

#include <stdio.h>
#include <unistd.h>

void infLoop() {
    while (1) {
        sleep(5);
    }
}

int main() {
    infLoop();
    return 0;
}

/*
============================================================================
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/2$ gcc 2.c
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/2$ ./a.out &
[1] 10619

uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/2$ cd /proc/10619

uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:/proc/10619$ ls
arch_status  coredump_filter     gid_map            maps        oom_adj        sched         statm           wchan
attr         cpu_resctrl_groups  io                 mem         oom_score      schedstat     status
autogroup    cpuset              ksm_merging_pages  mountinfo   oom_score_adj  sessionid     syscall
auxv         cwd                 ksm_stat           mounts      pagemap        setgroups     task
cgroup       environ             latency            mountstats  patch_state    smaps         timens_offsets
clear_refs   exe                 limits             net         personality    smaps_rollup  timers
cmdline      fd                  loginuid           ns          projid_map     stack         timerslack_ns
comm         fdinfo              map_files          numa_maps   root           stat          uid_map

uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:/proc/10619$ cat stat
10619 (a.out) S 10559 10619 10559 34818 10559 4194304 146 0 0 0 0 0 0 0 20 0 1 0 358735 2609152 295 18446744073709551615 99392856289280 99392856289669 140726727321504 0 0 0 0 0 0 1 0 0 17 1 0 0 0 0 0 99392856300984 99392856301584 99393382223872 140726727328222 140726727328230 140726727328230 140726727331824 0

uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:/proc/10619$ cat cmdline
./a.oututtkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:/proc/10619$ 

uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:/proc/10619$ ls -l fd
total 0
lrwx------ 1 uttkarsh-ranjan uttkarsh-ranjan 64 Sep  4 10:32 0 -> /dev/pts/2
lrwx------ 1 uttkarsh-ranjan uttkarsh-ranjan 64 Sep  4 10:32 1 -> /dev/pts/2
lrwx------ 1 uttkarsh-ranjan uttkarsh-ranjan 64 Sep  4 10:32 2 -> /dev/pts/2

uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/2$ kill 10619
[1]+  Terminated              ./a.out  (wd: ~/Desktop/SystemSoftware/2)
============================================================================
*/