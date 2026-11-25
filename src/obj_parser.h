#if !defined(OBJ_PARSER_H)
#define OBJ_PARSER_H

struct Obj_Corner
{
    U32 position;
    U32 texcoord;
    U32 normal;
};

struct Obj_Triangle
{
    Obj_Corner corners[3];
};

struct Obj_Mesh
{
    V3 *positions;
    V2 *texcoords;
    V3 *normals;
    Obj_Triangle *triangles;

    U32 position_count;
    U32 texcoord_count;
    U32 normal_count;
    U32 triangle_count;
};

enum Obj_Error
{
    Obj_Error_None,
    Obj_Error_No_Triangles,
    Obj_Error_Too_Many_Records,
    Obj_Error_Arena_Full,
    Obj_Error_Invalid_Coordinate,
    Obj_Error_Invalid_Index,
    Obj_Error_Face_Not_Triangle,
};

struct Obj_Parse_Result
{
    Obj_Mesh mesh;
    Obj_Error error;
    U64 error_line; // One-based, or zero for an error without a source line.
};

enum Obj_Record
{
    Obj_Record_Skip,
    Obj_Record_Position,
    Obj_Record_Texcoord,
    Obj_Record_Normal,
    Obj_Record_Face,
    Obj_Record_Count,
};

procedure String
obj_next_token(String *line)
{
    while(line->len && char_is_space(line->data[0]))
    {
        ++line->data;
        --line->len;
    }

    size_t len = 0;
    while(len < line->len && line->data[len] != '#' && !char_is_space(line->data[len]))
    {
        ++len;
    }

    String result = string_make_len(line->data, len);
    line->data += len;
    line->len -= len;

    return result;
}

procedure Obj_Record
obj_next_record(String *source, String *line)
{
    U8 *newline = (U8 *)memchr(source->data, '\n', source->len);
    size_t len = newline ? (size_t)(newline - source->data) : source->len;
    *line = string_make_len(source->data, len);

    size_t consumed = len + (newline != 0);
    source->data += consumed;
    source->len -= consumed;

    String name = obj_next_token(line);
    if(name.len == 1)
    {
        if(name.data[0] == 'v')
        {
            return Obj_Record_Position;
        }
        if(name.data[0] == 'f')
        {
            return Obj_Record_Face;
        }
    }
    if(name.len == 2 && name.data[0] == 'v')
    {
        if(name.data[1] == 't')
        {
            return Obj_Record_Texcoord;
        }
        if(name.data[1] == 'n')
        {
            return Obj_Record_Normal;
        }
    }

    return Obj_Record_Skip;
}

procedure B32
obj_read_integer(const U8 **cursor, const U8 *end, U32 *magnitude, B32 *negative)
{
    const U8 *at = *cursor;
    *negative = (at != end && *at == '-');
    if(at != end && (*at == '-' || *at == '+'))
    {
        ++at;
    }

    const U8 *digits = at;
    U64 value = 0;
    while(at != end && (U32)(*at - '0') <= 9)
    {
        value = 10*value + (*at++ - '0');
        if(value > U32Max)
        {
            return false;
        }
    }

    *magnitude = (U32)value;
    *cursor = at;

    return at != digits;
}

procedure B32
obj_read_coordinate(String token, F32 *out)
{
    const U8 *at = token.data;
    const U8 *end = at + token.len;
    B32 negative = (at != end && *at == '-');
    if(at != end && (*at == '-' || *at == '+'))
    {
        ++at;
    }

    U64 mantissa = 0;
    U32 significant_count = 0;
    S64 exponent = 0;
    B32 fractional = false;
    B32 saw_digit = false;
    for(;
        at != end;
        ++at)
    {
        if(*at == '.' && !fractional)
        {
            fractional = true;
            continue;
        }

        U32 digit = (U32)(*at - '0');
        if(digit > 9)
        {
            break;
        }
        saw_digit = true;

        // Keep enough significant digits for an F32. Leading zeroes consume no digits.
        if(significant_count < 17)
        {
            mantissa = 10*mantissa + digit;
            significant_count += (mantissa != 0);
            exponent -= fractional;
        }
        else
        {
            exponent += !fractional;
        }
    }

    if(!saw_digit)
    {
        return false;
    }
    if(at != end && (*at == 'e' || *at == 'E'))
    {
        ++at;

        U32 magnitude;
        B32 exponent_negative;
        if(!obj_read_integer(&at, end, &magnitude, &exponent_negative))
        {
            return false;
        }

        exponent += exponent_negative ? -(S64)magnitude : (S64)magnitude;
    }
    if(at != end)
    {
        return false;
    }

    F64 value = 0;
    if(mantissa != 0 && exponent >= -63)
    {
        if(exponent > 38)
        {
            return false;
        }

        local_persist const F64 powers_of_ten[] =
        {
            1e1, 1e2, 1e4, 1e8, 1e16, 1e32
        };

        U32 magnitude = (U32)(exponent < 0 ? -exponent : exponent);
        F64 scale = 1;
        for(U32 bit = 0;
            magnitude;
            magnitude >>= 1, ++bit)
        {
            if(magnitude & 1)
            {
                scale *= powers_of_ten[bit];
            }
        }

        F64 significand = (F64)(S64)mantissa;
        value = exponent < 0 ? significand / scale : significand * scale;
    }
    if(value > F32Max)
    {
        return false;
    }

    *out = (F32)(negative ? -value : value);

    return true;
}

procedure B32
obj_read_coordinates(String line, F32 *values, U32 count)
{
    for(U32 i = 0;
        i < count;
        ++i)
    {
        if(!obj_read_coordinate(obj_next_token(&line), values + i))
        {
            return false;
        }
    }

    return obj_next_token(&line).len == 0;
}

procedure B32
obj_read_index(const U8 **at, const U8 *end, U32 count, U32 *index)
{
    U32 magnitude;
    B32 negative;
    if(!obj_read_integer(at, end, &magnitude, &negative) || magnitude == 0 || magnitude > count)
    {
        return false;
    }

    *index = negative ? count - magnitude : magnitude - 1;

    return true;
}

procedure B32
obj_read_corner(String token, const Obj_Mesh *mesh, Obj_Corner *corner)
{
    const U8 *at = token.data;
    const U8 *end = at + token.len;

    corner->texcoord = U32Max;
    corner->normal = U32Max;
    if(!obj_read_index(&at, end, mesh->position_count, &corner->position))
    {
        return false;
    }
    if(at != end && *at == '/')
    {
        ++at;
        if(at == end || (*at != '/' && !obj_read_index(&at, end, mesh->texcoord_count, &corner->texcoord)))
        {
            return false;
        }
        if(at != end && *at == '/')
        {
            ++at;
            if(!obj_read_index(&at, end, mesh->normal_count, &corner->normal))
            {
                return false;
            }
        }
    }

    return at == end;
}

// Parse a triangulated Blender OBJ. v/vn use XYZ and vt uses UV. Each face
// references previously defined records. Material and group records are ignored.
// Indices in the mesh are zero-based. A missing UV or normal has index U32Max.
// The mesh lives in arena. The source bytes can be discarded after the call.
procedure Obj_Parse_Result
obj_parse(Arena *arena, String source)
{
    Obj_Parse_Result result = {};
    if(source.len >= 3 && source.data[0] == 0xEF && source.data[1] == 0xBB && source.data[2] == 0xBF)
    {
        string_chop_left(&source, 3);
    }

    U64 counts[Obj_Record_Count] = {};
    String rest = source;
    for(U64 line_number = 1;
        rest.len;
        ++line_number)
    {
        String line;
        Obj_Record record = obj_next_record(&rest, &line);
        if(record != Obj_Record_Skip && ++counts[record] > U32Max)
        {
            result.error = Obj_Error_Too_Many_Records;
            result.error_line = line_number;

            return result;
        }
    }

    if(counts[Obj_Record_Face] == 0)
    {
        result.error = Obj_Error_No_Triangles;

        return result;
    }

    // All element sizes are multiples of their shared alignment. Keep every
    // stream in one allocation and write each element only in the second pass.
    StaticAssert(AlignOf(V3) == AlignOf(V2) && AlignOf(V3) == AlignOf(Obj_Triangle), obj_alignment);

    U64 texcoord_offset = counts[Obj_Record_Position]*sizeof(V3);
    U64 normal_offset = texcoord_offset + counts[Obj_Record_Texcoord]*sizeof(V2);
    U64 triangle_offset = normal_offset + counts[Obj_Record_Normal]*sizeof(V3);
    U64 size = triangle_offset + counts[Obj_Record_Face]*sizeof(Obj_Triangle);
    U64 alignment = Max(DefaultAlign, AlignOf(V3));
    U64 aligned_pos = AlignPow2(arena->pos, alignment);
    if(aligned_pos > arena->memory_size || size > arena->memory_size - aligned_pos)
    {
        result.error = Obj_Error_Arena_Full;

        return result;
    }

    Temp_Arena temp = temp_arena_start(arena);
    U8 *storage = (U8 *)arena_push(arena, size, alignment);

    Obj_Mesh mesh = {};
    mesh.positions = (V3 *)storage;
    mesh.texcoords = (V2 *)(storage + texcoord_offset);
    mesh.normals = (V3 *)(storage + normal_offset);
    mesh.triangles = (Obj_Triangle *)(storage + triangle_offset);

    rest = source;
    for(U64 line_number = 1;
        rest.len;
        ++line_number)
    {
        String line;
        Obj_Record record = obj_next_record(&rest, &line);
        B32 valid_coordinates = true;

        switch(record)
        {
            case Obj_Record_Position:
            {
                valid_coordinates = obj_read_coordinates(line, mesh.positions[mesh.position_count++].E, 3);
            } break;
            case Obj_Record_Texcoord:
            {
                valid_coordinates = obj_read_coordinates(line, mesh.texcoords[mesh.texcoord_count++].E, 2);
            } break;
            case Obj_Record_Normal:
            {
                valid_coordinates = obj_read_coordinates(line, mesh.normals[mesh.normal_count++].E, 3);
            } break;
            case Obj_Record_Face:
            {
                Obj_Triangle *triangle = mesh.triangles + mesh.triangle_count++;
                for(U32 i = 0;
                    i < ArrayCount(triangle->corners);
                    ++i)
                {
                    String token = obj_next_token(&line);
                    if(!token.len)
                    {
                        result.error = Obj_Error_Face_Not_Triangle;

                        break;
                    }
                    if(!obj_read_corner(token, &mesh, triangle->corners + i))
                    {
                        result.error = Obj_Error_Invalid_Index;

                        break;
                    }
                }

                if(!result.error && obj_next_token(&line).len)
                {
                    result.error = Obj_Error_Face_Not_Triangle;
                }
            } break;
            default:
            {
            } break;
        }

        if(!valid_coordinates)
        {
            result.error = Obj_Error_Invalid_Coordinate;
        }
        if(result.error)
        {
            result.error_line = line_number;
            temp_arena_end(temp);

            return result;
        }
    }

    result.mesh = mesh;

    return result;
}

#endif
