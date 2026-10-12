// TODO(denis): maybe i should use backend stuff and io_open_file will just macros the use
// os specific function. 
procedure File_Handle io_open_file(String path, U32 access_mode, U32 share_mode)
{
    File_Handle result = {};

#if defined(_WIN32)
    U32 win32_access_mode = 0;
    U32 win32_share_mode = 0;

    if(access_mode & Io_File_Access_Mode_READ)
    {
        win32_access_mode |= GENERIC_READ;
    }
    if(access_mode & IO_File_Access_Mode_WRITE)
    {
        win32_access_mode |= GENERIC_WRITE;
    }

    if(share_mode & Io_File_Share_Mode_READ)
    {
        win32_share_mode |= FILE_SHARE_READ;
    }
    if(share_mode & Io_File_Share_Mode_WRITE)
    {
        win32_share_mode |= FILE_SHARE_WRITE;
    }
    if(share_mode & Io_File_Share_Mode_DELETE)
    {
        win32_share_mode |= FILE_SHARE_DELETE;
    }

    result.file = CreateFileA((LPCSTR)path.data, win32_access_mode, win32_share_mode, 0, OPEN_EXISTING, 0, 0);
#else
    Assert(!"Not finished on other platforms");
#endif

    return result;
}

procedure B32 io_is_file_handle_valid(File_Handle file_handle)
{
    B32 result;

#if defined(_WIN32)
    if(file_handle.file != INVALID_HANDLE_VALUE)
    {
        result = true;
    }
    else
    {
        result = false;
    }
#else
    Assert(!"Not finished on other platforms");
#endif

    return result;
}
