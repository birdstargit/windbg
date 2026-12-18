// conddemo.c - WinDbg lecture, part 2 episode 4
// Build: build.bat (x64 Native Tools Command Prompt for VS)
//
// 1000 items are processed one by one. Two of them have a negative
// price, so the total is wrong. A plain breakpoint would stop 1000
// times; find the bad items with conditional breakpoints, hit counts,
// logging breakpoints and a command script instead.

#include <stdio.h>

#define COUNT 1000

typedef struct _ITEM {
    int id;                    // +0x0
    int qty;                   // +0x4
    int price;                 // +0x8
} ITEM;

ITEM g_items[COUNT];
long long g_total;

__declspec(noinline) void load_items(void)
{
    for (int i = 0; i < COUNT; i++) {
        g_items[i].id = i + 1;
        g_items[i].qty = 1 + i % 5;
        g_items[i].price = 100 + (i * 37) % 900;
    }
    g_items[637].price = -5000;        // corrupted record (id 638)
    g_items[901].price = -120;         // corrupted record (id 902)
}

__declspec(noinline) void process_item(const ITEM *it)
{
    long long amount = (long long)it->qty * it->price;
    g_total += amount;
}

int main(void)
{
    load_items();
    for (int i = 0; i < COUNT; i++)
        process_item(&g_items[i]);
    printf("processed %d items, total = %lld\n", COUNT, g_total);
    return 0;
}
