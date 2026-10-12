#if !defined BASE_HASH_MAP_H
#define BASE_HASH_MAP_H

// For testing right now.
#define HASH_NODES_COUNT 4096
#define hash_map_init(hash_map, key_type, value_type) (hash_map_init_((hash_map), sizeof(key_type), sizeof(value_type)))
// TODO(denis): BETTER HASH FUNCTION!!!!
#define hash_calc(data, size) (fnv_1a((data), (size)))

#define hash_map_get(hash_map, key) (hash_map_get_((hash_map), (void*)(key), false))
#define hash_map_set(arena, hash_map, key, value) (hash_map_set_((arena), (hash_map), (void*)(key), (void*)(value)))
#define hash_map_value(find_result, type) ((*((type*)(find_result).value)))

typedef struct Hash_Node
{
    void *key;
    void *value;
    Hash_Node *next_in_hash_map;
} Hash_Node;

// NOTE(denis): i don't know, should i store arena in here or leave it without it.
// And directly pass arena in a every call of insert.
typedef struct Hash_Map
{
    U64 key_size;
    U64 value_size;
    U64 hash_nodes_count;
    Hash_Node hash_nodes[HASH_NODES_COUNT];     // Should i alloc it on arena??
} Hash_Map;

typedef struct Get_Result
{
    void *value;
    B32 is_found;
} Get_Result;

inline procedure U64 fnv_1a(void *data, U64 size)
{
    U8 *bytes = (U8 *)data;

    // Offset basis.
    U64 hash = 14695981039346656037ULL;

    for Index(index, size)
    {
        hash = hash ^ bytes[index];
        hash = hash * 1099511628211ULL;
    }

    return hash;
}

inline procedure void hash_map_init_(Hash_Map *hash_map, U64 key_size, U64 value_size)
{
    hash_map->key_size = key_size;
    hash_map->value_size = value_size;
}

procedure Get_Result hash_map_get_(Hash_Map *hash_map, void *key, B32 copy_result);
procedure void hash_map_set_(Arena *arena, Hash_Map *hash_map, void *key, void *value);

#endif 
