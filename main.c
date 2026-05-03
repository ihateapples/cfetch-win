#include <stdio.h>
#include <string.h>
#include "system.h"

#define PAD "    "

int main() {
    const char *logo[] = {
        "       __     _       _     ",
        "      / _|   | |     | |    ",
        "  ___| |_ ___| |_ ___| |__  ",
        " / __|  _/ _ \\ __/ __| '_ \\ ",
        "| (__| ||  __/ || (__| | | |",
        " \\___|_| \\___|\\__\\___|_| |_|",
        "                            ",
        "                            "
    };

    char cpu[256] = {0};
    char gpu[1024] = {0};
    char ram[256] = {0};
    char up[128] = {0};
    char shell[128] = {0};
    char disk[256] = {0};
    char distro[128] = {0};

    get_cpu(cpu);
    get_gpu(gpu);
    get_ram(ram);
    get_uptime(up);
    get_shell(shell);
    get_disk(disk);
    get_distro(distro);

    int row = 0;

    char gpu_copy[1024];
    strcpy(gpu_copy, gpu);

    char *line = strtok(gpu_copy, "\n");
    int gpu_first = 1;
    int gpu_index = 0;

    // os / kernel / cpu
    printf("%s%sOS: %s\n", logo[row++], PAD, distro);
    printf("%s%sKernel: Windows NT\n", logo[row++], PAD);
    printf("%s%sCPU: %s\n", logo[row++], PAD, cpu);

    // gpu (grid not fixed unfortunately)
    while (line || gpu_first) {

        const char *left = logo[row];

        if (gpu_first && line) {
            printf("%s%sGPU: %s\n", left, PAD, line);
            line = strtok(NULL, "\n");
            gpu_first = 0;
        } else if (line) {
            printf("%s%sGPU %d: %s\n", left, PAD, ++gpu_index, line);
            line = strtok(NULL, "\n");
        } else {
            printf("%s\n", left);
        }

        row++;
        if (row >= 8) break;
    }

    // ram / uptime / shell / disk
    printf("%s%sRAM: %s\n", logo[row++], PAD, ram);
    printf("%s%sUptime: %s\n", logo[row++], PAD, up);
    printf("%s%sShell: %s\n", logo[row++], PAD, shell);
    printf("%s%sDisk: %s\n", logo[row++], PAD, disk);

    // hold program open
    printf("\nPress Enter to exit...");
    fflush(stdout);
    getchar();

    return 0;
}