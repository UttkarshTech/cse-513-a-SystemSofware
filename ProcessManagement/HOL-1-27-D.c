#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

void run_ls_execv() {
    const char *path = "/bin/ls";
    char *args[] = { "ls", "-Rl", NULL };

    printf("Executing '%s' using execv...\n", args[0]);

    if (execv(path, args) == -1) {
        perror("execv failed");
        exit(EXIT_FAILURE);
    }
}

int main() {
    run_ls_execv();
    return 0;
}
