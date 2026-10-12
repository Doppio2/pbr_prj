/* TODO LIST:
   NOW WE DON'T USE SIMD INSTRUCTIONS.
   SO WE NEED WRITE ONE.
   and check how compiler generate it for us.
*/
#include "math.h"

procedure inline U32
round_F32_to_U32(F32 value)
{
    U32 result = (U32)(value + 0.5f);

    return result;
}

procedure inline F32
square(F32 f)
{
    F32 result = f * f;

    return result;
}

procedure inline F32 
square_root(F32 F)
{
    // TODO(denis): optimize with SSE.
    F32 result = sqrtf(F);

    return result;
}

procedure inline F32
power(F32 a, F32 b)
{
    F32 result = (F32)pow(a, b);

    return result;
}

procedure inline F32
lerp(F32 a, F32 t, F32 b)
{
    F32 result = (1.0f - t)*a+t*b;
    return result;
}

procedure inline V3
v3_lerp(V3 a, F32 t, V3 b)
{
    V3 result = (1.0f - t)*a+t*b;
    return result;
}

procedure inline F32 
clamp(F32 value, F32 min, F32 max)
{
    F32 result = (value < min) ? min : value;
    result = (result > max) ? max : result;

    return result;
}

// NOTE(denis): very stupid method to calc ndc.
// Should be like matrix transformation or something.
procedure inline V2 
from_pixel_to_ndc(V2 v, V2 screen)
{
    // Need i left top or left bottom????
    // In world center will be in 0.0 and y will be + in top, x will be + in right.
    V2 result = {};
    result.x = (2.0f*(v.x/screen.x)) - 1.0f;
    result.y = 1.0f - (2.0f*(v.y/screen.y));

    return result;
}

// NOTE(denis) Or just use opereator overloading.
// -- V2 --
procedure inline V2 
v2_make(F32 x, F32 y)
{
    return V2{x, y};
}

procedure inline V2 
v2_add(V2 a, V2 b)
{
    V2 result;
    result.x = a.x + b.x;
    result.y = a.y + b.y;

    return result;
}

procedure inline V2 
v2_scale(V2 a, F32 scale)
{
    V2 result = v2_make(a.x*scale, a.y*scale);
    return result;
}

// NOTE(denis): i am consider to use operator overloading....
procedure inline V2 
v2_hadamard(V2 a, V2 b)
{
    V2 result;
    result.x = a.x * b.x;
    result.y = a.y * b.y;

    return result;
}

procedure inline F32 
v2_cross(V2 a, V2 b)
{
    F32 result = a.x * b.y - a.y * b.x;

    return result;
}

procedure inline F32 
v2_dot(V2 a, V2 b)
{
    F32 result = a.x*b.x + a.y*b.y;

    return result;
}

procedure inline F32 
v2_length_square(V2 A)
{
    F32 result = v2_dot(A, A);

    return result;
}

procedure inline F32 
v2_length(V2 A)
{
    F32 result = square_root(v2_length_square(A));

    return result;
}

procedure inline V2 
v2_normalize(V2 A)
{
    V2 result = v2_scale(A, (1.0f / v2_length(A)));

    return result;
}

procedure inline V2 
v2_normalize_or_zero(V2 A)
{
    V2 result = {};

    F32 length_sq = v2_length_square(A);
    if(length_sq > square(0.0001f))
    {
        result = v2_scale(A, (1.0f / square_root(length_sq)));
    }

    return result;
}

// -- V3 --
procedure inline V3 
v3_make(F32 x, F32 y, F32 z)
{
    return V3{x, y, z};
}

procedure inline V3 
v3_add(V3 a, V3 b)
{
    V3 result;
    result.x = a.x + b.x;
    result.y = a.y + b.y;
    result.z = a.z + b.z;

    return result;
}

procedure inline V3 
v3_scale(V3 a, F32 scale)
{
    V3 result = v3_make(a.x*scale, a.y*scale, a.z*scale);
    return result;
}

procedure inline V3 
v3_hadamard(V3 a, V3 b)
{
    V3 result;
    result.x = a.x * b.x;
    result.y = a.y * b.y;
    result.z = a.z * b.z;

    return result;
}

// NOTE(denis): REMEMBER HOW TO CALC DETERMINANT.
procedure inline V3 
v3_cross(V3 a, V3 b)
{
    V3 result;
    result.x = a.y * b.z - a.z * b.y;
    result.y = a.z * b.x - a.x * b.z;
    result.z = a.x * b.y - a.y * b.x;

    return result;
}

procedure inline F32 
v3_dot(V3 a, V3 b)
{
    F32 result = a.x*b.x + a.y*b.y + a.z*b.z;

    return result;
}

procedure inline F32 
v3_length_square(V3 A)
{
    F32 result = v3_dot(A, A);

    return result;
}

procedure inline F32 
v3_length(V3 A)
{
    F32 result = square_root(v3_length_square(A));

    return result;
}

procedure inline V3 
v3_normalize(V3 A)
{
    V3 result = v3_scale(A, (1.0f / v3_length(A)));

    return result;
}

procedure inline V3 
v3_normalize_or_zero(V3 A)
{
    V3 result = {};

    F32 length_sq = v3_length_square(A);
    if(length_sq > square(0.0001f))
    {
        result = v3_scale(A, (1.0f / square_root(length_sq)));
    }

    return result;
}

// -- V4 --
procedure inline V4 
v4_make(F32 x, F32 y, F32 z, F32 w)
{
    return V4{x, y, z, w};
}

procedure inline V4 
v4_add(V4 a, V4 b)
{
    V4 result;
    result.x = a.x + b.x;
    result.y = a.y + b.y;
    result.z = a.z + b.z;
    result.w = a.w + b.w;

    return result;
}

procedure inline V4 
v4_scale(V4 a, F32 scale)
{
    V4 result = v4_make(a.x*scale, a.y*scale, a.z*scale, a.w*scale);
    return result;
}

procedure inline V4 
v4_hadamard(V4 a, V4 b)
{
    V4 result;
    result.x = a.x * b.x;
    result.y = a.y * b.y;
    result.z = a.z * b.z;
    result.w = a.w * b.w;

    return result;
}

procedure inline F32 
v4_dot(V4 a, V4 b)
{
    F32 result = a.x*b.x + a.y*b.y + a.z*b.z + a.w*b.w;

    return result;
}

// -- Colors --
// NOTE(denis): pack and upnpack U32 color values.
// bgra neede for windows.
// In CPU value store in little-endian
// So if it was BGRA, after build value we get the ARGB!!!
// Every time when i feced with this problem, i fucked up.
procedure inline V4
linear1_to_srgb255(V4 color)
{
    V4 result;

    F32 one255 = 255.0f;

    result.r = one255*square_root(color.r);
    result.g = one255*square_root(color.g);
    result.b = one255*square_root(color.b);
    result.a = one255*color.a;

    return result;
}

procedure inline V4
bgra_unpack_4x8(U32 packed)
{
    // TODO(denis): learn this
    V4 result = v4_make((F32)((packed >> 16) & 0xFF),
                        (F32)((packed >> 8) & 0xFF),
                        (F32)((packed >> 0) & 0xFF),
                        (F32)((packed >> 24) & 0xFF));

    return result;
}

procedure inline U32
bgra_pack_4x8(V4 unpacked)
{
    U32 result = ((round_F32_to_U32(unpacked.a) << 24) |
                  (round_F32_to_U32(unpacked.r) << 16) |
                  (round_F32_to_U32(unpacked.g) << 8)  |
                  (round_F32_to_U32(unpacked.b) << 0));
    
    return result;
}

procedure inline V4
rgba_unpack_4x8(U32 packed)
{

    // TODO(denis): learn this
    V4 result = v4_make((F32)((packed >> 0) & 0xFF),
                        (F32)((packed >> 8) & 0xFF),
                        (F32)((packed >> 16) & 0xFF),
                        (F32)((packed >> 24 & 0xFF)));

    return result;
}

procedure inline U32
rgba_pack_4x8(V4 unpacked)
{
    U32 result = ((round_F32_to_U32(unpacked.a) << 24) |
                  (round_F32_to_U32(unpacked.b) << 16) |
                  (round_F32_to_U32(unpacked.g) << 8)  |
                  (round_F32_to_U32(unpacked.r) << 0));

    return result;

}

procedure F32
exact_linear_to_srgb(F32 l)
{
    l = clamp(l, 0.0f, 1.0f);

    F32 s = l*12.92f;
    if(l > 0.0031308f)
    {
        s = 1.055f*power(l, 1.0f/2.4f) - 0.055f;
    }

    return s;
}

