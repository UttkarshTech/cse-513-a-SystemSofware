/*
============================================================================
Name : 20.c
Author : Uttkarsh Ranjan
Description : Find out the priority of your running program. Modify the priority with nice command.
Date: 5th Sep, 2025.
============================================================================
*/


#include <stdio.h>
#include <sys/resource.h>
#include <unistd.h>
#include<sys/types.h>

int main() {
    pid_t current_pid = getpid();
    int prio = getpriority(PRIO_PROCESS, current_pid);
    printf("Process %d priority (nice value): %d\n", current_pid, prio);

    return 0;
}


/*
============================================================================
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/20$ gcc 20.c
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/20$ ./a.out
Process 9743 priority (nice value): 0
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/20$ nice -n 5 ./a.out
Process 9744 priority (nice value): 5
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/20$ nice -n -5 ./a.out
nice: cannot set niceness: Permission denied
Process 9749 priority (nice value): 0
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/20$ sudo nice -n -5 ./a.out
[sudo] password for uttkarsh-ranjan: 
Process 9753 priority (nice value): -5
uttkarsh-ranjan@uttkarsh-ranjan-ubuntu-vm:~/Desktop/SystemSoftware/20$ 
============================================================================
*/
