// apidemo.c - WinDbg lecture, part 2 episode 5
// Build: build.bat (x64 Native Tools Command Prompt for VS)
//
// The program writes a log file and then tries to read its settings
// file. build.bat puts app.ini next to the exe, but the program reports
// "config not found". Find out why by stopping inside the Windows API
// (KERNELBASE!CreateFileW), where only public symbols exist.

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LOG_PATH    L"C:\\Lab\\part2\\ep05\\apidemo.log"
#define CONFIG_PATH L"C:\\Lab\\part2\\ep05\\config\\app.ini"

__declspec(noinline) void write_log(const char *text)
{
    HANDLE h = CreateFileW(LOG_PATH, GENERIC_WRITE, 0, NULL,
                           CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
    if (h == INVALID_HANDLE_VALUE)
        return;
    DWORD written = 0;
    WriteFile(h, text, (DWORD)strlen(text), &written, NULL);
    CloseHandle(h);
}

__declspec(noinline) int load_config(void)
{
    char buf[64] = { 0 };
    DWORD read = 0;
    HANDLE h = CreateFileW(CONFIG_PATH, GENERIC_READ, FILE_SHARE_READ, NULL,
                           OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (h == INVALID_HANDLE_VALUE)
        return 0;                      // no reason is reported
    ReadFile(h, buf, sizeof(buf) - 1, &read, NULL);
    CloseHandle(h);

    const char *p = strstr(buf, "level=");
    return p ? atoi(p + 6) : 0;
}

int main(void)
{
    write_log("apidemo started\r\n");
    int level = load_config();
    if (level == 0)
        printf("config not found, using default level 1\n");
    else
        printf("level = %d\n", level);
    return 0;
}
