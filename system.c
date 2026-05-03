#include <stdio.h>
#include <string.h>
#include <windows.h>
#include <sysinfoapi.h>
#include "system.h"

/* get_cpu */
void get_cpu(char *out) {
    FILE *fp = _popen("wmic cpu get name", "r");
    if (!fp) {
        strcpy(out, "unknown");
        return;
    }

    char line[256];
    int skip = 1;

    while (fgets(line, sizeof(line), fp)) {
        if (skip) { skip = 0; continue; }

        line[strcspn(line, "\n")] = 0;

        if (strlen(line) > 1) {
            strcpy(out, line);
            _pclose(fp);
            return;
        }
    }

    _pclose(fp);
    strcpy(out, "unknown");
}
static void trim(char *s) {
    // left trim
    char *p = s;
    while (*p == ' ' || *p == '\t') p++;
    if (p != s) memmove(s, p, strlen(p) + 1);

    // right trim
    size_t len = strlen(s);
    while (len > 0 && (s[len - 1] == ' ' || s[len - 1] == '\t')) {
        s[len - 1] = '\0';
        len--;
    }
}
 /* filter virtual gpus from output*/
static int is_bad_gpu(const char *name) {
    if (!name || strlen(name) == 0) return 1;
    if (strstr(name, "Name") || strstr(name, "Caption")) return 1;
    if (strstr(name, "Virtual") || strstr(name, "Remote")) return 1;
    if (strstr(name, "Basic Render") || strstr(name, "Microsoft")) return 1;
    return 0;
}

/* get_gpu */
void get_gpu(char *out) {
    FILE *fp = _popen("wmic path win32_VideoController get name", "r");
    if (!fp) {
        strcpy(out, "unknown");
        return;
    }

    char line[256];
    char buffer[1024] = {0};
    int i = 0;
    int skip = 1;

    while (fgets(line, sizeof(line), fp)) {
        if (skip) { 
            skip = 0; 
            continue; 
        }

        line[strcspn(line, "\n")] = 0;
        trim(line);

        if (strlen(line) == 0) continue;
        if (is_bad_gpu(line)) continue;
        if (strstr(line, "Microsoft") || strlen(line) < 4) continue;  // extra filter

        char tmp[512];
        snprintf(tmp, sizeof(tmp), "GPU %d: %s\n", i++, line);
        strcat(buffer, tmp);
    }

    _pclose(fp);

    if (i == 0) {
        strcpy(out, "unknown");
        return;
    }

    size_t len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n')
        buffer[len - 1] = '\0';

    strcpy(out, buffer);
}

/* get_ram */
void get_ram(char *out) {
    MEMORYSTATUSEX mem;
    mem.dwLength = sizeof(mem);

    GlobalMemoryStatusEx(&mem);

    unsigned long used = (mem.ullTotalPhys - mem.ullAvailPhys) / 1024 / 1024;
    unsigned long total = mem.ullTotalPhys / 1024 / 1024;

    sprintf(out, "%lu MB / %lu MB", used, total);
}

/* get_uptime */
void get_uptime(char *out) {
    ULONGLONG ms = GetTickCount64();

    int sec = ms / 1000;
    int min = sec / 60;
    int hr  = min / 60;

    min %= 60;

    sprintf(out, "%dh %dm", hr, min);
}

/* get_shell */
void get_shell(char *out) {
    char *com = getenv("COMSPEC");
    if (!com) com = "cmd.exe";
    strcpy(out, com);
}

/* get_disk */
void get_disk(char *out) {
    ULARGE_INTEGER free, total;

    if (GetDiskFreeSpaceExA("C:\\", &free, &total, NULL)) {
        unsigned long used = (total.QuadPart - free.QuadPart) / 1024 / 1024;
        unsigned long total_mb = total.QuadPart / 1024 / 1024;

        sprintf(out, "%lu MB / %lu MB", used, total_mb);
    } else {
        strcpy(out, "unknown");
    }
}

/* get_distro */
void get_distro(char *out) {
    OSVERSIONINFOEX info;
    ZeroMemory(&info, sizeof(info));
    info.dwOSVersionInfoSize = sizeof(info);

    GetVersionEx((OSVERSIONINFO*)&info);

    sprintf(out, "Windows (build %lu)", info.dwBuildNumber);
}