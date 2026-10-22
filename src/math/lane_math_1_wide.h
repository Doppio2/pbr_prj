#if !defined(_LANE_MATH_1_WIDE_H)

#define _LANE_MATH_1_WIDE_H

// NOTE(denis): Do i really need a separate header for this?
//
// -- NOTE(denis): 1-wide float --.
// TODO(denis): reorganize this later.
// A lot of this stuff it's dummy functions.

typedef F32 Lane_F32;
typedef U32 Lane_U32;
//typedef V3 Lane_V3;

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

#endif
