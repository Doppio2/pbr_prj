/*
------------------------------------------------------
This is the approach of the arena allocator: take the absurdly simple linear allocator, which offers lightning fast allocation and deallocation, eliminating per-allocation freeing requirements, first being proved out by the stack, and make that a formal allocator concept—the “arena”. 
Usage code can make as many arenas as necessary, and choose them at will for specific allocations.
------------------------------------------------------
*/

/*
  TODO: 
    1. The general functions and macros move to different file.
    2. Remove old comments and TODO's 
    3. Add get_scratch arena functionalty.
*/

#if !defined BASE_ARENA_ALLOCATOR_H
#define BASE_ARENA_ALLOCATOR_H

// Macro helpers for pushing onto arena.
/* NOTE(denis): The PushArena macro helpers are structured by 2 categories.
   1. By Aligned (auto or manual).
   2. By initialization.

   By default all zero init.
   
   NOTE(denis): 
   by default on windows VirtualAlloc with MEM_RESERVE|MEM_COMMIT fill the memory by zeroes.
   And probably same on linux with mmap.
   So NoZero's macros are useless.
   Buy if i want separetly call the MEM_COMMIT and MEM_RESERVE i need this.
*/
// TODO(denis): add arena prefix to all of it.
#define arena_push_zero(arena, size, align) memory_zero(arena_push((arena), (size), (align)), size)

#define push_array_no_zero_aligned(arena, type, count, align) (type*)arena_push((arena), sizeof(type)*(count), (align))
#define push_array_aligned(arena, type, count, align) (type*)arena_push_zero(arena, sizeof(type)*(count), align)
#define push_array_no_zero(arena, type, count) push_array_no_zero_aligned(arena, type, count, Max(DefaultAlign, AlignOf(type)))
#define push_array(arena, type, count) push_array_aligned(arena, type, count, Max(DefaultAlign, AlignOf(type)))

// NOTE(denis): probably i can just use PushArray thing with count = 1. So i can remove line down.
#define push_struct_no_zero_aligned(arena, type, align) (type*)arena_push((arena), sizeof(type), (align))
#define push_struct_aligned(arena, type, align) (type*)arena_push_zero(arena, sizeof(type), align)
#define push_struct_no_zero(arena, type) push_struct_no_zero_aligned(arena, type, Max(DefaultAlign, AlignOf(type)))
#define push_struct(arena, type) push_struct_aligned(arena, type, Max(DefaultAlign, AlignOf(type)))

// -- Simple arena allocator without growing--.
typedef struct Arena 
{
    u64 memory_size;      
    // NOTE(denis): do i need a field for filled memory???
    u64 base_pos;         // NOTE(denis): Not sure, that i need it for a simple linear allocator.
    u64 pos;
} Arena;

// TODO(denis):
typedef struct Temp_Arena
{
    Arena *arena; 
    u64 pos;
} Temp_Arena;

// -- Arena globals settings.--.
// TODO: Figure out what is reserve size and commit size.
// Foreawhile i just use MEM_RESERVE|MEM_COMMIT and i don't need reserve and commit memory.
global_var u64 ArenaDefaultSize = Kilobytes(64); 
global_var u64 LargeArenaDefaultSize = Megabytes(64); 
global_var u64 DefaultAlign = 8;                     // We can take dafult align as 8 or 16. It does not matter. 

// -- Create or destroy a 'stack' - an "arena" --.
procedure Arena *arena_alloc(u64 memory_size);
procedure void arena_free(Arena *arena);

// -- Push some bytes onto the 'stack' - the way to allocate -- .
procedure void *arena_push(Arena *arena, u64 size, u64 align);

// 2 Ways to free:
// Roll the arena state back by the position.
procedure void arena_pop_to(Arena *arena, u64 pos); 
// Pop some bytes off the 'stack'.
procedure void arena_pop(Arena *arena, u64 size);

// Get the # of bytes currently allocated.
procedure u64 arena_get_pos(Arena *arena);

// Also some useful popping helpers:
// Set arena state to the zero.
procedure void arena_clear(Arena *arena);                  

// -- Temp arenas--.
procedure Temp_Arena temp_arena_start(Arena *arena); 
procedure void temp_arena_end(Temp_Arena temp);

#endif // arena_allocator.h
