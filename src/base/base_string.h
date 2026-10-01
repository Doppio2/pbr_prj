#if !defined BASE_STRING_H
#define BASE_STRING_H

// It's allows us to printf strings without null terminator.
#define StringFormat "%.*s"
#define StringArgs(s) (int)(s).len, (s).data

/* 
   It's string_view kinda string. It's not own memory and it's immutable.
   Use for general purpose stuff, not for dynamic grown strings.
*/
// NOTE(denis): if honest i don't like the *data* field name.
// Maybe i should name struct like String_View and name str. Or just rename it to str.
typedef struct String
{
    u8 *data;
    size_t len;
} String;

// NOTE(denis): for faster strings creation and appending use builder for it.
typedef struct String_Node
{
    struct String_Node *next;
    struct String string; 
} String_Node;

typedef struct String_List
{
    String_Node *head;
    String_Node *tail;
    u64 node_count;      // or size_t?
    u64 total_len;       // Whole size of the text. 
} String_List;

typedef struct String_Join
{
    String pre;
    String sep;
    String post;
} String_Join;

// TODO(denis): we anyway want string_buidler structure
// But string_builder is just array, so we just write dynamic array macros
// Or we just need have the string_array type.
procedure String string_make(char *data);
procedure String string_make_len(u8 *data, u64 len);
procedure String string_append(Arena arena, String a, String b);
procedure String string_copy(Arena *arena, String source);
procedure String char_to_string(Arena *arena, char ch);
procedure String string_to_c_style(Arena *arena, String string);

// Chars
procedure b32 char_is_space(u8 ch);
procedure b32 char_is_upper(u8 ch);
procedure b32 char_is_lower(u8 ch);
procedure b32 char_is_alpha(u8 ch);
procedure b32 char_is_slash(u8 ch);
procedure b32 char_is_digit(u8 ch, u32 base);
procedure u8 lower_from_char(u8 ch);
procedure u8 upper_from_char(u8 ch);
procedure u8 normalize_slash_from_char(u8 ch);

// Comparison.
procedure b32 string_equal(String a, String b);
procedure b32 string_equal_no_case(String a, String b);

procedure int string_compare(String a, String b);
procedure int string_compare_no_case(String a, String b);

// Containts helpers.
procedure b32 string_contains_string(String string, String sub_string);
procedure b32 string_contains_char(String string, char ch);

// Join
// TODO(denis): Should have a default version with a default heap allocator.
procedure String string_join(String *string, String separator);
procedure String *string_split(String *string, String separator);

// Format stuff
procedure void string_chop_right(String *string, size_t n);
procedure void string_chop_left(String *string, size_t n);
procedure void string_trim_left(String *string);
procedure void string_trim_right(String *string);
procedure void string_trim(String *string);

// String List
procedure String_Node *string_list_push_node(String_List *list, String_Node *node);
procedure String_Node *string_list_push_node_set_string(String_List *list,  String_Node *node,  String string);
procedure String_Node *string_list_push_node_front(String_List *list, String_Node *node);
procedure String_Node *string_list_push_node_set_string_front(String_List *list, String_Node *node, String string);
procedure String_Node *string_list_push(Arena *arena, String_List *list, String string);
procedure String_Node *string_list_push_front(Arena *arena, String_List *list, String string);
procedure String       string_list_join(Arena *arena, String_List *list, String_Join *optional_params);
procedure String_List *string_split_to_string_list(Arena *arena, String string, String sep);
#endif
