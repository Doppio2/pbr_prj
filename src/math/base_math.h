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
floor(F32 a)
{
    F32 result = floorf(a);
    return result;
}

procedure inline F32
lerp(F32 a, F32 t, F32 b)
{
    F32 result = (1.0f - t)*a+t*b;
    return result;
}

global_var F32 sin_lookup_table[92] = 
{
    0.00000000000000000000E0f,
    1.74524064372835128194E-2f,
    3.48994967025009716460E-2f,
    5.23359562429438327221E-2f,
    6.97564737441253007760E-2f,
    8.71557427476581735581E-2f,
    1.04528463267653471400E-1f,
    1.21869343405147481113E-1f,
    1.39173100960065444112E-1f,
    1.56434465040230869010E-1f,
    1.73648177666930348852E-1f,
    1.90808995376544812405E-1f,
    2.07911690817759337102E-1f,
    2.24951054343864998051E-1f,
    2.41921895599667722560E-1f,
    2.58819045102520762349E-1f,
    2.75637355816999185650E-1f,
    2.92371704722736728097E-1f,
    3.09016994374947424102E-1f,
    3.25568154457156668714E-1f,
    3.42020143325668733044E-1f,
    3.58367949545300273484E-1f,
    3.74606593415912035415E-1f,
    3.90731128489273755062E-1f,
    4.06736643075800207754E-1f,
    4.22618261740699436187E-1f,
    4.38371146789077417453E-1f,
    4.53990499739546791560E-1f,
    4.69471562785890775959E-1f,
    4.84809620246337029075E-1f,
    5.00000000000000000000E-1f,
    5.15038074910054210082E-1f,
    5.29919264233204954047E-1f,
    5.44639035015027082224E-1f,
    5.59192903470746830160E-1f,
    5.73576436351046096108E-1f,
    5.87785252292473129169E-1f,
    6.01815023152048279918E-1f,
    6.15661475325658279669E-1f,
    6.29320391049837452706E-1f,
    6.42787609686539326323E-1f,
    6.56059028990507284782E-1f,
    6.69130606358858213826E-1f,
    6.81998360062498500442E-1f,
    6.94658370458997286656E-1f,
    7.07106781186547524401E-1f,
    7.19339800338651139356E-1f,
    7.31353701619170483288E-1f,
    7.43144825477394235015E-1f,
    7.54709580222771997943E-1f,
    7.66044443118978035202E-1f,
    7.77145961456970879980E-1f,
    7.88010753606721956694E-1f,
    7.98635510047292846284E-1f,
    8.09016994374947424102E-1f,
    8.19152044288991789684E-1f,
    8.29037572555041692006E-1f,
    8.38670567945424029638E-1f,
    8.48048096156425970386E-1f,
    8.57167300702112287465E-1f,
    8.66025403784438646764E-1f,
    8.74619707139395800285E-1f,
    8.82947592858926942032E-1f,
    8.91006524188367862360E-1f,
    8.98794046299166992782E-1f,
    9.06307787036649963243E-1f,
    9.13545457642600895502E-1f,
    9.20504853452440327397E-1f,
    9.27183854566787400806E-1f,
    9.33580426497201748990E-1f,
    9.39692620785908384054E-1f,
    9.45518575599316810348E-1f,
    9.51056516295153572116E-1f,
    9.56304755963035481339E-1f,
    9.61261695938318861916E-1f,
    9.65925826289068286750E-1f,
    9.70295726275996472306E-1f,
    9.74370064785235228540E-1f,
    9.78147600733805637929E-1f,
    9.81627183447663953497E-1f,
    9.84807753012208059367E-1f,
    9.87688340595137726190E-1f,
    9.90268068741570315084E-1f,
    9.92546151641322034980E-1f,
    9.94521895368273336923E-1f,
    9.96194698091745532295E-1f,
    9.97564050259824247613E-1f,
    9.98629534754573873784E-1f,
    9.99390827019095730006E-1f,
    9.99847695156391239157E-1f,
    1.00000000000000000000E0f,
    9.99847695156391239157E-1f,
};

typedef struct Sin_Cos_Result
{
    F32 sin;
    F32 cos;
} Sin_Cos_Result;
procedure inline Sin_Cos_Result
sin_cos(F32 rad, B32 flag)
{
/*
    From https://netlib.org/cephes/

    Cephes Math Library Release 2.1
    Copyright 1987 by Stephen L. Moshier
    Direct inquiries to 30 Frost Street, Cambridge, MA 02140
*/
    // NOTE(denis): ???
    Assert(rad >= -2.0f * Pi32 && rad <= 2.0f * Pi32);

    Sin_Cos_Result result;

    F32 angle_degrees;
    F32 angle_sign;
    F32 offset_degrees;
    U32 table_index; 
    F32 sin_sign;
    F32 sin_offset;
    F32 sin_table;
    F32 cos_sign;
    F32 cos_table;
    F32 cos_offset;

    // Make argument nonnegative.
    angle_sign = 1.0f;
    if(rad < 0.0)
    {
        angle_sign = -1;
        rad = -rad;
    }
    angle_degrees = rad * (180.0f / Pi32);

    //  Find nearest integer to x.
    // Note there should be a domain error test here,
    //  but this is omitted to gain speed.
    table_index = (U32)(angle_degrees + 0.5f);
	// the residual.
    offset_degrees = angle_degrees - (F32)table_index;	

    // Look up the sine and cosine of the integer.
    if(table_index <= 180)
    {
        sin_sign = 1;
        cos_sign = 1;
    }
    else
    {
        sin_sign = -1;
        cos_sign = -1;
        table_index -= 180;
    }

    if(table_index > 90)
    {
        cos_sign = -cos_sign;
        table_index = 180 - table_index;
    }

    sin_table = sin_lookup_table[table_index];
    if(sin_sign < 0)
    {
        sin_table = -sin_table;
    }
    cos_table = sin_lookup_table[90-table_index];
    if(cos_sign < 0)
    {
        cos_table = -cos_table;
    }

    if(!flag)
    {
        if(angle_sign < 0)
        {
            sin_table = -sin_table;
        }

        result.sin = sin_table;
        result.cos = cos_table;
    }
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

    return result;
}

procedure inline F32
sin(F32 rad)
{
    Sin_Cos_Result sin_cos_result = sin_cos(rad, 0);

    return sin_cos_result.sin;
}

procedure inline F32
cos(F32 rad)
{
    Sin_Cos_Result sin_cos_result = sin_cos(rad, 0);

    return sin_cos_result.cos;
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
