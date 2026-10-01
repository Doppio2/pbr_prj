#include <stdio.h>
#include <Assert.h>

// TODO(denis): should be in os layer.
#if defined(_WIN32)
#include <windows.h>
#elif defined(__linux__)
#include <sys/mman.h>
#endif

/* TODOLIST
   1. Simple Linear arena with 1 chunk.
       b. Write a scratch(???) arena or how it called. TempStart, TempEnd, ArenaGetPos and etc functions.
   2. Dynamic grow arena.        
*/

// While it's simple linear allocator we just need a MemorySize.
procedure Arena 
*arena_alloc(u64 memory_size)
{
    // I need a some cross-platfrom function for this.
    // Maybe MEM_RESERVE|MEM_COMMIT should be separated.
    // And maybe i just need a malloc() for more simplicity

    void *base;

    // TODO: Should be crosspaltform.
    // TODO: in future i need a some os header/library and use it instead code below.
    // Something like OSReserve
#if defined(_WIN32)
    // NOTE(denis): by default on windows VirtualAlloc with MEM_RESERVE|MEM_COMMIT init the memory by zeroes.
    base = VirtualAlloc(0, memory_size, 
                        MEM_RESERVE|MEM_COMMIT, PAGE_READWRITE);
#elif defined(__linux__) 
    base = mmap(0, memory_size, 
                PROT_READ | PROT_WRITE,
                MAP_PRIVATE | MAP_ANONYMOUS,
                -1, 0);
    if (base == MAP_FAILED) {
        perror("mmap failed");        // TODO: change perror later.

        return 0;
    }
#endif
    Arena *arena = (Arena *)base;

    arena->memory_size = memory_size;
    arena->base_pos = 0;
    arena->pos = sizeof(Arena);      // TODO: need macro for arena header size.

    return arena;
}

procedure void 
arena_free(Arena *arena)
{
    // TODO(denis): Check arguments later. 
    // Should be croffplatfrom OsRelease();
#if defined(_WIN32)
    VirtualFree(arena, 0, MEM_RELEASE);
#elif defined(__linux__) 
    if (munmap(arena, arena->memory_size) != 0) {
        perror("munmap failed");
    }
#endif
}

procedure void 
*arena_push(Arena *arena, u64 size, u64 align)
{
    u64 pos_old_aligned = AlignPow2(arena->pos, align);
    u64 pos_new = pos_old_aligned + size;

    void *result = 0;
    if(arena->memory_size >= pos_new)
    {
        result = (u8 *)arena + pos_old_aligned;
        arena->pos = pos_new;
    }
    else
    {
        // TODO(denis): Log here.
        Assert("Allocation Fail. Not enough memory." && false);
    }

    return result;
}

procedure void 
arena_pop_to(Arena *arena, u64 pos)
{
    pos = Max(sizeof(Arena), pos);
    u64 new_pos = pos - arena->base_pos;    // TODO(denis): i do not need this line.
    Assert(new_pos <= arena->pos);
    arena->pos = new_pos;
}

procedure void
arena_pop(Arena *arena, u64 memory_size)
{
    u64 pos_old = arena_get_pos(arena);
    u64 pos_new = pos_old;
    if(memory_size < pos_old)
    {
        pos_new = pos_old - memory_size;
        arena_pop_to(arena, pos_new);
    }
    else
    {
        // TODO: Log here.
        Assert("Could not pop the memory!" && false);
    }
}

procedure u64
arena_get_pos(Arena *arena)
{
    u64 result = arena->base_pos + arena->pos;

    return result;
}

procedure void 
arena_clear(Arena *arena)
{
    arena_pop_to(arena, 0);
}

procedure Temp_Arena
temp_arena_start(Arena *arena)
{
    u64 pos = arena_get_pos(arena);
    Temp_Arena temp = {arena, pos};
    return temp;
}

// TODO(denis): we need function, that will give use a local thread scratch arena.
procedure void 
temp_arena_end(Temp_Arena temp)
{
    arena_pop_to(temp.arena, temp.pos);
}
