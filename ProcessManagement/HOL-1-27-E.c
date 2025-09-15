#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

void run_ls_execvp() {
    char *arguments[] = { "ls", "-Rl", NULL };
    const char *command = "ls";

    printf("Executing '%s' using execvp...\n", command);

    if (execvp(command, arguments) == -1) {
        perror("execvp failed");
        exit(EXIT_FAILURE);
    }
}

int main() {
    run_ls_execvp();
    return 0;
}
