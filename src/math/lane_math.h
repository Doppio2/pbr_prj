#if !defined(_LANE_MATH_H)

#define _LANE_MATH_H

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

// -- Stuff, that works even for 1 wide. --
#define f32_gather_member(base_ptr, index, member) f32_gather_(&(base_ptr)->member, sizeof(*(base_ptr)), index)
#define v3_gather_member(base_ptr, index, member) v3_gather_(&(base_ptr)->member, sizeof(*(base_ptr)), index)

#define f32_gather_array(base_ptr, index) f32_gather_((base_ptr), sizeof(*(base_ptr)), index)
#define v3_gather_array(base_ptr, index) v3_gather_((base_ptr), sizeof(*(base_ptr)), index)

//
// NOTE(denis): 4-wide SIMD
//
#if (LANE_WIDTH == 8)
#include "lane_math_8_wide.h"

#elif (LANE_WIDTH == 4)
#include "lane_math_4_wide.h" 

#elif (LANE_WIDTH==1)
#include "lane_math_1_wide.h"

#else
#error Lane width must be set to 1, 4 or 8!
#endif

// -- NOTE(Denis): Stuff that work same for all wides, except wide 1 -- 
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

typedef struct Lane_Sin_Cos_Result
{
    Lane_F32 sin;
    Lane_F32 cos;
} Lane_Sin_Cos_Result;
procedure inline Lane_Sin_Cos_Result
sin_cos(Lane_F32 rad, Lane_U32 flag)
{
/*
    From https://netlib.org/cephes/

    Cephes Math Library Release 2.1
    Copyright 1987 by Stephen L. Moshier
    Direct inquiries to 30 Frost Street, Cambridge, MA 02140
*/
    // NOTE(denis): ???
    //Assert(rad >= -2.0f * Pi32 && rad <= 2.0f * Pi32);

    Lane_Sin_Cos_Result result;

    Lane_F32 angle_degrees;
    Lane_F32 angle_sign;
    Lane_F32 offset_degrees;
    Lane_U32 table_index; 
    Lane_F32 sin_sign;
    //Lane_F32 sin_offset;
    Lane_F32 sin_table;
    Lane_F32 cos_sign;
    Lane_F32 cos_table;
    //Lane_F32 cos_offset;

    angle_sign = lane_f32_from_f32(1.0f);

    Lane_U32 negative_angle_maks = rad < 0.0f;
    f32_conditional_assign(&angle_sign, negative_angle_maks, lane_f32_from_f32(-1));
    f32_conditional_assign(&rad, negative_angle_maks, -rad);

    angle_degrees = rad * (180.0f / Pi32);

    table_index = lane_u32_from_lane_f32(angle_degrees + lane_f32_from_f32(0.5f));
    offset_degrees = angle_degrees - lane_f32_from_lane_u32(table_index);

    Lane_U32 second_half_mask = table_index > lane_u32_from_u32(180);
    sin_sign = 1.0f;
    cos_sign = 1.0f;
    f32_conditional_assign(&sin_sign, second_half_mask, lane_f32_from_f32(-1.0f));
    f32_conditional_assign(&cos_sign, second_half_mask, lane_f32_from_f32(-1.0f));
    u32_conditional_assign(&table_index, second_half_mask, table_index - lane_u32_from_u32(180));

    Lane_U32 mirror_table_msk = table_index > lane_u32_from_u32(90);
    f32_conditional_assign(&cos_sign, mirror_table_msk, -cos_sign);
    u32_conditional_assign(&table_index, mirror_table_msk, lane_u32_from_u32(180) - table_index);

    Lane_U32 trig_sign_mask = sin_sign < 0;

    // TODO(denis): it's ANTI blazing fast.
    sin_table = f32_gather_array(sin_lookup_table, table_index);

    f32_conditional_assign(&sin_table, trig_sign_mask, -sin_table);

    trig_sign_mask = cos_sign < lane_f32_from_f32(0.0f);
    cos_table = f32_gather_array(sin_lookup_table, lane_u32_from_u32(90)-table_index);
    f32_conditional_assign(&cos_table, trig_sign_mask, -cos_table);

    trig_sign_mask = angle_sign < 0;
    f32_conditional_assign(&sin_table, trig_sign_mask, -sin_table);

    result.sin = sin_table;
    result.cos = cos_table;

    // TODO(denis): Make this SIMD and test results wit tis method.
    // Lookup table is bad. 
#if 0
    else
    {
        // NOTE(denis): now using just AC5 mode.
        // Find sine and cosine
        // of the residual angle between -0.5 and +0.5 degree.
        
        // relative error = 6.346e-6.
        sin_offset = 1.74531817576426662296e-2f*offset_degrees;
        // relative error = 3.173e-6.
        cos_offset = 1.0f - 1.52308226602566149927e-4f * square(offset_degrees);

        // Combine the tabulated part and the calculated part by trigonometry.
        F32 sin_value = sin_table * cos_offset  +  cos_table * sin_offset;
        if(angle_sign < 0)
        {
            sin_value = - sin_value;
        }

        result.sin = sin_value;
        result.cos = cos_table * cos_offset  -  sin_table * sin_offset;
    }
#endif


    return result;
}

procedure inline Lane_F32
sin(Lane_F32 rad)
{
    Lane_Sin_Cos_Result sin_cos_result = sin_cos(rad, lane_u32_from_u32(0));

    return sin_cos_result.sin;
}

procedure inline Lane_F32
cos(Lane_F32 rad)
{
    Lane_Sin_Cos_Result sin_cos_result = sin_cos(rad, lane_u32_from_u32(0));

    return sin_cos_result.cos;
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

#endif
