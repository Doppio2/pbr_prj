#pragma pack(push, 1)
struct Bitmap_Header
{
    u16 file_type;
    u32 file_size;
    u16 reserved1;
    u16 reserved2;
    u32 bitmap_offset;
    u32 size;
    s32 width;
    s32 height;
    u16 planes;
    u16 bits_per_pixel;
    u32 compression;
    u32 size_of_bitmap;
    s32 horz_resolution;
    s32 vert_resoultion;
    u32 color_used;
    u32 colors_important;
};
#pragma pack(pop)

struct Image_U32
{
    u32 width;
    u32 height;
    u32 *pixels;
};

struct Material
{
    f32 scatter;     // TODO(denis): 0 is pure diffuse("chalk"), 1 is pure specular ("mirror").
    V3 emit_color;
    V3 reflect_color;
};

// TODO(denis): These will be probably be reorginzed for SIMD.
struct Plane
{
    V3 n;
    f32 d;
    u32 material_index;
};

struct Sphere
{
    V3 p;
    f32 r;
    u32 material_index;
};

struct World
{
    u32 material_count;
    Material *materials;

    u32 plane_count;
    Plane *planes;

    u32 sphere_count;
    Sphere *spheres;
};

struct Work_Order
{
    World *world;
    Image_U32 image;
    u32 x_min;
    u32 y_min;
    u32 one_past_x_max;
    u32 one_past_y_max; 
};

struct Work_Queue
{
    u32 rays_per_pixel;
    u32 max_bounce_count;

    u32 work_order_count;
    Work_Order *work_orders;

    volatile u64 next_work_order_index;
    volatile u64 bounces_computed;
    volatile u64 tile_retired_count;
};

procedure u64 locked_add_and_return_previous_value(u64 volatile *value, u64 addend);
procedure void create_work_thread(void *parameter);
procedure u32 get_cpu_core_count(void);
