procedure void 
thread_context_init(Thread_Context *thread_context)
{
    thread_context->scratch_arenas[0] = arena_alloc(ArenaDefaultSize);
    thread_context->scratch_arenas[1] = arena_alloc(ArenaDefaultSize);
}

procedure void 
thread_context_select(Thread_Context *thread_context)
{
    thread_context_local = thread_context;
}

procedure Thread_Context 
*thread_context_get_current_context()
{
    return thread_context_local;
}

// NOTE(denis) now we have only one thread and two arenas in it.
// But it just a basis.
    procedure Arena 
*thread_context_get_scratch(Arena **conflicts, U64 count)
{
    Arena *result = 0;

    Thread_Context *thread_context = thread_context_get_current_context();
    Arena **arena_ptr = thread_context->scratch_arenas;

    for(U64 i = 0; 
        i < ArrayCount(thread_context->scratch_arenas); 
        i++, arena_ptr += 1)
    {
        Arena **conflict_ptr = conflicts;
        B32 has_conflict = 0;

        for(U64 j = 0; 
            j < count; 
            j++, conflict_ptr += 1)
        {
            if(*arena_ptr == *conflict_ptr)
            {
                has_conflict = 1;
                break;
            }
        }

        if(!has_conflict)
        {
            result = *arena_ptr;
            break;
        }
    }

    // NOTE(denis): If both arenas are used, maybe i wanna to Assert it. 
    // Don't know.

    // NOTE(denis): do i need Assert, if anyway i get like Assert in base_arena.c

    return result;
}
