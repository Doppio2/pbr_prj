#if !defined BASE_MEMORY_H
#define BASE_MEMORY_H

// TODO(denis): 

typedef enum Allocator_Type 
{
    Allocator_Type_MALLOC,     // The default one.
    Allocator_Type_ARENA,
    Allocator_Type_HEAP,
} Allocator_Type;

typedef struct Allocator 
{
    Allocator_Type type;
    union {
        Arena *arena;
        // CUSTOM HEAP ALLOCATOR
    } use;    // NOTE(denis): i don't know how to call this.
} Allocator;

// TODO(denis): i don't know, how default allocator should look.
// So now it's just a global_var.
// Now default is malloc. In future i wanna my own HEAP linear allocator.
global_var Allocator default_allocator_instanse = {0};
#define DEFAULT_ALLOCATOR (&default_allocator_instanse)

#endif
