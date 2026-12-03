#include <windows.h>
#include <stdarg.h>
#include <stdio.h>
#include "diag.h"

#ifdef UZ_DIAG
void uz_log(const char *format, ...) {
    char path[MAX_PATH + 32] = {};
    if (!GetTempPathA(MAX_PATH, path)) return;
    lstrcatA(path, "uzbek-new-diag.log");
    char exe[MAX_PATH] = {};
    GetModuleFileNameA(nullptr, exe, MAX_PATH - 1);
    const char *name = strrchr(exe, '\\');
    FILE *file = fopen(path, "a");
    if (!file) return;
    fprintf(file, "%lu %s[%lu] ", GetTickCount(), name ? name + 1 : exe, GetCurrentProcessId());
    va_list args;
    va_start(args, format);
    vfprintf(file, format, args);
    va_end(args);
    fputc('\n', file);
    fclose(file);
}
#endif
