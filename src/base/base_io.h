typedef enum Io_File_Access_Mode
{
  Io_File_Access_Mode_READ  = 1 << 0,
  IO_File_Access_Mode_WRITE = 1 << 1,
} Io_File_Access_Mode;

typedef enum Io_File_Share_Mode
{
  Io_File_Share_Mode_None   = 0,
  Io_File_Share_Mode_READ   = 1 << 0,
  Io_File_Share_Mode_WRITE  = 1 << 1,
  Io_File_Share_Mode_DELETE = 1 << 2,
} Io_File_Share_Mode;

typedef struct File_Handle
{
#if defined(_WIN32)
  HANDLE file;
#endif
} File_Handle;

