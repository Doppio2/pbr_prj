#define LANE_WIDTH 1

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

struct Lane_V3
{
    __m256 x;
    __m256 y;
    __m256 z;
};

#elif (LANE_WIDTH ==4)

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
};

struct Lane_U32
{
    __m128i v;
};

struct Lane_V3
{
    __m128 x;
    __m128 y;
    __m128 z;
};

procedure Lane_F32
random_bilateral_lane(Random_Series *series)
{
    Lane_F32 result = random_bilateral(series);

    return result;
}

//
// NOTE(denis): 1-wide float.
//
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

procedure Lane_F32
f32_max_lane(Lane_F32 a, Lane_F32 b)
{
    Lane_F32 result = ((a > b) ? a : b);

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

procedure Lane_F32
lane_f32_from_u32(Lane_U32 a)
{
    Lane_F32 result = (Lane_F32)a;

    return result;
}

#else
#error Lane width must be set to 1, 4 or 8!
#endif
