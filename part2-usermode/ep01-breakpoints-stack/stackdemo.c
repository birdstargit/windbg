// stackdemo.c - WinDbg lecture, part 2 episode 1
// Build: build.bat (x64 Native Tools Command Prompt for VS)

#include <windows.h>
#include <stdio.h>

typedef struct _ORDER {
    int id;
    int quantity;
    int unit_price;
} ORDER;

__declspec(noinline) int apply_discount(int total, int percent)
{
    int discount = total * percent / 100;
    return total - discount;
}

__declspec(noinline) int compute_total(const ORDER *order)
{
    int total = order->quantity * order->unit_price;
    if (order->quantity >= 10)
        total = apply_discount(total, 10);
    return total;
}

static DWORD WINAPI worker(LPVOID param)
{
    HANDLE done = (HANDLE)param;
    WaitForSingleObject(done, INFINITE);
    return 0;
}

int main(void)
{
    ORDER orders[3] = { { 1, 2, 500 }, { 2, 12, 300 }, { 3, 5, 1000 } };
    HANDLE done = CreateEventW(NULL, TRUE, FALSE, NULL);
    HANDLE thread = CreateThread(NULL, 0, worker, done, 0, NULL);

    for (int i = 0; i < 3; i++) {
        int total = compute_total(&orders[i]);
        printf("order %d: total = %d\n", orders[i].id, total);
    }

    SetEvent(done);
    WaitForSingleObject(thread, INFINITE);
    CloseHandle(thread);
    CloseHandle(done);
    return 0;
}
