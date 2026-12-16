// memdemo.c - WinDbg lecture, part 2 episode 2
// Build: build.bat (x64 Native Tools Command Prompt for VS)
//
// Three accounts in a linked list. Renaming account 2 corrupts its
// balance: strcpy writes past name[8] into balance. Find out with
// d*, dt, dx and a data breakpoint (ba).

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <wchar.h>

typedef struct _ACCOUNT {
    int id;                    // +0x00
    char name[8];              // +0x04
    unsigned int balance;      // +0x0c
    wchar_t nick[6];           // +0x10
    struct _ACCOUNT *next;     // +0x20
} ACCOUNT;                     // size 0x28

ACCOUNT g_accounts[3];
ACCOUNT *g_head;

__declspec(noinline) void init_accounts(void)
{
    static const char *names[3] = { "kim", "lee", "park" };
    static const wchar_t *nicks[3] = { L"sun", L"moon", L"star" };

    for (int i = 0; i < 3; i++) {
        g_accounts[i].id = i + 1;
        strcpy(g_accounts[i].name, names[i]);
        g_accounts[i].balance = (i + 1) * 1000;
        wcscpy(g_accounts[i].nick, nicks[i]);
        g_accounts[i].next = (i < 2) ? &g_accounts[i + 1] : NULL;
    }
    g_head = &g_accounts[0];
}

__declspec(noinline) void rename_account(ACCOUNT *acct, const char *new_name)
{
    strcpy(acct->name, new_name);   // bug: no length check
}

__declspec(noinline) void print_all(void)
{
    for (ACCOUNT *a = g_head; a != NULL; a = a->next)
        printf("account %d: %-8.8s balance = %u\n", a->id, a->name, a->balance);
}

int main(void)
{
    init_accounts();
    print_all();

    printf("-- rename account 2 --\n");
    rename_account(&g_accounts[1], "leejaehyun");
    print_all();
    return 0;
}
