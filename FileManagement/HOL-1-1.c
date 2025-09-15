#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>

void createSoftlink(const char *source, const char *dest) {
    if (symlink(source, dest) != 0) {
        perror("Failed to create soft link\n");
        exit(EXIT_FAILURE);
    }
    printf("Link successfully created: '%s' -> '%s'\n", dest, source);
}

void createHardLink(const char *source, const char *dest){
    if (link(source, dest) != 0) {
        perror("Failed to create hard link\n");
        exit(EXIT_FAILURE);
    }
}

void createFIFO() {
    if (mkfifo("myfifo", 0666) != 0) {
        perror("Failed to create FIFO\n");
        exit(EXIT_FAILURE);
    }
    printf("FIFO file 'myfifo' successfully created\n");
}

void mknodFIFO() {
    if (mknod("myfifotwo", S_IFIFO | 0666, 0) != 0) {
        perror("Failed to create FIFO via mknod\n");
        exit(EXIT_FAILURE);
    }
    printf("FIFO file 'myfifotwo' successfully created with mknod\n");
}

int main() {
    const char *source = "source.txt";
    const char *sftLinkName = "softlink.txt";
    const char *hrdLinkName = "hardlink.txt";

    createSoftlink(source, sftLinkName);
    createHardLink(source, hrdLinkName);
    createFIFO();
    mknodFIFO();


    return 0;
}
