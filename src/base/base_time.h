// TODO(denis): now i just testing the shader time functions. 
// In future in need to be replaced by some time structure
global_var f32 global_delta_time = 1.0f / 60.0f;
global_var f32 global_total_time = 0.0f;         
global_var f32 global_time_scale = 1.0f;           // For pausing or something.

inline procedure f32
get_delta_time(void)
{
    f32 result = global_delta_time;

    return result;
}

inline procedure f32 
get_total_time(void)
{
    f32 result = global_total_time;

    return result;
}

inline procedure f32 
get_time_scale(void)
{
    f32 result = global_time_scale;

    return result;
}

// When time is come i will write OS Module with file handles and etc.
