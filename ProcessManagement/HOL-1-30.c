#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <time.h>
#include <fcntl.h>
#include <signal.h>

void create_daemon() {
    pid_t pid = fork();
    if (pid < 0) exit(EXIT_FAILURE);
    if (pid > 0) exit(0);

    if (setsid() < 0) exit(EXIT_FAILURE);

    signal(SIGHUP, SIG_IGN);

    pid = fork();
    if (pid < 0) exit(EXIT_FAILURE);
    if (pid > 0) exit(0);

    chdir("/");

    close(STDIN_FILENO);
    close(STDOUT_FILENO);
    close(STDERR_FILENO);

    open("/dev/null", O_RDONLY);
    open("/dev/null", O_WRONLY);
    open("/dev/null", O_RDWR);
}

int main() {
    create_daemon();

    int run_hour = 14;
    int run_minute = 30;

    while (1) {
        time_t current_time = time(NULL);
        struct tm *local_tm = localtime(&current_time);

        if (local_tm->tm_hour == run_hour && local_tm->tm_min == run_minute) {
            system("/path/to/your/script.sh");
            sleep(60);
        }

        sleep(1);
    }

    return 0;
}
