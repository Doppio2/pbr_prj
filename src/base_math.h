#if !defined(_BASE_MATH_H)
#define _BASE_MATH_H

#include "float.h"

// TODO(denis):
// There is should be more more more variants union of vectors.
// such like .xy, .yz, .uv and etc.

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
inline V2
operator*(F32 a, V2 b)
{
    V2 result;
    result.x = b.x * a;
    result.y = b.y * a;

    return result;
}

inline V2 
operator*(V2 b, F32 a)
{
    V2 result = a*b;

    return result;
}

inline V2 &
operator*=(V2 &a, F32 b)
{
    a = b * a;

    return a;
}

inline 
V2 operator+(V2 a, V2 b)
{
    V2 result;
    result.x = a.x + b.x;
    result.y = a.y + b.y;

    return result;
}

inline V2 &
operator+=(V2 &a, V2 b)
{
    a = a + b;

    return a;
}

inline V2
operator-(V2 a, V2 b)
{
    V2 result;
    result.x = a.x - b.x;
    result.y = a.y - b.y;

    return result;
}

inline V2
operator-(V2 a)
{
    V2 result;
    result.x = -a.x;
    result.y = -a.y;

    return result;
}

inline V2 &
operator-=(V2 &a, V2 b)
{
    a = a - b;

    return a;
}

// -- V3 --
inline V3
operator*(F32 a, V3 b)
{
    V3 result;
    result.x = b.x * a;
    result.y = b.y * a;
    result.z = b.z * a;

    return result;
}

inline V3 
operator*(V3 b, F32 a)
{
    V3 result = a*b;

    return result;
}

inline V3 &
operator*=(V3 &a, F32 b)
{
    a = b * a;

    return a;
}

inline 
V3 operator+(V3 a, V3 b)
{
    V3 result;
    result.x = a.x + b.x;
    result.y = a.y + b.y;
    result.z = a.z + b.z;

    return result;
}

inline V3 &
operator+=(V3 &a, V3 b)
{
    a = a + b;

    return a;
}

inline V3
operator-(V3 a, V3 b)
{
    V3 result;
    result.x = a.x - b.x;
    result.y = a.y - b.y;
    result.z = a.z - b.z;

    return result;
}

inline V3
operator-(V3 a)
{
    V3 result;
    result.x = -a.x;
    result.y = -a.y;
    result.z = -a.z;

    return result;
}

inline V3 &
operator-=(V3 &a, V3 b)
{
    a = a - b;

    return a;
}

// -- V4 --
inline V4
operator*(F32 a, V4 b)
{
    V4 result;
    result.x = b.x * a;
    result.y = b.y * a;
    result.z = b.z * a;
    result.w = b.w * a;

    return result;
}

inline V4 
operator*(V4 b, F32 a)
{
    V4 result = a*b;

    return result;
}

inline V4 &
operator*=(V4 &a, F32 b)
{
    a = b * a;

    return a;
}

inline 
V4 operator+(V4 a, V4 b)
{
    V4 result;
    result.x = a.x + b.x;
    result.y = a.y + b.y;
    result.z = a.z + b.z;
    result.w = a.w + b.w;

    return result;
}

inline V4 &
operator+=(V4 &a, V4 b)
{
    a = a + b;

    return a;
}

inline V4
operator-(V4 a, V4 b)
{
    V4 result;
    result.x = a.x - b.x;
    result.y = a.y - b.y;
    result.z = a.z - b.z;
    result.w = a.w - b.w;

    return result;
}

inline V4
operator-(V4 a)
{
    V4 result;
    result.x = -a.x;
    result.y = -a.y;
    result.z = -a.z;
    result.w = -a.w;

    return result;
}

inline V4 &
operator-=(V4 &a, V4 b)
{
    a = a - b;

    return a;
}

// m4m4
#endif

// TODO(denis): make colors in range 0 - 255.
// NOTE(denis): i considered to use operator overloading.
// Colors.
global_var const V4 ColorRed   = {1.0f, 0.0f, 0.0f, 1.0f};
global_var const V4 ColorGreen = {0.0f, 1.0f, 0.0f, 1.0f};
global_var const V4 ColorBlue  = {0.0f, 0.0f, 1.0f, 1.0f};

#endif
