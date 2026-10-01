#if !defined(_BASE_THREAD_H)
#define _BASE_THREAD_H

typedef struct Thread_Context
{
  Arena *scratch_arenas[2];
} Thread_Context;

THREAD_LOCAL Thread_Context *thread_context_local = 0; 

#define scratch_start(conflicts, count) (temp_arena_start(thread_context_get_scratch(conflicts, count)))
#define scratch_end(scratch) (temp_arena_end(scratch))

// NOTE(denis) for now we don't have list conflitcs and stuff.
procedure void thread_context_init(Thread_Context *thread_context);
procedure void thread_context_select(Thread_Context *thread_context);
procedure Arena *thread_context_get_scratch(Arena **conflicts, u64 count);

#endif
