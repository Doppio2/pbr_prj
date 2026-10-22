#if !defined(_BASE_MATH_H)
#define _BASE_MATH_H

#include "float.h"
#include "math.h"

// TODO(denis):
// There is should be more more more variants union of vectors.
// such like .xy, .yz, .uv and etc.

// I don't see any reason to leave a non operator overloading functions for vectors.
// Since we have it.
// Maybe some repositioning in this file....  

#define Pi32 3.141592653589793f
#define TaU32 6.283185307179586

typedef union V2
{
    struct
    {
        F32 x;
        F32 y;
    };
    struct
    {
        F32 u;
        F32 v;
    };
    F32 E[2];
} V2;

typedef union V3
{
    struct
    {
        F32 x;
        F32 y;
        F32 z;
    };
    struct
    {
        F32 r;
        F32 g;
        F32 b;
    };
    F32 E[3];
} V3;

typedef union V4
{
    struct
    {
        F32 x;
        F32 y;
        F32 z;
        F32 w;
    };
    struct 
    {
        F32 r;
        F32 g;
        F32 b;
        F32 a;
    };
    F32 E[4];
} V4;

typedef struct XYZ_RGBA_UV_Vertex
{
    V3 pos;
    V4 color;
    V2 uv;
} XYZ_RGBA_UV_Vertex;

// NOTE(denis): i was using it for texutre, 
// now i using vertex struct above this.
typedef struct XYZ_UV_Vertex
{
    V3 pos;
    V2 uv;
} XYZ_UV_Vertex;

// TODO(denis):
// Write operators for math functions.
// It's look more convinient in the code.
#if defined(__cplusplus)
// -- V2 --
procedure inline V2
operator*(F32 a, V2 b)
{
    V2 result;
    result.x = b.x * a;
    result.y = b.y * a;

    return result;
}

procedure inline V2 
operator*(V2 b, F32 a)
{
    V2 result = a*b;

    return result;
}

procedure inline V2 &
operator*=(V2 &a, F32 b)
{
    a = b * a;

    return a;
}

procedure inline 
V2 operator+(V2 a, V2 b)
{
    V2 result;
    result.x = a.x + b.x;
    result.y = a.y + b.y;

    return result;
}

procedure inline V2 &
operator+=(V2 &a, V2 b)
{
    a = a + b;

    return a;
}

procedure inline V2
operator-(V2 a, V2 b)
{
    V2 result;
    result.x = a.x - b.x;
    result.y = a.y - b.y;

    return result;
}

procedure inline V2
operator-(V2 a)
{
    V2 result;
    result.x = -a.x;
    result.y = -a.y;

    return result;
}

procedure inline V2 &
operator-=(V2 &a, V2 b)
{
    a = a - b;

    return a;
}

// -- V3 --
procedure inline V3
operator*(F32 a, V3 b)
{
    V3 result;
    result.x = b.x * a;
    result.y = b.y * a;
    result.z = b.z * a;

    return result;
}

procedure inline V3 
operator*(V3 b, F32 a)
{
    V3 result = a*b;

    return result;
}

procedure inline V3 &
operator*=(V3 &a, F32 b)
{
    a = b * a;

    return a;
}

procedure inline V3 
operator+(V3 a, V3 b)
{
    V3 result;
    result.x = a.x + b.x;
    result.y = a.y + b.y;
    result.z = a.z + b.z;

    return result;
}

procedure inline V3 &
operator+=(V3 &a, V3 b)
{
    a = a + b;

    return a;
}

procedure inline V3
operator-(V3 a, V3 b)
{
    V3 result;
    result.x = a.x - b.x;
    result.y = a.y - b.y;
    result.z = a.z - b.z;

    return result;
}

procedure inline V3
operator-(V3 a)
{
    V3 result;
    result.x = -a.x;
    result.y = -a.y;
    result.z = -a.z;

    return result;
}

procedure inline V3 &
operator-=(V3 &a, V3 b)
{
    a = a - b;

    return a;
}

// -- V4 --
procedure inline V4
operator*(F32 a, V4 b)
{
    V4 result;
    result.x = b.x * a;
    result.y = b.y * a;
    result.z = b.z * a;
    result.w = b.w * a;

    return result;
}

procedure inline V4 
operator*(V4 b, F32 a)
{
    V4 result = a*b;

    return result;
}

procedure inline V4 &
operator*=(V4 &a, F32 b)
{
    a = b * a;

    return a;
}

procedure inline V4 
operator+(V4 a, V4 b)
{
    V4 result;
    result.x = a.x + b.x;
    result.y = a.y + b.y;
    result.z = a.z + b.z;
    result.w = a.w + b.w;

    return result;
}

procedure inline V4 &
operator+=(V4 &a, V4 b)
{
    a = a + b;

    return a;
}

procedure inline V4
operator-(V4 a, V4 b)
{
    V4 result;
    result.x = a.x - b.x;
    result.y = a.y - b.y;
    result.z = a.z - b.z;
    result.w = a.w - b.w;

    return result;
}

procedure inline V4
operator-(V4 a)
{
    V4 result;
    result.x = -a.x;
    result.y = -a.y;
    result.z = -a.z;
    result.w = -a.w;

    return result;
}

procedure inline V4 &
operator-=(V4 &a, V4 b)
{
    a = a - b;

    return a;
}

// m4m4
#endif

procedure inline U32
round_F32_to_U32(F32 value)
{
    U32 result = (U32)(value + 0.5f);

    return result;
}

procedure inline F32
square(F32 a)
{
    F32 result = a * a;

    return result;
}

procedure inline F32 
square_root(F32 a)
{
    // TODO(denis): optimize with SSE.
    F32 result = sqrtf(a);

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
    V2 result = A * (1.0f / v2_length(A));

    return result;
}

procedure inline V2 
v2_normalize_or_zero(V2 A)
{
    V2 result = {};

    F32 length_sq = v2_length_square(A);
    if(length_sq > square(0.0001f))
    {
        result = A * (1.0f / square_root(length_sq));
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
    V3 result = A * (1.0f / v3_length(A));

    return result;
}

procedure inline V3 
v3_normalize_or_zero(V3 A)
{
    V3 result = {};

    F32 length_sq = v3_length_square(A);
    if(length_sq > square(0.0001f))
    {
        result = A * (1.0f / square_root(length_sq));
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
// TODO(denis): make colors in range 0 - 255.
// bgra neede for windows.
// In CPU value store in little-endian
// So if it was BGRA, after build value we get the ARGB!!!
// Every time when i feced with this problem, i fucked up.
global_var const V4 ColorRed   = {1.0f, 0.0f, 0.0f, 1.0f};
global_var const V4 ColorGreen = {0.0f, 1.0f, 0.0f, 1.0f};
global_var const V4 ColorBlue  = {0.0f, 0.0f, 1.0f, 1.0f};

// NOTE(denis): pack and upnpack U32 color values.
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

procedure inline F32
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

#endif
