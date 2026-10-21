#if !defined(_LANE_H)

#define LANE_WIDTH 4

/*
  Some notes on SIMD operations.

  All operations can be readed here: https://www.intel.com/content/www/us/en/docs/intrinsics-guide/index.html

  We can clearly understand what operation does by the name.

  For example:
  __mm_srli_epi32
  s - shift  
  r - right 
  l - logical 
  i - immediate
  epi32 - extended pack integer
  __shift right logical immediate__extended pack integer__.

  Last word: epi32 or si32 - is like how we treated this simd value.
  epi32 mean we operate on value like 4 slots, each 32 bit.
  si32 mean operate on value like single 128 bit value.


  TODO(denis):
  -- Review all of this crap.

  -- Make own file for each width.

  -- Add AVX2.
*/

//
// NOTE(denis): 4-wide SIMD
//
#if (LANE_WIDTH == 8)

#if COMPILER_MSVC
#include <intrin.h>
#elif COMPILER_LLVM
#include <x86intrin.h>
#else
#error SEE/NEON are not available for this compiler.
#endif

struct Lane_F32
{
    __m256 v;
};

struct Lane_U32
{
    __m256i v;
};

#elif (LANE_WIDTH == 4)

#if COMPILER_MSVC
#include <intrin.h>
#elif COMPILER_LLVM
#include <x86intrin.h>
#else
#error SEE/NEON are not available for this compiler.
#endif

struct Lane_F32
{
    __m128 v;

    Lane_F32 &operator=(F32 a);
};

struct Lane_U32
{
    __m128i v;

    Lane_U32 &operator=(U32 a);
};

// NOTE(denis): XOR operation it's bitwise. It does not matter 
// How we sliced SIMD value up. So it operate on whole thing.
// On intel intrinsic guide they have like different functions for 
// all different 128 bits types, but it's just language nessecary. 
procedure Lane_F32
operator+(Lane_F32 a, Lane_F32 b)
{
    Lane_F32 result;

    result.v = _mm_add_ps(a.v, b.v);

    return result;
}

procedure Lane_F32
operator-(Lane_F32 a, Lane_F32 b)
{
    Lane_F32 result;

    result.v = _mm_sub_ps(a.v, b.v);

    return result;
}

procedure Lane_F32
operator*(Lane_F32 a, Lane_F32 b)
{
    Lane_F32 result;

    result.v = _mm_mul_ps(a.v, b.v);

    return result;
}

procedure Lane_F32
operator/(Lane_F32 a, Lane_F32 b)
{
    Lane_F32 result;

    result.v = _mm_div_ps(a.v, b.v);

    return result;
}

procedure Lane_F32 
operator&(Lane_U32 a, Lane_F32 b)
{
    Lane_F32 result;

    result.v = _mm_and_ps(_mm_castsi128_ps(a.v), b.v);

    return result;
}

procedure Lane_U32
operator+(Lane_U32 a, Lane_U32 b)
{
    Lane_U32 result;

    result.v = _mm_add_epi32(a.v, b.v);

    return result;
}

procedure Lane_U32
operator+=(Lane_U32 &a, Lane_U32 b)
{
    a = a + b;

    return a;
}

procedure Lane_U32
operator&(Lane_U32 a, Lane_U32 b)
{
    Lane_U32 result;

    result.v = _mm_and_si128(a.v, b.v);

    return result;
}

procedure Lane_U32
lane_and_not(Lane_U32 a, Lane_U32 b)
{
    Lane_U32 result;

    result.v = _mm_andnot_si128(a.v, b.v);

    return result;
}

procedure Lane_U32
operator|(Lane_U32 a, Lane_U32 b)
{
    Lane_U32 result;

    result.v = _mm_or_si128(a.v, b.v);

    return result;
}

procedure Lane_U32
operator^(Lane_U32 a, Lane_U32 b)
{
    Lane_U32 result;

    result.v = _mm_xor_si128(a.v, b.v);

    return result;
}

// NOTE(denis): maybe we should use only F32 everywhere.
procedure Lane_U32
operator<(Lane_F32 a, Lane_F32 b)
{
    Lane_U32 result;

    result.v = _mm_castps_si128(_mm_cmplt_ps(a.v, b.v));

    return result;
}

procedure Lane_U32
operator<=(Lane_F32 a, Lane_F32 b)
{
    Lane_U32 result;

    result.v = _mm_castps_si128(_mm_cmple_ps(a.v, b.v));

    return result;
}

procedure Lane_U32
operator>(Lane_F32 a, Lane_F32 b)
{
    Lane_U32 result;

    result.v = _mm_castps_si128(_mm_cmpgt_ps(a.v, b.v));

    return result;
}

procedure Lane_U32
operator>=(Lane_F32 a, Lane_F32 b)
{
    Lane_U32 result;

    result.v = _mm_castps_si128(_mm_cmpge_ps(a.v, b.v));

    return result;
}

procedure Lane_U32
operator==(Lane_F32 a, Lane_F32 b)
{
    Lane_U32 result;

    result.v = _mm_castps_si128(_mm_cmpeq_ps(a.v, b.v));

    return result;
}

procedure Lane_U32
operator!=(Lane_F32 a, Lane_F32 b)
{
    Lane_U32 result;

    result.v = _mm_castps_si128(_mm_cmpneq_ps(a.v, b.v));

    return result;
}

procedure Lane_U32 
operator<<(Lane_U32 a, U32 shift)
{
    Lane_U32 result;

    result.v = _mm_slli_epi32(a.v, shift);

    return result;
}

procedure Lane_U32 
operator>>(Lane_U32 a, U32 shift)
{
    Lane_U32 result;

    result.v = _mm_srli_epi32(a.v, shift);

    return result;
}

procedure Lane_U32
operator!=(Lane_U32 a, Lane_U32 b)
{
    Lane_U32 result;

    result.v = _mm_xor_si128(_mm_cmpeq_epi32(a.v, b.v), _mm_set1_epi32(0xFFFFFFFF));

    return result;
}

// NOTE(denis):
// It's CONVERT, not cast
// We don't have a cast operations right now.
procedure Lane_F32
lane_f32_from_lane_u32(Lane_U32 a)
{
    Lane_F32 result;

    result.v = _mm_cvtepi32_ps(a.v);

    return result;
}

procedure Lane_U32
lane_u32_from_u32(U32 repl)
{
    Lane_U32 result;

    result.v = _mm_set1_epi32(repl);

    return result;
}

procedure Lane_U32
lane_u32_from_u32(U32 r0, U32 r1, U32 r2, U32 r3)
{
    Lane_U32 result;

    result.v = _mm_setr_epi32(r0, r1, r2, r3);

    return result;
}

procedure Lane_F32
lane_f32_from_u32(U32 repl)
{
    Lane_F32 result;

    result.v = _mm_set1_ps((F32)repl);

    return result;
}

procedure Lane_F32
lane_f32_from_f32(F32 repl)
{
    Lane_F32 result;

    result.v = _mm_set1_ps(repl);

    return result;
}

// NOTE(denis): 
procedure inline Lane_F32
square_root(Lane_F32 a)
{
    Lane_F32 result;

    // NOTE(denis): there is _mm_rsqrt_ps();
    // It's have i higher performance, but give approximate result.
    // This was designed for normalization stuff.
    // If our sqrt will too slow, need to switch it.
    result.v = _mm_sqrt_ps(a.v); 

    return result;
}

procedure inline Lane_F32
lane_min(Lane_F32 a, Lane_F32 b)
{
    Lane_F32 result;

    result.v = _mm_min_ps(a.v, b.v);

    return result;
}

procedure inline Lane_F32
lane_max(Lane_F32 a, Lane_F32 b)
{
    Lane_F32 result;

    result.v = _mm_max_ps(a.v, b.v);

    return result;
}

procedure B32X
mask_is_zeroed(Lane_U32 a)
{
    int mask = _mm_movemask_epi8(a.v);
    return mask == 0;
}

procedure U64
u32_horizontal_add(Lane_U32 a)
{
    U32 *v = (U32 *)&a.v;
    U64 result = (U64)v[0] + (U64)v[1] + (U64)v[2] + (U64)v[3];

    return result;
}

procedure F32
f32_horizontal_add(Lane_F32 a)
{
    F32 *v = (F32 *)&a.v;
    F32 result = v[0] + v[1] + v[2] + v[3];

    return result;
}

procedure void
f32_conditional_assign(Lane_F32 *dest, Lane_U32 mask, Lane_F32 source)
{
    __m128 mask_ps = _mm_castsi128_ps(mask.v);
   dest->v = _mm_or_ps(_mm_andnot_ps(mask_ps, dest->v), 
                      _mm_and_ps(mask_ps, source.v));
}

procedure Lane_F32 
f32_gather_(void *base_ptr, U32 stride, Lane_U32 indecies)
{
    Lane_F32 result; 

    // NOTE(denis): 
    // Пишу на русском, потому что заебался SIMD делать.

    // 1. Берем сначала и кастим SSE тип до обычного U32 массива.
    // Чтоб читать это... как массив. 
    U32 *v = (U32 *)&indecies.v;

    // Берем stride(размер структуры, из которой состоит массив) умножает на индекс,
    // прибавляем к базовой структуре и получаем наше число.
    result.v = _mm_setr_ps(*(F32 *)((U8 *)base_ptr + v[0]*stride), 
                           *(F32 *)((U8 *)base_ptr + v[1]*stride),
                           *(F32 *)((U8 *)base_ptr + v[2]*stride),
                           *(F32 *)((U8 *)base_ptr + v[3]*stride));

    return result;
}

//
// -- NOTE(denis): 1-wide float --.
// TODO(denis): reorganize this later.
// A lot of this stuff it's dummy functions.
//
// TODO(denis): maybe wrap this in struct.
// So we can use operators below without problem and don't write functions 20000 times.
#elif (LANE_WIDTH==1)
typedef F32 Lane_F32;
typedef U32 Lane_U32;
typedef V3 Lane_V3;

procedure void
u32_conditional_assign(Lane_U32 *dest, Lane_U32 mask, Lane_U32 source)
{
    // NOTE(denis): read about this more whole thing.
    mask = (mask ? 0xFFFFFFFF : 0);
   *dest = ((~mask & *dest) | (mask & source));
}

procedure void
f32_conditional_assign(Lane_F32 *dest, Lane_U32 mask, Lane_F32 source)
{
    // NOTE(denis): read about this more whole thing.
    u32_conditional_assign((Lane_U32  *)dest, mask, *(U32 *)&source);
}

procedure void
v3_conditional_assign(Lane_V3 *dest, Lane_U32 mask, Lane_V3 source)
{
    // NOTE(denis): read about this more whole thing.
    f32_conditional_assign(&dest->x, mask, source.x);
    f32_conditional_assign(&dest->y, mask, source.y);
    f32_conditional_assign(&dest->z, mask, source.z);
}

procedure inline Lane_F32
lane_max(Lane_F32 a, Lane_F32 b)
{
    Lane_F32 result;

    result = Max(a, b);

    return result;
}

procedure B32X
mask_is_zeroed(Lane_U32 lane_mask)
{
    B32X result = (lane_mask == 0);

    return result;
}

procedure U32
u32_horizontal_add(Lane_U32 a)
{
    U32 result = a;

    return result;
}

procedure F32
f32_horizontal_add(Lane_F32 a)
{
    F32 result = a;

    return result;
}

procedure V3
v3_horizontal_add(Lane_V3 a)
{
    V3 result = 
    {
        f32_horizontal_add(a.x),
        f32_horizontal_add(a.y),
        f32_horizontal_add(a.z),
    };

    return result;
}

procedure Lane_U32
lane_u32_from_u32(U32 a)
{
    Lane_U32 result = a;

    return result;
}

procedure Lane_U32
lane_u32_from_u32(U32 r0, U32 r1, U32 r2, U32 r3)
{
    Lane_U32 result = r0;

    return result;
}

procedure Lane_F32
lane_f32_from_u32(Lane_U32 a)
{
    Lane_F32 result = (Lane_F32)a;

    return result;
}

procedure Lane_F32
lane_f32_from_f32(F32 a)
{
    Lane_F32 result = a;

    return result;
}

procedure Lane_F32
lane_f32_from_lane_u32(Lane_U32 a)
{
    Lane_F32 result = (Lane_F32)a;

    return result;
}

// TODO(denis): rework.
procedure Lane_V3
lane_v3_from_v3(V3 repl)
{
    Lane_V3 result;

    result.x = repl.x;
    result.y = repl.y;
    result.z = repl.z;

    return result;
}

procedure Lane_V3
lane_v3_make(Lane_F32 x, Lane_F32 y, Lane_F32 z)
{
    Lane_V3 result;

    result.x = x;
    result.y = y;
    result.z = z;

    return result;
}

procedure Lane_F32 
f32_gather_(void *base_ptr, U32 stride, Lane_U32 index)
{
    Lane_F32 result = (*(F32 *)((U8 *)base_ptr + index*stride));

    return result;
}

// GENERALIZED.
procedure Lane_V3 
v3_gather_(void *base_ptr, U32 stride, Lane_U32 indecies)
{
    Lane_V3 result;

    // TODO(denis): If we care about the speed of this operation eventually, 
    // we should write a custom V3 gather for each lane width!
    result.x = f32_gather_((F32 *)base_ptr + 0, stride, indecies);
    result.y = f32_gather_((F32 *)base_ptr + 1, stride, indecies);
    result.z = f32_gather_((F32 *)base_ptr + 2, stride, indecies);

    return result;
}

procedure inline Lane_V3
operator&(Lane_U32 a, Lane_V3 b)
{
    Lane_V3 result;

    a = (a ? 0xFFFFFFFF : 0);

    U32 x = a & *(U32 *)&b.x;
    U32 y = a & *(U32 *)&b.y;
    U32 z = a & *(U32 *)&b.z;

    result.x = *(F32 *)&x;
    result.y = *(F32 *)&y;
    result.z = *(F32 *)&z;

    return result;
}

#else
#error Lane width must be set to 1, 4 or 8!
#endif

// -- NOTE(Denis): Stuff that work same for all width's, except width 1 -- 
#if (LANE_WIDTH != 1)

struct Lane_V3
{
    Lane_F32 x;
    Lane_F32 y;
    Lane_F32 z;
};

procedure Lane_F32
operator+(Lane_F32 a, F32 b)
{
    Lane_F32 result = a + lane_f32_from_f32(b);

    return result;
}

procedure Lane_F32
operator+(F32 a, Lane_F32 b)
{
    Lane_F32 result = lane_f32_from_f32(a) + b;

    return result;
}

procedure Lane_F32
operator-(Lane_F32 a, F32 b)
{
    Lane_F32 result = a - lane_f32_from_f32(b);

    return result;
}

procedure Lane_F32
operator-(F32 a, Lane_F32 b)
{
    Lane_F32 result = lane_f32_from_f32(a) - b;

    return result;
}

procedure Lane_F32
operator*(Lane_F32 a, F32 b)
{
    Lane_F32 result = a * lane_f32_from_f32(b);

    return result;
}

procedure Lane_F32
operator*(F32 a, Lane_F32 b)
{
    Lane_F32 result = lane_f32_from_f32(a) * b;

    return result;
}

procedure Lane_F32
operator/(Lane_F32 a, F32 b)
{
    Lane_F32 result = a / lane_f32_from_f32(b);

    return result;
}

procedure Lane_F32
operator/(F32 a, Lane_F32 b)
{
    Lane_F32 result = lane_f32_from_f32(a) / b;

    return result;
}

procedure Lane_F32
operator+=(Lane_F32 &a, Lane_F32 b)
{
    a = a + b;

    return a;
}

procedure Lane_F32
operator-=(Lane_F32 &a, Lane_F32 b)
{
    a = a - b;

    return a;
}

procedure Lane_F32
operator*=(Lane_F32 &a, Lane_F32 b)
{
    a = a * b;

    return a;
}

procedure Lane_F32
operator/=(Lane_F32 &a, Lane_F32 b)
{
    a = a / b;

    return a;
}

procedure Lane_U32
operator&=(Lane_U32 &a, Lane_U32 b)
{
    a = a & b;

    return a;
}

procedure Lane_U32
operator|=(Lane_U32 &a, Lane_U32 b)
{
    a = a | b;

    return a;
}

procedure Lane_U32
operator^=(Lane_U32 &a, Lane_U32 b)
{
    a = a ^ b;

    return a;
}

procedure Lane_U32
operator>(Lane_F32 a, F32 b)
{
    Lane_U32 result = (a > lane_f32_from_f32(b));

    return result;
}

procedure Lane_U32
operator>(F32 a, Lane_F32 b)
{
    Lane_U32 result = (lane_f32_from_f32(a) > b);

    return result;
}

procedure Lane_U32
operator<(Lane_F32 a, F32 b)
{
    Lane_U32 result = (a < lane_f32_from_f32(b));

    return result;
}

procedure Lane_U32
operator<(F32 a, Lane_F32 b)
{
    Lane_U32 result = (lane_f32_from_f32(a) < b);

    return result;
}

procedure Lane_F32
operator-(Lane_F32 a)
{
    Lane_F32 result = lane_f32_from_f32(0) - a;

    return result;
}

Lane_U32 &Lane_U32::
operator=(U32 b)
{
    *this = lane_u32_from_u32(b);

    return *this;
}

Lane_F32 &Lane_F32::
operator=(F32 b)
{
    *this = lane_f32_from_f32(b);

    return *this;
}

procedure void
u32_conditional_assign(Lane_U32 *dest, Lane_U32 mask, Lane_U32 source)
{
   *dest = (lane_and_not(mask, *dest) | (mask & source));
}

procedure inline Lane_F32
square(Lane_F32 a)
{
    Lane_F32 result = a * a;

    return result;
}

procedure inline Lane_F32
clamp(Lane_F32 value, Lane_F32 min, Lane_F32 max)
{
    Lane_F32 result = lane_min(lane_max(value, min), max); 

    return result;
}

procedure inline Lane_F32
clamp01(Lane_F32 value)
{
    Lane_F32 result = lane_min(lane_max(value, lane_f32_from_f32(0.0f)), lane_f32_from_f32(1.0f)); 

    return result;
}

// -- Lane_V3 --
procedure Lane_V3
lane_v3_make(Lane_F32 x, Lane_F32 y, Lane_F32 z)
{
    Lane_V3 result;

    result.x = x;
    result.y = y;
    result.z = z;

    return result;
}

procedure Lane_V3
lane_v3_from_v3(V3 repl)
{
    Lane_V3 result;

    result.x = repl.x;
    result.y = repl.y;
    result.z = repl.z;

    return result;
}

procedure V3
v3_extract0(Lane_V3 a)
{
    V3 result;

    result.x = *(F32 *)&a.x;
    result.y = *(F32 *)&a.y;
    result.z = *(F32 *)&a.z;

    return result;
}

procedure V3
v3_horizontal_add(Lane_V3 a)
{
    V3 result;

    result.x = f32_horizontal_add(a.x);
    result.y = f32_horizontal_add(a.y);
    result.z = f32_horizontal_add(a.z);

    return result;
}

procedure inline Lane_V3
operator*(Lane_F32 a, Lane_V3 b)
{
    Lane_V3 result;
    result.x = b.x * a;
    result.y = b.y * a;
    result.z = b.z * a;

    return result;
}

procedure inline Lane_V3 
operator*(Lane_V3 b, Lane_F32 a)
{
    Lane_V3 result = a*b;

    return result;
}

procedure inline Lane_V3 &
operator*=(Lane_V3 &a, Lane_F32 b)
{
    a = b * a;

    return a;
}

procedure inline Lane_V3 
operator+(Lane_V3 a, Lane_V3 b)
{
    Lane_V3 result;
    result.x = a.x + b.x;
    result.y = a.y + b.y;
    result.z = a.z + b.z;

    return result;
}

procedure inline Lane_V3 &
operator+=(Lane_V3 &a, Lane_V3 b)
{
    a = a + b;

    return a;
}

procedure inline Lane_V3
operator-(Lane_V3 a, Lane_V3 b)
{
    Lane_V3 result;
    result.x = a.x - b.x;
    result.y = a.y - b.y;
    result.z = a.z - b.z;

    return result;
}

procedure inline Lane_V3
operator-(Lane_V3 a)
{
    Lane_V3 result;
    result.x = -a.x;
    result.y = -a.y;
    result.z = -a.z;

    return result;
}

procedure inline Lane_V3 &
operator-=(Lane_V3 &a, Lane_V3 b)
{
    a = a - b;

    return a;
}

procedure inline Lane_V3
operator&(Lane_U32 a, Lane_V3 b)
{
    Lane_V3 result;

    result.x = a & b.x;
    result.y = a & b.y;
    result.z = a & b.z;

    return result;
}

procedure void
v3_conditional_assign(Lane_V3 *dest, Lane_U32 mask, Lane_V3 source)
{
    // NOTE(denis): read about this more whole thing.
    f32_conditional_assign(&dest->x, mask, source.x);
    f32_conditional_assign(&dest->y, mask, source.y);
    f32_conditional_assign(&dest->z, mask, source.z);
}

procedure inline Lane_V3 
v3_hadamard(Lane_V3 a, Lane_V3 b)
{
    Lane_V3 result;
    result.x = a.x * b.x;
    result.y = a.y * b.y;
    result.z = a.z * b.z;

    return result;
}

procedure inline Lane_F32 
v3_dot(Lane_V3 a, Lane_V3 b)
{
    Lane_F32 result = a.x*b.x + a.y*b.y + a.z*b.z;

    return result;
}

procedure inline Lane_V3 
v3_cross(Lane_V3 a, Lane_V3 b)
{
    Lane_V3 result;
    result.x = a.y * b.z - a.z * b.y;
    result.y = a.z * b.x - a.x * b.z;
    result.z = a.x * b.y - a.y * b.x;

    return result;
}

procedure inline Lane_F32
v3_length_square(Lane_V3 A)
{
    Lane_F32 result = v3_dot(A, A);

    return result;
}

procedure inline Lane_F32 
v3_length(Lane_V3 A)
{
    Lane_F32 result = square_root(v3_length_square(A));

    return result;
}

// NOTE(denis): think where i should put these ones.
procedure Lane_V3 
v3_normalize(Lane_V3 A)
{
    Lane_V3 result = A * (1.0f / v3_length(A));

    return result;
}

procedure Lane_V3 
v3_normalize_or_zero(Lane_V3 A)
{
    Lane_V3 result = {};

    // TODO(denis): conditional assign!
    Lane_F32 length_sq = v3_length_square(A);
    Lane_U32 mask = (length_sq > square(0.0001f));
    v3_conditional_assign(&result, mask, A * (1.0f / square_root(length_sq)));

    return result;
}

procedure inline Lane_V3
v3_lerp(Lane_V3 a, Lane_F32 t, Lane_V3 b)
{
    Lane_V3 result = (1.0f - t)*a + t*b;

    return result;
}

// GENERALIZED.
procedure Lane_V3 
v3_gather_(void *base_ptr, U32 stride, Lane_U32 indecies)
{
    Lane_V3 result;

    // TODO(denis): If we care about the speed of this operation eventually, 
    // we should write a custom V3 gather for each lane width!
    result.x = f32_gather_((F32 *)base_ptr + 0, stride, indecies);
    result.y = f32_gather_((F32 *)base_ptr + 1, stride, indecies);
    result.z = f32_gather_((F32 *)base_ptr + 2, stride, indecies);

    return result;
}

#endif

#define gather_f32(base_ptr, index, member) f32_gather_(&(base_ptr)->member, sizeof(*(base_ptr)), index)
#define gather_v3(base_ptr, index, member) v3_gather_(&(base_ptr)->member, sizeof(*(base_ptr)), index)

#endif
