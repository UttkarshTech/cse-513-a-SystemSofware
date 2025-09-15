#include <stdio.h>
#include <stdlib.h>

extern char **environ;

void print_environment() {
    char **current = environ;
    printf("Environment Variables:\n\n");
    while (*current) {
        printf("%s\n", *current);
        current++;
    }
}

int main() {
    print_environment();
    return 0;
}
