#pragma pack(push, 1)
struct Bitmap_Header
{
    U16 file_type;
    U32 file_size;
    U16 reserved1;
    U16 reserved2;
    U32 bitmap_offset;
    U32 size;
    S32 width;
    S32 height;
    U16 planes;
    U16 bits_per_pixel;
    U32 compression;
    U32 size_of_bitmap;
    S32 horz_resolution;
    S32 vert_resoultion;
    U32 color_used;
    U32 colors_important;
};
#pragma pack(pop)

struct Image_U32
{
    U32 width;
    U32 height;
    U32 *pixels;
};

struct Random_Series
{
    Lane_U32 state;
};

struct Material
{
    F32 specular;     // TODO(denis): 0 is pure diffuse("chalk"), 1 is pure specular ("mirror").
    V3 emit_color;
    V3 reflect_color;
};

// TODO(denis): These will be probably be reorginzed for SIMD.
struct Plane
{
    V3 n;
    F32 d;
    U32 material_index;
};

struct Sphere
{
    V3 p;
    F32 r;
    U32 material_index;
};

struct Triangle
{
    U32 position_index[3];
    V3 n;
};

struct Triangle_Mesh
{
    U32 triangle_count;
    Triangle *triangles;
    V3 *positions;

    V3 bounds_min;
    V3 bounds_max;
    U32 material_index;
};

struct World
{
    U32 material_count;
    Material *materials;

    U32 plane_count;
    Plane *planes;

    U32 sphere_count;
    Sphere *spheres;
    U32 mesh_count;
    Triangle_Mesh *meshes;

    V3 camera_pos;
    V3 camera_target;
};

struct Lane_Hit
{
    Lane_F32 distance;
    Lane_U32 material_index;
    Lane_V3 normal;
};

struct Lane_Triangle_Space
{
    Lane_U32 z_is_x;
    Lane_U32 z_is_y;
    Lane_F32 shear_x;
    Lane_F32 shear_y;
    Lane_F32 scale_z;
};

struct Cast_State
{
    // NOTE(denis): In.
    World *world; 
    U32 rays_per_pixel;
    U32 max_bounce_count;
    Random_Series series;

    V3 camera_pos;
    V3 camera_dir_x; 
    V3 camera_dir_y; 
    V3 camera_dir_z;

    F32 film_width;
    F32 film_height;
    F32 half_film_width; 
    F32 half_film_height;
    V3 film_center; 

    F32 half_pixel_width; 
    F32 half_pixel_height;

    F32 film_x; 
    F32 film_y;

    // NOTE(denis): Out.
    V3 final_color;
    U64 bounces_computed;
    U64 loops_computed;
};

// NOTE(denis): In pbrt book in called tileBoudns. 
// Work_Order is more detial version of it. In stores a world and image either.
struct Work_Order
{
    World *world;
    Image_U32 image;
    U32 x_min;
    U32 y_min;
    U32 one_past_x_max;
    U32 one_past_y_max; 

    Random_Series entropy;
};

struct Work_Queue
{
    U32 rays_per_pixel;
    U32 max_bounce_count;

    U32 work_order_count;
    Work_Order *work_orders;

    volatile U64 next_work_order_index;
    volatile U64 bounces_computed;
    volatile U64 loops_computed;
    volatile U64 tile_retired_count;
};

procedure U64 locked_add_and_return_previous_value(U64 volatile *value, U64 addend);
procedure void create_work_thread(void *parameter);
procedure U32 get_cpu_core_count(void);
procedure B32 set_render_data_directory(void);
procedure B32 resolve_scene_path(wchar_t const *path, wchar_t *absolute_path, U32 capacity);
procedure B32 path_to_utf8(wchar_t const *path, char *text, U32 capacity);
procedure B32 scene_file_exists(wchar_t const *path);
procedure B32 read_scene_obj(Arena *arena, wchar_t const *path, String *source);
procedure B32 image_write(Image_U32 image, wchar_t const *output_file_name);
