/*
 * WinDbg lecture part2 ep08 - finding heap corruption
 *
 *   heapdemo.exe       copies a long message into a 32-byte heap buffer.
 *                      The program crashes later, in free(), far from the bug.
 *   heapdemo.exe uaf   homework: writes to a buffer after freeing it
 *
 * Turn page heap on with pageheap_on.bat (as administrator) to catch
 * the bad write at the moment it happens.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUF_SIZE 32

static char *copy_message(const char *msg)
{
    char *buf = (char *)malloc(BUF_SIZE);
    strcpy(buf, msg);
    return buf;
}

static int run_uaf(void)
{
    char *p = copy_message("hello");
    printf("[uaf] %s\n", p);
    free(p);
    p[0] = 'X';
    printf("[uaf] done\n");
    return 0;
}

int main(int argc, char **argv)
{
    char *a, *b, *c;

    setvbuf(stdout, NULL, _IONBF, 0);
    if (argc > 1 && strcmp(argv[1], "uaf") == 0)
        return run_uaf();

    a = copy_message("hello");
    b = copy_message("this message is much longer than thirty-two bytes and keeps going");
    c = copy_message("next");
    printf("a = %s\n", a);
    printf("c = %s\n", c);

    free(a);
    free(b);
    free(c);
    printf("done\n");
    return 0;
}
