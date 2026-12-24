/*
 * WinDbg lecture part2 ep07 - multithreading problems (deadlock)
 *
 *   deadlockdemo.exe        transfer and audit take two locks in opposite
 *                           order and wait for each other forever (deadlock)
 *   deadlockdemo.exe fixed  both threads take the locks in the same order
 *   deadlockdemo.exe wait   homework: a hang without any lock
 */
#include <windows.h>
#include <stdio.h>
#include <string.h>

CRITICAL_SECTION g_account_lock;
CRITICAL_SECTION g_log_lock;
int g_balance = 1000;
int g_log_count = 0;

static DWORD WINAPI transfer(LPVOID param)
{
    (void)param;
    EnterCriticalSection(&g_account_lock);
    printf("[transfer] got account lock\n");
    Sleep(200);
    EnterCriticalSection(&g_log_lock);
    g_balance -= 100;
    g_log_count++;
    LeaveCriticalSection(&g_log_lock);
    LeaveCriticalSection(&g_account_lock);
    printf("[transfer] done\n");
    return 0;
}

static DWORD WINAPI audit(LPVOID param)
{
    (void)param;
    EnterCriticalSection(&g_log_lock);
    printf("[audit] got log lock\n");
    Sleep(200);
    EnterCriticalSection(&g_account_lock);
    printf("[audit] balance=%d log=%d\n", g_balance, g_log_count);
    LeaveCriticalSection(&g_account_lock);
    LeaveCriticalSection(&g_log_lock);
    printf("[audit] done\n");
    return 0;
}

static DWORD WINAPI audit_fixed(LPVOID param)
{
    (void)param;
    EnterCriticalSection(&g_account_lock);
    printf("[audit] got account lock\n");
    Sleep(200);
    EnterCriticalSection(&g_log_lock);
    printf("[audit] balance=%d log=%d\n", g_balance, g_log_count);
    LeaveCriticalSection(&g_log_lock);
    LeaveCriticalSection(&g_account_lock);
    printf("[audit] done\n");
    return 0;
}

/* ---- homework: "wait" mode ---- */
HANDLE g_start_event;

static DWORD WINAPI waiter(LPVOID param)
{
    (void)param;
    printf("[waiter] waiting for start signal\n");
    WaitForSingleObject(g_start_event, INFINITE);
    printf("[waiter] started\n");
    return 0;
}

static int run_wait(void)
{
    HANDLE th;

    printf("deadlockdemo pid %lu (wait)\n", GetCurrentProcessId());
    g_start_event = CreateEventW(NULL, TRUE, FALSE, NULL);
    th = CreateThread(NULL, 0, waiter, NULL, 0, NULL);
    printf("[main] waiting for waiter to finish\n");
    WaitForSingleObject(th, INFINITE);
    SetEvent(g_start_event);
    CloseHandle(th);
    CloseHandle(g_start_event);
    printf("all done\n");
    return 0;
}

int main(int argc, char **argv)
{
    HANDLE th[2];
    int fixed = (argc > 1 && strcmp(argv[1], "fixed") == 0);

    setvbuf(stdout, NULL, _IONBF, 0);
    if (argc > 1 && strcmp(argv[1], "wait") == 0)
        return run_wait();

    InitializeCriticalSection(&g_account_lock);
    InitializeCriticalSection(&g_log_lock);
    printf("deadlockdemo pid %lu%s\n", GetCurrentProcessId(), fixed ? " (fixed)" : "");

    th[0] = CreateThread(NULL, 0, transfer, NULL, 0, NULL);
    th[1] = CreateThread(NULL, 0, fixed ? audit_fixed : audit, NULL, 0, NULL);
    WaitForMultipleObjects(2, th, TRUE, INFINITE);

    printf("all done: balance=%d log=%d\n", g_balance, g_log_count);
    CloseHandle(th[0]);
    CloseHandle(th[1]);
    DeleteCriticalSection(&g_log_lock);
    DeleteCriticalSection(&g_account_lock);
    return 0;
}
