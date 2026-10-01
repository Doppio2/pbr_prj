// note include it??
#include <malloc.h>

// TODO(denis): Maybe this should be a macro.
procedure void 
*memory_alloc(Allocator *allocator, u64 size)
{
    void *result;

    switch(allocator->type)
    {
        case Allocator_Type_MALLOC:
        {
            result = malloc(size);
        } break;
        case Allocator_Type_ARENA:
        {
            result = push_array(allocator->use.arena, u8, size);
        } break;
        //case ALLOCATOR_TYPE_HEAP:
        //{
        //    Result = HeapAlloc()
        //}
        default:
        {
            // TODO(denis): make default allocator.
        } break;
    }

    return result;
}
