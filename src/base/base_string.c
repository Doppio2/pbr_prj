#include <string.h>

// Cause we use strlen, it's should be null terminated, cause we use strlen().
// Or we can manually create a string without strlen.
procedure String string_make(char *data)
{
    String result = {0};
    result.data = (U8 *)data;
    result.len = strlen(data);

    return result;
}

procedure String string_make_len(U8 *data, U64 len)
{
    String result = {data, len};

    return result;
}

// It's more like create string from existring one.
procedure String string_copy(Arena *arena, String source)
{
    String result = {0};
    result.len = source.len;
    result.data = push_array_no_zero(arena, U8, result.len);
    memory_copy(result.data, source.data, source.len);

    // I don't mind if it has a null terminator or not.

    return result;
}

procedure String char_to_string(Arena *arena, char ch) 
{
    String result = {0};
    result.len = 1;
    result.data = push_array_no_zero(arena, U8, result.len);
    result.data[0] = (U8)ch;

    return result;
}

// Get c friendly string.
procedure String string_to_c_style(Arena *arena, String string)
{
    String result = {0};
    result.len = string.len;
    result.data = push_array_no_zero(arena, U8, result.len + 1);
    memory_copy(result.data, string.data, string.len);
    result.data[result.len] = 0;

    return result;
}

// Character operations.
procedure B32 char_is_space(U8 ch)
{
    return (ch == ' ' || ch == '\n' || ch == '\t' || 
            ch == '\r' || ch == '\f' || ch == '\v');
}

procedure B32 char_is_upper(U8 ch)
{
    return ('A' <= ch && ch <= 'Z');
}

procedure B32 char_is_lower(U8 ch)
{
    return ('a' <= ch && ch <= 'z');
}

procedure B32 char_is_alpha(U8 ch)
{
    return (char_is_upper(ch) || char_is_lower(ch));
}

procedure B32 char_is_slash(U8 ch)
{
    return (ch == '/' || ch == '\\');
}

procedure B32 char_is_digit(U8 ch, U32 base)
{
    B32 result = 0;

    if(0 < base && base <= 16)
    {
        U8 value = char_to_integer_table[ch];
        if(value < base)
        {
            result = 1;
        }
    }

    return result;
}

procedure U8 lower_from_char(U8 ch)
{
    if(char_is_upper(ch))
    {
        ch += ('a' - 'A');
    }

    return ch;
}

procedure U8 upper_from_char(U8 ch)
{
    if(char_is_lower(ch))
    {
        ch += (U8)('A' - 'a');
    }

    return ch;

}

// NOTE(denis): all slashes is '/'
procedure U8 normalize_slash_from_char(U8 ch)
{
    if(char_is_slash(ch))
    {
        ch = '/';
    }

    return ch;
}

// Base string operations.
// NOTE(denis):Slow way to append strings ot each other.
procedure String string_append(Arena *arena, String a, String b)
{
    String string = {0};

    size_t len = a.len + b.len;
    U8 *data = push_array_no_zero(arena, U8, len);

    memory_copy(data, a.data, a.len);
    memory_copy(data+a.len, b.data, b.len);

    string.data = data;
    string.len = len;

    return string;
}

procedure void string_chop_right(String *string, size_t n)
{
    if(string->len < n) n = string->len;
    string->len -= n;
}

procedure void string_chop_left(String *string, size_t n)
{
    if(string->len < n) n = string->len;
    string->len -= n;
    string->data += n;
}

// Trim.
procedure void string_trim_left(String *string)
{
    while(string->len > 0 && isspace(string->data[0]))
    {
        string_chop_left(string, 1);
    }
}

procedure void string_trim_right(String *string)
{
    while(string->len > 0 && isspace(string->data[string->len-1]))
    {
        string_chop_right(string, 1);
    }
}

procedure void string_trim(String *string)
{
    string_trim_left(string);
    string_trim_right(string);
}

// Comperison.
// NOTE(denis): strict comparison.
// Maybe i will write a some version of function with different flags.

// Like:
// string_compare

procedure B32 string_equal(String a, String b)
{
    if(a.len != b.len)
    {
        return 0;
    }

    return memory_match(a.data, b.data, a.len);
}

// NOTE(denis): i suppose i can make it faster.
procedure B32 string_equal_no_case(String a, String b)
{
    B32 result = 1;

    if(a.len != b.len)
    {
        result = 0;
    }
    else
    {
        for Index(index, a.len)
        {
            U8 a_ch = upper_from_char(a.data[index]);
            U8 b_ch = upper_from_char(b.data[index]);

            if(a_ch != b_ch)
            {
                result = 0;
                break;
            }
        }
    }

    return result;
}

procedure int string_compare(String a, String b)
{
    Assert("NOT FINISHED" && false);
}

procedure int string_compare_no_case(String a, String b)
{
    Assert("NOT FINISHED" && false);
}

// String List functions.
procedure String_Node
*string_list_push_node(String_List *list,
                       String_Node *node)
{
    SingleLinkedListPush(list->head, list->tail, node);
    list->node_count += 1;
    list->total_len += node->string.len;

    return node;
}

procedure String_Node
*string_list_push_node_set_string(String_List *list,
                                  String_Node *node,
                                  String string)
{
    SingleLinkedListPush(list->head, list->tail, node);
    list->node_count += 1;
    list->total_len += string.len;
    node->string = string;

    return node;
}

procedure String_Node
*string_list_push_node_front(String_List *list,
                             String_Node *node)
{
    SingleLinkedListPushFront(list->head, list->tail, node);
    list->total_len += node->string.len;
    list->node_count += 1;

    return node;
}

procedure String_Node
*string_list_push_node_set_string_front(String_List *list,
                                        String_Node *node,
                                        String string)
{

    SingleLinkedListPushFront(list->head, list->tail, node);
    list->total_len += string.len;
    list->node_count += 1;
    node->string = string;

    return node;
}

// NOTE(denis): give opportunity pass the allocator structure.
// I am not sure, that i will use arena everywhere.
procedure String_Node
*string_list_push(Arena *arena,
                  String_List *list,
                  String string)
{
    String_Node *node = push_struct_no_zero(arena, String_Node);
    string_list_push_node_set_string(list, node, string);

    return node;
}

procedure String_Node
*string_list_push_front(Arena *arena,
                        String_List *list,
                        String string)
{
    String_Node *node = push_struct_no_zero(arena, String_Node);
    string_list_push_node_set_string_front(list, node, string);

    return node;
}

procedure String
string_list_join(Arena *arena,
                 String_List *list, 
                 String_Join *optional_params)
{
    String_Join join = {0};

    if(optional_params != 0)
    {
        memory_copy_struct(&join, optional_params);
    }
    
    // How many sep we need into result string.
    U64 sep_count = 0;
    if(list->node_count > 0)
    {
        sep_count = list->node_count - 1;
    }
    
    // Not sure, can i init 
    String result;
    // Total size = pre + sep + post + total_size of list.
    result.len = join.pre.len + list->total_len + (sep_count*join.sep.len) + join.post.len;
    
    // -- Start calc the data pointer itself. --
    // NOTE(denis): do we need to allocate +1 char for c-string? We anyway
    result.data = push_array_no_zero(arena, U8, result.len);
    U8 *data_ptr = result.data;
    
    // First prefix.
    memory_copy(data_ptr, join.pre.data, join.pre.len);
    data_ptr += join.pre.len;
    
    // separator.
    for Node(node, String_Node, list->head)
    {
        memory_copy(data_ptr, node->string.data, node->string.len);
        data_ptr += node->string.len;
        
        if(node->next != 0)
        {
            memory_copy(data_ptr, join.sep.data, join.sep.len);
            data_ptr += join.sep.len;
        }
    }
    
    // postfix
    memory_copy(data_ptr, join.post.data, join.post.len);
    data_ptr += join.post.len;
    
    // NOTE(denis): Now i do not append the null terminator
    // To add it, just decomment this line and in arena 
    // alloc + 1 byte
    // *data_ptr = 0;
    
    return result;
}
