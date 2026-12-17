// excdemo.c - WinDbg lecture, part 2 episode 3
// Build: build.bat (x64 Native Tools Command Prompt for VS)
//
// Two exceptions: a divide by zero that the program handles itself
// (__try/__except), and a NULL pointer access that nobody handles.
// See first chance / second chance, sx settings, .exr and !analyze.

#include <stdio.h>
#include <string.h>
#include <windows.h>

typedef struct _USER {
    int id;                    // +0x00
    char name[16];             // +0x04
    int score;                 // +0x14
} USER;

USER g_users[3] = { { 1, "kim", 80 }, { 2, "lee", 90 }, { 3, "park", 70 } };

__declspec(noinline) int average(int total, int count)
{
    return total / count;              // count == 0 -> divide by zero
}

__declspec(noinline) int safe_average(int total, int count)
{
    int result = -1;
    __try {
        result = average(total, count);
    } __except (GetExceptionCode() == EXCEPTION_INT_DIVIDE_BY_ZERO
                ? EXCEPTION_EXECUTE_HANDLER : EXCEPTION_CONTINUE_SEARCH) {
        printf("  (divide by zero handled)\n");
    }
    return result;
}

__declspec(noinline) USER *find_user(const char *name)
{
    for (int i = 0; i < 3; i++)
        if (strcmp(g_users[i].name, name) == 0)
            return &g_users[i];
    return NULL;                       // not found
}

__declspec(noinline) void add_score(const char *name, int delta)
{
    USER *u = find_user(name);
    u->score += delta;                 // bug: u can be NULL
    printf("%s: score = %d\n", name, u->score);
}

int main(void)
{
    printf("average(240, 3) = %d\n", safe_average(240, 3));
    printf("average(0, 0)   = %d\n", safe_average(0, 0));

    add_score("lee", 5);
    add_score("choi", 5);              // not in the list -> crash
    printf("done\n");
    return 0;
}
