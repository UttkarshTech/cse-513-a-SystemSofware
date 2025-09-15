#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

void run_ls_with_env() {
    const char *path = "/bin/ls";
    const char *cmd = "ls";
    char *env_vars[] = { "PATH=/bin:/usr/bin", NULL };

    printf("Executing '%s' using execle with custom environment...\n", cmd);

    if (execle(path, cmd, "-Rl", (char *)NULL, env_vars) == -1) {
        perror("execle failed");
        exit(EXIT_FAILURE);
    }
}

int main() {
    run_ls_with_env();
    return 0;
}
