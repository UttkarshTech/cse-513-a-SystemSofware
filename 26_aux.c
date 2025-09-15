#include <stdio.h>

int main(int argc, char* argv[]) {
    if (argc < 2){
        printf("Usage <prog_name> <char[]> \n");
        return 1;
    }
    printf("Hello World! I am %s.\n", argv[1]);
    return 0;
}