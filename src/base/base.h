#if !defined _BASE_H
#define _BASE_H 

#include "stdbool.h"
#include <stdint.h>

// -- General macros -- 
#define Max(A, B) ((A)>(B)?(A):(B))
#define Min(A, B) ((A)<(B)?(A):(B))

// Static replacement.
#define procedure static
#define global_var static
#define local_persist static

#if defined(_MSC_VER)
# define THREAD_LOCAL __declspec(thread)
#elif defined(__clang__) || defined(__GNUC__)
# define THREAD_LOCAL __thread
#else
# error THREAD_LOCAL not defined for this compiler.
#endif

#define GlueWords_(A, B) A##B
#define GlueWords(A, B) GlueWords_(A, B)

#define U16Max  65535
#define U32Max  ((U32)-1)
#define F32Max  FLT_MAX
#define F32Min -FLT_MIN

#if BUILD_DEBUG
#define Assert(Expression) if(!(Expression)) {*(int *)0 = 0;}
#else
#define Assert(Expression)
#endif
#define StaticAssert(Expression, ID) global_var U8 GlueWords(ID, __LINE__)[(Expression)?1:-1]

#define InvalidCodePath Assert(!"InvalidCodePath");
#define InvalidDefaultCase default: {InvalidCodePath}; break

// -- Memory measures -- .
#define Kilobytes(Value) ((Value)*1024LL)
#define Megabytes(Value) (Kilobytes(Value)*1024LL)
#define Gigabytes(Value) (Megabytes(Value)*1024LL)

// -- Memory operations -- .
#if defined(_WIN32)
#define AlignOf(Type)       (__alignof(Type))
#elif defined(__clang__) || defined(__GNUC__)
#define AlignOf(Type)       (__alignof__(Type))
#endif
#define AlignPow2(x, b)     (((x) + (b) - 1)&(~((b) - 1)))
#define AlignDownPow2(x, b) ((x)&(~((b) - 1)))

// -- Memory operation macros --
// IMPORTANT(denis): the _array version works only with static arrays.
// For dynamic arrays it's better to use typed version of it.
// memory copy for style and compatibility. Maybe i will switch to memcpy in future. 
#define memory_copy(dst, src, size)        memmove((dst), (src), (size))
#define memory_set(dst, byte, size)        memset((dst), (byte), (size))
#define memory_compare(a, b, size)         memcmp((a), (b), (size))

#define memory_copy_struct(dst, src)       memory_copy((dst), (src), sizeof(*(dst)))
#define memory_copy_array(dst, src)        memory_copy((dst), (src), sizeof((dst)))  
#define memory_copy_typed(dst, src, count) memory_copy((dst), (src), sizeof(*(dst))*(count))
#define memory_copy_string(dst, src)       memory_copy((dst), (src).data, (src).len)     

#define memory_zero(start, count)          memset((start), 0, (count))
#define memory_zero_struct(struct_)        memory_zero((struct_),sizeof(*(struct_)))
#define memory_zero_array(array)           memory_zero((array),sizeof(array))
#define memory_zero_typed(memory, count)   memory_zero((memory),sizeof(*())*(count))

#define memory_match(a, b, z)              (memory_compare((a),(b),(z)) == 0)
#define memory_match_struct(a, b)          memory_match((a), (b), sizeof(*(a)))
#define memory_match_array(a, b)           memory_match((a), (b), sizeof(a))      

#define memory_is_zero_struct(ptr)         memory_is_zero((ptr), sizeof(*(ptr)))

// Works only with real arrays
#define ArrayCount(Array) (sizeof(Array) / sizeof((Array)[0]))

// TODO(denis): As i understand it's for sentianal mode use.
#define IsNil(nil, p) ((p) == 0 || (p) == nil)
#define SetNil(nil, p) ((p) = nil)

// -- Single linked list. Double headed.--
// NextZero means: We can pass a Next argument(in case, when our "next" element called, for example 
#define SingleLinkedListPush_NextZero(nil, head, tail, n, next) \
(                                                               \
 IsNil(nil, head)                                               \
 ?                                                              \
 (                                                              \
  (head) = (tail) = (n),                                        \
  SetNil(nil, (n)->next)                                        \
 )                                                              \
 :                                                              \
 (                                                              \
  (tail)->next = (n),                                           \
  (tail)=(n),                                                   \
  SetNil(nil, (n)->next)                                        \
 )                                                              \
)                                                               

#define SingleLinkedListPushFront_NextZero(nil, head, tail, n, next) \
(                                                                    \
 IsNil(nil, head)                                                    \
 ?                                                                   \
 (                                                                   \
  (head) = (tail) = (n),                                             \
  SetNil(nil, (n)->next)                                             \
 )                                                                   \
 :                                                                   \
 (                                                                   \
  (n)->next = (head),                                                \
  (head) = (n)                                                       \
 )                                                                   \
)                                                                    \

#define SingleLinkedListPop_NextZero(nil, head, tail, next) \
(                                                           \
 ((head) == (tail))                                         \
 ?                                                          \
 (                                                          \
  SetNil(nil, head),                                        \
  SetNil(nil, tail)                                         \
 )                                                          \
 :                                                          \
 (                                                          \
  (head) = (head)->next                                     \
 )                                                          \
)                                    

// -- Single linked list helpers. Double headed--
// Without zero argument. Nil is 0 by default.
#define SingleLinkedListPush_Next(head, tail, n, next) SingleLinkedListPush_NextZero(0, head, tail, n, next)
#define SingleLinkedListPushFront_Next(head, tail, n, next) SingleLinkedListPushFront_NextZero(0, head, tail, n, next)
#define SingleLinkedListPop_Next(head, tail, next) SingleLinkedListPop_NextZero(0, head, tail, next)

// Without Zero and Next arguments. Nil is 0 and Next is Next by default.
#define SingleLinkedListPush(head, tail, n) SingleLinkedListPush_NextZero(0, head, tail, n, next)
#define SingleLinkedListPushFront(head, tail, n) SingleLinkedListPushFront_NextZero(0, head, tail, n, next)
#define SingleLinkedListPop(head, tail) SingleLinkedListPop_NextZero(0, head, tail, next)

// TODO(denis): maybe give opportunity to write several values in step argument.
#define Range(it, start, end, step) (U64 it = start; it < end; it += step)
#define RangeBack(it, start, end, step) (U64 it = start; it > end; it += step)
#define Index(it, end) (U64 it = 0; it < end; it += 1)
#define Node(it, type, head) (type *it = head; it != 0; it = it->next)
#define Enum_All(type, it) (type it = (type)0; it < type##_COUNT; it = (type)(it+1))
#define Enum_NonZero(type, it) (type it = (type)1; it < type##_COUNT; it = (type)(it+1))

#define Swap(T, a, b) do{T t__ = a; a = b; b = t__;}while(0)

// TODO(denis): add for macro for fast arrays iterating in go style.
// #define Values()

/*    ----Types----    */
// NOTE(denis): old times. For backwards-compatible
#if 0
typedef int8_t        s8;
typedef int16_t       s16;
typedef int32_t       s32;
typedef int64_t       s64;

typedef uint8_t       u8;
typedef uint16_t      u16;
typedef uint32_t      u32;
typedef uint64_t      u64;

typedef float         f32;
typedef double        f64;

typedef s32           b32;
typedef int_least32_t b32x;
#endif

// NOTE(denis): new names. I just want to use Pascal case for all types. Include the default ones.
typedef int8_t        S8;
typedef int16_t       S16;
typedef int32_t       S32;
typedef int64_t       S64;

typedef uint8_t       U8;
typedef uint16_t      U16;
typedef uint32_t      U32;
typedef uint64_t      U64;

typedef float         F32;
typedef double        F64;

typedef S32           B32;
typedef int_least32_t B32X;

#endif
