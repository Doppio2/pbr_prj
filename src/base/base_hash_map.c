procedure void hash_map_set_(Arena *arena,
                             Hash_Map *hash_map,
                             void *key, void *value)
{
    U32 hash_value = (U32)hash_calc(key, hash_map->key_size);
    U32 hash_slot = hash_value & (ArrayCount(hash_map->hash_nodes) - 1);
    Assert(hash_slot < ArrayCount(hash_map->hash_nodes));

    Hash_Node *node = hash_slot + hash_map->hash_nodes;
    do
    {
        // If slot is null.
        // NOTE(denis): will not work if we want to push 0 key and value.
        if(arena && node->key == 0 && node->value == 0)
        {
            // NOTE(denis): i don't know sholud we copy key and value or no
            // Foreawhile we will copy it.
            // NOTE(denis): we not create a data for key and value on arena.
            node->key = (void*)push_array(arena, U8, hash_map->key_size);
            node->value = (void*)push_array(arena, U8, hash_map->value_size);
            memory_copy(node->key, key, hash_map->key_size);
            memory_copy(node->value, value, hash_map->value_size);

            break;
        }

        // If we already have the same key, just copy new values.
        if(arena && memory_compare(key, node->key, hash_map->key_size) == 0)
        {
            memory_copy(node->key, key, hash_map->key_size);
            memory_copy(node->value, value, hash_map->value_size);
            break;
        }

        // If there is a collision, just continue list.
        if(arena && !node->next_in_hash_map)
        {
            Hash_Node *new_node = push_struct(arena, Hash_Node);
            new_node->key = (void*)push_array(arena, U8, hash_map->key_size);
            new_node->value = (void*)push_array(arena, U8, hash_map->value_size);
            memory_copy(new_node->key, key, hash_map->key_size);
            memory_copy(new_node->value, value, hash_map->value_size);
            // TODO(denis): i am not sure, that i need to save hash value here.
            new_node->next_in_hash_map = 0;
            
            node->next_in_hash_map = new_node;

            break;
        }
        node = node->next_in_hash_map; 

    } while(node);
}

// NOTE(denis): Should i let like create if does'not exist???.
procedure Get_Result hash_map_get_(Hash_Map *hash_map, void *key, B32 copy_result)
{
    Get_Result result = {0};

    U32 hash_value = (U32)hash_calc(key, hash_map->key_size);
    U32 hash_slot = hash_value & (ArrayCount(hash_map->hash_nodes) - 1);

    Hash_Node *node = hash_slot + hash_map->hash_nodes;
    do
    {
        if(memory_compare(key, node->key, hash_map->key_size) == 0)
        {
            // Found our key.
            if(copy_result)
            {
                memory_copy(&result.value, node->value, hash_map->value_size);
            }
            else
            {
                result.value = node->value;
            }
            result.is_found = true;
            break;
        }
        node = node->next_in_hash_map; 

    } while(node);

    return result;
}


