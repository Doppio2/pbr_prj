/* 
   NOTE(denis):
   Пока я делаю все по гайду я придерживаюсь C standard lib.
   Как я начну читать книгу и переделывать path tracer в более серьезный, все слои и поменяю на собственный из 
   base.
   Просто щас хочется по-быстрее. 

   Потоки точно надо будет свои оргинизовать.

   1:31:20.

   P.S может быть, это ошибка, т.к я сам не думаю... В любом случае потом я поменяю.
*/

#include <stdio.h>
#include <malloc.h>
#include <stdlib.h>
#include <time.h>

// -- 'Base' module --
// Headers
#include "base/base.h"
// Sources
#include "base/base.c"
// ----

// -- 'Math' module --
#include "base_math.h"
#include "base_math.cpp"

#include "path_tracer.h"

procedure u32
get_total_pixel_size(Image_U32 image)
{
    u32 result = image.width*image.height*sizeof(u32);
    return result;
}

procedure u32 *
get_pixel_pointer(Image_U32 image, u32 x, u32 y)
{
    u32 *result = image.pixels + y*image.width + x;

    return result;
}

// NOTE(denis): allocate the image using malloc.
procedure Image_U32
image_u32_make(u32 width, u32 height)
{
    Image_U32 image = {};
    image.width = width;
    image.height = height;

    u32 output_pixel_size = get_total_pixel_size(image);
    image.pixels = (u32 *)malloc(output_pixel_size);

    return image;
}

procedure void
image_write(Image_U32 image, char *output_file_name)
{
    u32 output_pixel_size = get_total_pixel_size(image);

    Bitmap_Header header = {};

    header.file_type = 0x4D42;
    header.file_size = sizeof(header) + output_pixel_size;
    header.bitmap_offset = sizeof(header);
    header.size = sizeof(header) - 14;
    header.width = image.width;
    header.height = image.height;
    header.planes = 1;
    header.bits_per_pixel = 32;
    header.compression = 0;
    header.size_of_bitmap = output_pixel_size;
    header.horz_resolution = 0;
    header.vert_resoultion = 0;

    FILE *out_file = fopen(output_file_name, "wb");
    if(out_file)
    {
        fwrite(&header, sizeof(header), 1, out_file);
        fwrite(image.pixels, output_pixel_size, 1, out_file);
        fclose(out_file);
    }
    else
    {
        fprintf(stderr, "[ERROR] Unable to write output file %s.\n", output_file_name);
    }
}

procedure f32
random_unilateral(void)
{
    // TODO(denis): _MUST_ replace this with better entropy later. 
    f32 result = (f32)rand() / (f32)RAND_MAX;

    return result;
}

procedure f32
random_bilateral(void)
{
    f32 result = -1.0f + 2.0f*random_unilateral();

    return result;
}

procedure f32
exact_linear_to_srgb(f32 l)
{
    l = clamp(l, 0.0f, 1.0f);

    f32 s = l*12.92f;
    if(l > 0.0031308f)
    {
        s = 1.055f*power(l, 1.0f/2.4f) - 0.055f;
    }

    return s;
}

procedure b32x
render_tile(Work_Queue *queue)
{
    u64 work_order_index = locked_add_and_return_previous_value(&queue->next_work_order_index, 1);
    if(work_order_index >= queue->work_order_count)
    {
        return false; 
    }

    Work_Order *order = queue->work_orders + work_order_index;
    World *world = order->world;
    Image_U32 image = order->image;
    u32 x_min = order->x_min; 
    u32 y_min = order->y_min;
    u32 one_past_x_max = order->one_past_x_max;
    u32 one_past_y_max = order->one_past_y_max;

    V3 camera_pos = v3_make(0, -10, 1);
    V3 camera_dir_z = v3_normalize_or_zero(camera_pos);
    V3 camera_dir_x = v3_normalize_or_zero(v3_cross(v3_make(0, 0, 1), camera_dir_z));
    V3 camera_dir_y = v3_normalize_or_zero(v3_cross(camera_dir_z, camera_dir_x));

    f32 film_dist = 1.0f;
    f32 film_width = 1.0f;
    f32 film_height = 1.0f;
    // NOTE(denis): If our image is wide, we want our film aspect ration
    // be the same, so we need just shrink the height down.
    // Same if our image is like portrait.
    if(image.width > image.height)
    {
        film_height = film_width * ((f32)image.height / (f32)image.width);
    }
    else if(image.height > image.width)
    {
        film_width = film_height * ((f32)image.width / (f32)image.height);
    }

    f32 half_film_width = film_width*0.5f;
    f32 half_film_height = film_height*0.5f;
    V3 film_center = camera_pos - (film_dist*camera_dir_z);

    f32 half_pixel_width = 0.5f / image.width;
    f32 half_pixel_height = 0.5f / image.height;

    u64 bounces_computed = 0;

    u32 rays_per_pixel = queue->rays_per_pixel;
    u32 max_bouce_count = queue->max_bounce_count;
    for(u32 y = y_min;
        y < one_past_y_max;
        y++)
    {
        u32 *out = get_pixel_pointer(image, x_min, y);

        f32 film_y = -1.0f + 2.0f*((f32)y / image.height);
        for(u32 x = x_min;
            x < one_past_x_max;
            x++)
        {
            // TODO(denis): learn this math.
            f32 film_x = -1.0f + 2.0f*((f32)x / image.width);

            V3 final_color = v3_make(0, 0, 0);
            f32 contrib = 1.0f / (f32)rays_per_pixel;
            for(u32 ray_index = 0;
                ray_index < rays_per_pixel;
                ++ray_index)
            {
                f32 off_x = film_x + random_bilateral() * half_pixel_width;
                f32 off_y = film_y + random_bilateral() * half_pixel_height;
                V3 film_position = film_center + off_x*half_film_width*camera_dir_x + off_y*half_film_height*camera_dir_y;

                V3 ray_origin = camera_pos;
                V3 ray_direction = v3_normalize_or_zero(film_position - camera_pos);

                // TODO(denis): This is a completely ad-hoc tolerance for now. 
                f32 tolerance = 0.0001f;
                f32 min_hit_distance = 0.001f;

                V3 sample = v3_make(0, 0, 0);
                V3 attenuation = v3_make(1.0f, 1.0f, 1.0f);

                // TODO(denis): Monte-Carlo termination?
                for(u32 bounce_count = 0;
                    bounce_count < max_bouce_count;
                    ++bounce_count)
                {
                    f32 hit_distance = F32Max;
                    u32 hit_material_index = 0;
                    V3 next_normal = v3_make(0.0f, 0.0f, 0.0f);

                    ++bounces_computed;
                    for(u32 plane_index = 0;
                        plane_index < world->plane_count;
                        ++plane_index)
                    {
                        Plane plane = world->planes[plane_index];

                        f32 denominator = v3_dot(plane.n, ray_direction);
                        if((denominator < -tolerance) || (denominator > tolerance))
                        {
                            f32 t = (-plane.d - v3_dot(plane.n, ray_origin)) / denominator;
                            if((t > min_hit_distance) && t < hit_distance)
                            {
                                hit_distance = t;
                                hit_material_index = plane.material_index;

                                next_normal = plane.n;
                            }
                        }
                    }

                    for(u32 sphere_index = 0;
                            sphere_index < world->sphere_count;
                            ++sphere_index)
                    {
                        Sphere sphere = world->spheres[sphere_index];

                        V3 sphere_relative_ray_origin = ray_origin - sphere.p;

                        f32 a = v3_dot(ray_direction, ray_direction);
                        f32 b = 2.0f*v3_dot(ray_direction, sphere_relative_ray_origin);
                        f32 c = v3_dot(sphere_relative_ray_origin, sphere_relative_ray_origin) - sphere.r*sphere.r;

                        f32 denominator = 2.0f*a; 
                        f32 root_term = square_root(b*b - 4.0f*a*c);
                        if(root_term > tolerance)
                        {
                            f32 tp = (-b + root_term) / denominator;
                            f32 tn = (-b - root_term) / denominator;

                            f32 t = tp;
                            if((tn > min_hit_distance) && (tn < tp))
                            {
                                t = tn;
                            }

                            if((t > min_hit_distance) && t < hit_distance)
                            {
                                hit_distance = t;
                                hit_material_index = sphere.material_index;

                                // TODO(denis): reuse the intersection computation to get the normal out!
                                next_normal = v3_normalize_or_zero(t*ray_direction + sphere_relative_ray_origin);
                            }
                        }
                    }

                    if(hit_material_index)
                    {
                        Material material = world->materials[hit_material_index];

                        // TODO(denis): Real reflectance.
                        sample += v3_hadamard(attenuation, material.emit_color);
                        f32 cos_atten = v3_dot(-ray_direction, next_normal);
                        if(cos_atten < 0)
                        {
                            cos_atten = 0;
                        }
                        attenuation = v3_hadamard(attenuation, cos_atten*material.reflect_color);

                        ray_origin += hit_distance*ray_direction;

                        // TODO(denis): These are not accurate permutations.
                        V3 pure_bounce = ray_direction - 2.0f*v3_dot(ray_direction, next_normal)*next_normal;
                        V3 random_bounce = v3_normalize_or_zero(next_normal + v3_make(random_bilateral(), random_bilateral(), random_bilateral()));
                        ray_direction = v3_normalize_or_zero(v3_lerp(random_bounce, material.scatter, pure_bounce));
                    }
                    else
                    {
                        Material material = world->materials[hit_material_index];
                        sample += v3_hadamard(attenuation, material.emit_color);

                        break;
                    }
                }

                final_color += contrib*sample;
            }

            V4 bmp_color = 
            {
                255.0f*exact_linear_to_srgb(final_color.r),
                255.0f*exact_linear_to_srgb(final_color.g),
                255.0f*exact_linear_to_srgb(final_color.b),
                255.0f,
            };

            u32 bmp_value = bgra_pack_4x8(bmp_color);

            //                                     a r g b      a r g b
            *out++ = bmp_value;   // (y < 32) ? 0xFFFF0000 : 0xFF0000FF;
        }
    }

    locked_add_and_return_previous_value(&queue->bounces_computed, bounces_computed);
    locked_add_and_return_previous_value(&queue->tile_retired_count, 1);

    return true;
}

int main()
{
    printf("CLOCK_PER_SEC %d\n", CLOCKS_PER_SEC);

    Image_U32 image = image_u32_make(1280, 720);

    Material materials[7] = {};
    materials[0].emit_color    = v3_make(0.3f, 0.4f, 0.5f); 
    materials[1].reflect_color = v3_make(0.5f, 0.5f, 0.5f); 
    materials[2].reflect_color = v3_make(0.7f, 0.5f, 0.3f); 
    materials[3].emit_color = v3_make(4.0f, 0.0f, 0.0f); 
    materials[4].reflect_color = v3_make(0.2f, 0.8f, 0.2f); 
    materials[4].scatter = 0.7f;
    materials[5].reflect_color = v3_make(0.4f, 0.8f, 0.9f); 
    materials[5].scatter = 0.85f;
    materials[6].reflect_color = v3_make(0.95f, 0.95f, 0.95f); 
    materials[6].scatter = 1.0f;

    Plane planes[1] = {};
    planes[0].n = v3_make(0, 0, 1);
    planes[0].d = 0;
    planes[0].material_index = 1;

    Sphere spheres[5] = {};
    spheres[0].p = v3_make(0, 0, 0);
    spheres[0].r = 1.0f;
    spheres[0].material_index = 2;
    spheres[1].p = v3_make(3, -2, 0);
    spheres[1].r = 1.0f;
    spheres[1].material_index = 3;
    spheres[2].p = v3_make(-2, -1, 2);
    spheres[2].r = 1.0f;
    spheres[2].material_index = 4;
    spheres[3].p = v3_make(1, -1, 3);
    spheres[3].r = 1.0f;
    spheres[3].material_index = 5;
    spheres[4].p = v3_make(-2, 3, 0);
    spheres[4].r = 2.0f;
    spheres[4].material_index = 6;

    World world = {};
    world.material_count = ArrayCount(materials); 
    world.materials = materials;
    world.plane_count = ArrayCount(planes);
    world.planes = planes;
    world.sphere_count = ArrayCount(spheres);
    world.spheres = spheres;

    u32 core_count = get_cpu_core_count();
    u32 tile_width = image.width / core_count;
    u32 tile_height = tile_width;
    // TODO(denis): find the sweet spot on my machine.
    tile_width = tile_height = 64;
    u32 tile_count_x = (image.width + tile_width - 1) / tile_width;
    u32 tile_count_y = (image.height + tile_height - 1) / tile_height;
    u32 total_tile_count = tile_count_x*tile_count_y;

    Work_Queue queue = {};
    queue.work_orders = (Work_Order *)malloc(total_tile_count*sizeof(Work_Order));
    queue.max_bounce_count = 8;
    queue.rays_per_pixel = 1024;

    printf("Configuration: %d cores with %d %d%d (%dk/tile) tiles\n", 
           core_count, total_tile_count, tile_width, tile_height, tile_width*tile_height*4/1024);
    printf("Quality: %d rays/pixel, %d bounces(max) per ray\n",
            queue.rays_per_pixel, queue.max_bounce_count);

    for(u32 tile_y = 0;
        tile_y < tile_count_y;
        tile_y++)
    {
        u32 min_y = tile_y*tile_height;
        u32 one_past_max_y = min_y + tile_height; 
        if(one_past_max_y > image.height)
        {
            one_past_max_y = image.height;
        }

        for(u32 tile_x = 0;
            tile_x < tile_count_x;
            ++tile_x)
        {
            u32 min_x = tile_x*tile_width;
            u32 one_past_max_x = min_x + tile_width; 
            if(one_past_max_x > image.width)
            {
                one_past_max_x = image.width;
            }

            Work_Order *order = queue.work_orders + queue.work_order_count++;
            Assert(queue.work_order_count <= total_tile_count);

            order->world = &world;
            order->image = image;
            order->x_min = min_x;
            order->y_min = min_y;
            order->one_past_x_max = one_past_max_x;
            order->one_past_y_max = one_past_max_y; 
        }
    }
    Assert(queue.work_order_count == total_tile_count);

    // NOTE(denis): this locked add stricly for fencing? 
    locked_add_and_return_previous_value(&queue.next_work_order_index, 0);

    clock_t start_clock = clock();

    for(u32 core_index = 1;
        core_index < core_count;
        ++core_index)
    {
        create_work_thread(&queue);
    }

    while(queue.tile_retired_count < total_tile_count)
    {
        // We want printing thigs out when there is a tiles
        // Otherwise we will get like 99% 99% 99% 99% 99% 99%
        if(render_tile(&queue))
        {
            fprintf(stderr, "\rRaycasting %d%%...   ", 100*(u32)queue.tile_retired_count / total_tile_count);
            fflush(stdout);
        }
    }

    clock_t end_clock = clock();
    clock_t time_elapsed = end_clock - start_clock;

    fprintf(stderr, "\n");
    printf("Raycasting time: %dms\n", time_elapsed);
    printf("Total bounces: %llu\n", queue.bounces_computed);
    printf("Total bounces: %fms/bounce\n", (f64)time_elapsed / (f64)queue.bounces_computed);

    image_write(image, "test.bmp");

    fprintf(stderr, "\nDone. \n");

    return 0;
}

#if PATH_TRACER_WIN32
#include "win32_path_tracer.cpp"
#else
#error "You need to define a platform!"
#endif
