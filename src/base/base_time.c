procedure u64 file_get_last_write(File_Handle file_handle)
{
#if defined(_WIN32)
    u64 result;

    FILETIME file_time_write;

    if(!GetFileTime(file_handle.file, NULL, NULL, &file_time_write))
    {
        result = 0;
    }
    else
    {
        result = ((u64)file_time_write.dwHighDateTime << 32) | 
            ((u64)file_time_write.dwLowDateTime);
    }

#else
    Assert(!"Not available on linux");

#endif

    return result;
}
