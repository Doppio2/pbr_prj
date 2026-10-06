#include <windows.h>

procedure u64
locked_add_and_return_previous_value(u64 volatile *value, u64 addend)
{
    u64 result = InterlockedExchangeAdd64((volatile LONG64 *)value, addend);

    return result;
}

// NOTE(denis): learn how this works.
procedure DWORD WINAPI
worker_thread(void *lpParameter)
{
    Work_Queue *queue = (Work_Queue *)lpParameter;
    while(render_tile(queue)) {};
    return 0;
}

procedure void
create_work_thread(void *parameter)
{
    DWORD thread_id;
    HANDLE thread_handle = CreateThread(0, 0, worker_thread, parameter, 0, &thread_id);
    CloseHandle(thread_handle);
}

procedure u32
get_cpu_core_count(void)
{
    SYSTEM_INFO info;
    GetSystemInfo(&info);
    u32 result = info.dwNumberOfProcessors;

    return result;
}


