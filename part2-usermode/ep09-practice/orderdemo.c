/*
 * WinDbg lecture part2 ep09-ep10 - user-mode practice
 *
 *   orderdemo.exe a    batch a: 200 orders, prints the total
 *   orderdemo.exe b    batch b: 200 orders
 *   orderdemo.exe c    batch c: 200 orders, then saves the report
 *
 * orderdemo_fixed.exe is the same source built with /DORDERDEMO_FIXED.
 * (The name is not FIXED: windows.h already has a type named FIXED.)
 */
#define _CRT_SECURE_NO_WARNINGS
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ORDER_COUNT 200
#define PRICE       1000
#define LABEL_SIZE  32
#define EXPECTED    357300

typedef struct { int id; const char *name; } CUSTOMER;
typedef struct { int id; int customer_id; int qty; int price; } ORDER;

static CUSTOMER g_customers[] = {
    { 1, "Kim" }, { 2, "Lee" }, { 3, "Park" }, { 4, "Choi" }, { 5, "Jung" },
    { 6, "Hajesoft International Trading" },
};
#define CUSTOMER_COUNT (sizeof(g_customers) / sizeof(g_customers[0]))

static ORDER g_orders[ORDER_COUNT];
static int g_discount = 0;
static long long g_total = 0;
CRITICAL_SECTION g_report_lock;
CRITICAL_SECTION g_log_lock;

static void load_config(void)
{
#ifdef ORDERDEMO_FIXED
    const wchar_t *path = L"C:\\Lab\\part2\\ep09\\orders.ini";
#else
    const wchar_t *path = L"C:\\Lab\\part2\\ep09\\order.ini";
#endif
    char buf[64] = { 0 };
    DWORD n = 0;
    HANDLE h = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ, NULL,
                           OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (h == INVALID_HANDLE_VALUE) {
        printf("[config] not found, discount = 0%%\n");
        return;
    }
    ReadFile(h, buf, sizeof(buf) - 1, &n, NULL);
    CloseHandle(h);
    if (strncmp(buf, "discount=", 9) == 0)
        g_discount = atoi(buf + 9);
    printf("[config] discount = %d%%\n", g_discount);
}

static void make_orders(char batch)
{
    int i;
    for (i = 0; i < ORDER_COUNT; i++) {
        g_orders[i].id = i + 1;
        g_orders[i].customer_id = (i % 5) + 1;
        g_orders[i].qty = (i % 3) + 1;
        g_orders[i].price = PRICE;
    }
    if (batch == 'a') {
        g_orders[136].qty = -3;          /* order 137 */
        g_orders[187].customer_id = 6;   /* order 188 */
    }
    if (batch == 'b')
        g_orders[150].customer_id = 9;   /* order 151 */
}

static CUSTOMER *find_customer(int id)
{
    size_t i;
    for (i = 0; i < CUSTOMER_COUNT; i++)
        if (g_customers[i].id == id)
            return &g_customers[i];
    return NULL;
}

static char *make_label(const CUSTOMER *c)
{
#ifdef ORDERDEMO_FIXED
    size_t size = strlen(c->name) + 16;
#else
    size_t size = LABEL_SIZE;
#endif
    char *label = (char *)malloc(size);
    sprintf(label, "[%d] %s", c->id, c->name);
    return label;
}

static void process_order(const ORDER *o)
{
    CUSTOMER *c = find_customer(o->customer_id);
    char *label;
    long long amount;

#ifdef ORDERDEMO_FIXED
    if (c == NULL || o->qty <= 0) {
        printf("[skip] order %d\n", o->id);
        return;
    }
#endif
    label = make_label(c);
    amount = (long long)o->qty * o->price * (100 - g_discount) / 100;
    g_total += amount;
    if (o->id % 50 == 0)
        printf("  order %d done  %s\n", o->id, label);
    free(label);
}

static DWORD WINAPI save_thread(LPVOID param)
{
    (void)param;
    EnterCriticalSection(&g_report_lock);
    printf("[save] writing report\n");
    Sleep(200);
    EnterCriticalSection(&g_log_lock);
    printf("[save] report saved\n");
    LeaveCriticalSection(&g_log_lock);
    LeaveCriticalSection(&g_report_lock);
    return 0;
}

static DWORD WINAPI log_thread(LPVOID param)
{
    (void)param;
#ifdef ORDERDEMO_FIXED
    EnterCriticalSection(&g_report_lock);
    printf("[log] writing log\n");
    Sleep(200);
    EnterCriticalSection(&g_log_lock);
#else
    EnterCriticalSection(&g_log_lock);
    printf("[log] writing log\n");
    Sleep(200);
    EnterCriticalSection(&g_report_lock);
#endif
    printf("[log] log saved\n");
    LeaveCriticalSection(&g_report_lock);
    LeaveCriticalSection(&g_log_lock);
    return 0;
}

static void save_report(void)
{
    HANDLE th[2];
    th[0] = CreateThread(NULL, 0, save_thread, NULL, 0, NULL);
    th[1] = CreateThread(NULL, 0, log_thread, NULL, 0, NULL);
    WaitForMultipleObjects(2, th, TRUE, INFINITE);
    CloseHandle(th[0]);
    CloseHandle(th[1]);
}

int main(int argc, char **argv)
{
    char batch = (argc > 1) ? argv[1][0] : 'a';
    int i;

    setvbuf(stdout, NULL, _IONBF, 0);
    InitializeCriticalSection(&g_report_lock);
    InitializeCriticalSection(&g_log_lock);
#ifdef ORDERDEMO_FIXED
    printf("orderdemo (fixed) pid %lu, batch %c\n", GetCurrentProcessId(), batch);
#else
    printf("orderdemo pid %lu, batch %c\n", GetCurrentProcessId(), batch);
#endif

    load_config();
    make_orders(batch);
    for (i = 0; i < ORDER_COUNT; i++)
        process_order(&g_orders[i]);

    if (batch == 'a')
        printf("total = %lld (expected = %d)\n", g_total, EXPECTED);
    if (batch == 'c')
        save_report();
    printf("done\n");
    return 0;
}
