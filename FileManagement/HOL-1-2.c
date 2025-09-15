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
