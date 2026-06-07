#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <unistd.h>
#include <dlfcn.h>
#include "hello.h"
#include <sys/mman.h>

int main()
{
    FILE *maps_fd;
    char maps_path[64] = "/proc/self/maps";
    if ((maps_fd = fopen(maps_path, "r")) == NULL) {
        perror("open maps file");
        return -1;
    }

    char line[256];
    char attr[256];
    char module_path[256];
    unsigned long start_addr = 0, end_addr = 0, offset, inode, printhello_addr;
    int found = 0;

    while (fgets(line, 256, maps_fd)) {
        module_path[0] = '\0';
        int parsed = sscanf(line, "%lx-%lx %4c %lx %*x:%*x %lu %s",
                            &start_addr, &end_addr, attr, &offset, &inode, module_path);
        if (parsed < 5) {
            continue;
        }

        puts(line);
        if (strstr(module_path, "libhello.so") && strstr(attr, "x")) {
            printf("[*] Found module: %s\n", module_path);
            found = 1;
            break;
        }
    }

    fclose(maps_fd);

    if (!found) {
        fprintf(stderr, "Error: libhello.so not found in /proc/self/maps\n");
        return -1;
    }

    printf("%16lx\n", *(long *)(start_addr+0x105));
    printhello_addr = start_addr+0x105;

    if (mprotect((void *)(start_addr & ~(getpagesize() - 1)), getpagesize(),
                 PROT_READ | PROT_WRITE | PROT_EXEC) != 0) {
        perror("mprotect failed");
        return -1;
    }

    void (*function)(void) = (void (*)(void))printhello_addr;
    function();

    for(;;)
    {
        printf("orign print:");
        printhello();
        sleep(2);
    }

    return 0;
}
