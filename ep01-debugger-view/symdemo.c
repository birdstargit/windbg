// symdemo.c - WinDbg lecture, episode 1
// Build: build.bat (x64 Native Tools Command Prompt for VS)

#include <stdio.h>

__declspec(noinline) int add(int a, int b)
{
    return a + b;
}

int main(void)
{
    int r = add(3, 4);
    printf("%d\n", r);
    return 0;
}
