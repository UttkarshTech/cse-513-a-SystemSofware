#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

void execute_ls() {
    const char *path = "/bin/ls";
    const char *name = "ls";

    printf("Executing ls using execl...\n");

    if (execl(path, name, "-Rl", (char *)NULL) == -1) {
        perror("execl failed");
        exit(EXIT_FAILURE);
    }
}

int main() {
    execute_ls();
    return 0;
}
