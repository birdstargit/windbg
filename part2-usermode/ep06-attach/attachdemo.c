/*
 * WinDbg lecture part2 ep06 - attaching to a running process
 *
 *   attachdemo.exe        worker thread runs 8 jobs, one per second.
 *                         It stops at job 5 and never finishes (the bug).
 *   attachdemo.exe spawn  starts a child process (for .childdbg)
 */
#include <windows.h>
#include <stdio.h>
#include <string.h>

volatile LONG g_config_loaded = 0;   /* nobody ever sets this to 1 */
volatile LONG g_jobs_done = 0;

static void wait_for_config(void)
{
    while (!g_config_loaded)
        Sleep(100);
}

static void process_job(int job)
{
    if (job == 5)
        wait_for_config();
    InterlockedIncrement(&g_jobs_done);
    printf("job %d done\n", job);
}

static DWORD WINAPI worker(LPVOID param)
{
    int job;
    (void)param;
    for (job = 1; job <= 8; job++) {
        process_job(job);
        Sleep(1000);
    }
    printf("all jobs done\n");
    return 0;
}

static int run_child(void)
{
    printf("[child] pid %lu started\n", GetCurrentProcessId());
    Sleep(500);
    printf("[child] done\n");
    return 0;
}

static int run_spawn(void)
{
    wchar_t path[MAX_PATH];
    wchar_t cmd[MAX_PATH + 16];
    STARTUPINFOW si = { sizeof(si) };
    PROCESS_INFORMATION pi;

    GetModuleFileNameW(NULL, path, MAX_PATH);
    swprintf(cmd, MAX_PATH + 16, L"\"%s\" child", path);
    printf("[parent] pid %lu, starting child\n", GetCurrentProcessId());
    if (!CreateProcessW(NULL, cmd, NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi)) {
        printf("[parent] CreateProcess failed: %lu\n", GetLastError());
        return 1;
    }
    WaitForSingleObject(pi.hProcess, INFINITE);
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);
    printf("[parent] child finished\n");
    return 0;
}

int main(int argc, char **argv)
{
    HANDLE th;

    setvbuf(stdout, NULL, _IONBF, 0);
    if (argc > 1 && strcmp(argv[1], "child") == 0)
        return run_child();
    if (argc > 1 && strcmp(argv[1], "spawn") == 0)
        return run_spawn();

    printf("attachdemo pid %lu\n", GetCurrentProcessId());
    printf("press Enter to quit\n");
    th = CreateThread(NULL, 0, worker, NULL, 0, NULL);
    getchar();
    printf("jobs done: %ld\n", g_jobs_done);
    if (th)
        CloseHandle(th);
    return 0;
}
