#if !defined(PATH_TRACE_IO_H)
#define PATH_TRACE_IO_H

#include <windows.h>
#include "base/base_io.h"
#include "base/base_io.c"

procedure B32
set_render_data_directory(void)
{
    WCHAR path[32768];
    U32 length = GetModuleFileNameW(0, path, ArrayCount(path));
    if(length == 0 || length == ArrayCount(path))
    {
        fprintf(stderr, "[ERROR] Unable to locate the executable (Win32 error %lu).\n", GetLastError());
        return false;
    }

    // Strip the executable name and its containing directory.
    for(U32 component = 0;
        component < 2;
        ++component)
    {
        while(length && path[length - 1] != L'\\' && path[length - 1] != L'/')
        {
            --length;
        }

        if(length == 0)
        {
            fprintf(stderr, "[ERROR] Unable to resolve the data directory from the executable path.\n");
            return false;
        }

        --length;
    }

    const WCHAR suffix[] = L"\\data";
    if(length + ArrayCount(suffix) > ArrayCount(path))
    {
        fprintf(stderr, "[ERROR] The data directory path is too long.\n");
        return false;
    }
    memory_copy(path + length, suffix, sizeof(suffix));

    if(!SetCurrentDirectoryW(path))
    {
        fprintf(stderr, "[ERROR] Unable to open the data directory next to build (Win32 error %lu).\n", GetLastError());
        return false;
    }

    return true;
}

procedure B32
resolve_scene_path(wchar_t const *path, wchar_t *absolute_path, U32 capacity)
{
    U32 length = GetFullPathNameW(path, capacity, absolute_path, 0);
    if(length == 0 || length >= capacity)
    {
        fprintf(stderr, "[ERROR] Unable to resolve the supplied OBJ path.\n");
        return false;
    }

    return true;
}

procedure B32
path_to_utf8(wchar_t const *path, char *text, U32 capacity)
{
    B32 result = WideCharToMultiByte(CP_UTF8, 0, path, -1, text, capacity, 0, 0) != 0;

    return result;
}

procedure B32
scene_file_exists(wchar_t const *path)
{
    B32 result = GetFileAttributesW(path) != INVALID_FILE_ATTRIBUTES;

    return result;
}

procedure B32
read_scene_obj(Arena *arena, wchar_t const *path, String *source)
{
    File_Handle file = {CreateFileW(path, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0)};
    if(!io_is_file_handle_valid(file))
    {
        return false;
    }

    B32 result = false;
    LARGE_INTEGER size;
    U64 remaining = arena->memory_size - arena->pos;
    if(GetFileSizeEx(file.file, &size) && size.QuadPart > 0 && (U64)size.QuadPart <= Min(remaining, U32Max))
    {
        U32 count = (U32)size.QuadPart;
        U8 *data = (U8 *)arena_push(arena, count, 1);
        DWORD count_read;
        if(ReadFile(file.file, data, count, &count_read, 0) && count_read == count)
        {
            *source = string_make_len(data, count);
            result = true;
        }
    }
    CloseHandle(file.file);

    return result;
}

procedure B32
image_write(Image_U32 image, WCHAR const *output_file_name)
{
    U32 output_pixel_size = get_total_pixel_size(image);
    Bitmap_Header header = {};
    header.file_type = 0x4D42;
    header.file_size = sizeof(header) + output_pixel_size;
    header.bitmap_offset = sizeof(header);
    header.size = sizeof(header) - 14;
    header.width = image.width;
    header.height = image.height;
    header.planes = 1;
    header.bits_per_pixel = 32;
    header.size_of_bitmap = output_pixel_size;

    WCHAR temp_path[MAX_PATH];
    if(!GetTempFileNameW(L".", L"ptr", 0, temp_path))
    {
        fprintf(stderr, "[ERROR] Unable to create a temporary image (Win32 error %lu).\n", GetLastError());
        return false;
    }

    B32 result = false;
    FILE *out_file = _wfopen(temp_path, L"wb");
    if(out_file)
    {
        result = fwrite(&header, sizeof(header), 1, out_file) == 1 &&
                 fwrite(image.pixels, output_pixel_size, 1, out_file) == 1;
        result &= fclose(out_file) == 0;
    }

    if(result)
    {
        result = MoveFileExW(temp_path, output_file_name, MOVEFILE_REPLACE_EXISTING) != 0;
    }
    if(!result)
    {
        DeleteFileW(temp_path);
        fprintf(stderr, "[ERROR] Unable to save %ls.\n", output_file_name);
    }

    return result;
}

#endif
