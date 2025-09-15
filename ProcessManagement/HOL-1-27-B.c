#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

void run_ls_execlp() {
    const char *command = "ls";

    printf("Executing '%s' using execlp...\n", command);

    if (execlp(command, command, "-Rl", (char *)NULL) == -1) {
        perror("execlp failed");
        exit(EXIT_FAILURE);
    }
}

int main() {
    run_ls_execlp();
    return 0;
}
