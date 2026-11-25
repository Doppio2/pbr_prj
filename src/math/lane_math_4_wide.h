#if !defined(_LANE_MATH_4_WIDE_H)

#define _LANE_MATH_4_WIDE_H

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
operator-(Lane_U32 a, Lane_U32 b)
{
    Lane_U32 result;

    result.v = _mm_sub_epi32(a.v, b.v);

    return result;
}

procedure Lane_U32
operator>(Lane_U32 a, Lane_U32 b)
{
    Lane_U32 result;

    __m128i sign_bit = _mm_set1_epi32(INT32_MIN);
    result.v = _mm_cmpgt_epi32(_mm_xor_si128(a.v, sign_bit), _mm_xor_si128(b.v, sign_bit));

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
lane_u32_from_lane_f32(Lane_F32 a)
{
    Lane_U32 result;

    result.v = _mm_cvttps_epi32(a.v);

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

#endif 
