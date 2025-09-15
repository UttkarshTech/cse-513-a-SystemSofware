#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

void run_program(const char *prog, const char *arg) {
    char *args[] = {(char *)prog, (char *)arg, NULL};
    printf("Executing '%s' with argument '%s'\n", prog, arg);

    if (execv(prog, args) == -1) {
        perror("Execution failed");
        exit(EXIT_FAILURE);
    }
}

int main() {
    const char *program_path = "./a.out";
    const char *argument = "Uttkarsh";

    run_program(program_path, argument);

    printf("This line will not print if execv succeeds.\n");
    return 0;
}
