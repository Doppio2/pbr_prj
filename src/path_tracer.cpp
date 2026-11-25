/* 
   NOTE(denis):
   Пока я делаю все по гайду я придерживаюсь C standard lib.
   Как я начну читать книгу и переделывать path tracer в более серьезный, все слои и поменяю на собственный из 
   base.

   Потоки точно надо будет свои оргинизовать.

   TODO(denis): По проекту.
*/

#define SCENE_ROOM 1
#define SCENE_SPHERES 2
#define SCENE SCENE_ROOM

#include <stdio.h>
#include <malloc.h>
#include <stdlib.h>
#include <time.h>

// -- 'Base' module --
// Headers
#include "base/base.h"
#include "base/base_arena_allocator.h"
#include "base/base_string.h"
// Sources
#include "base/base.c"
#include "base/base_arena_allocator.c"
#include "base/base_string.c"
// ----

// -- One header math stuff --
#include "math/base_math.h"
#include "math/lane_math.h"

#include "path_tracer.h"
#include "path_tracer_intersections.h"
#include "obj_parser.h"

// -- Statistics--
procedure Lane_U32 
xor_shift32(Random_Series *series)
{
    Lane_U32 x = series->state;

    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;

    series->state = x;

    return x;
}

procedure Lane_F32
random_unilateral(Random_Series *series)
{
    Lane_F32 result = lane_f32_from_lane_u32(xor_shift32(series) >> 8) * (1.0f / 16777216.0f);

    return result;
}

procedure Lane_F32
random_bilateral(Random_Series *series)
{
    Lane_F32 result = -1.0f + 2.0f*random_unilateral(series);

    return result;
}


// n - is first sampling strategy(for example BSDF)
// g - is the seond sampling stragegy(for example ) 
// https://www.pbr-book.org/4ed/Monte_Carlo_Integration/Improving_Efficiency#fragment-SamplingInlineFunctions-0
// Balance is..... balance heuristic, the power one make weak sampling strategy more weak, and the powerfull one more... powerfull.
procedure Lane_F32 
balance_heuristic(Lane_F32 nf, Lane_F32 fPdf, Lane_F32 ng, Lane_F32 gPdf) 
{
    Lane_F32 result =  (nf * fPdf) / (nf * fPdf + ng * gPdf);

    return result;
}

procedure Lane_F32
power_heuristic(Lane_F32 nf, Lane_F32 fPdf, Lane_F32 ng, Lane_F32 gPdf) 
{
    Lane_F32 f = nf * fPdf, g = ng * gPdf;
    Lane_F32 result = square(f) / (square(f) + square(g));
    return result;
}

procedure Lane_V3
sample_uniform_hemisphere(Random_Series *series, Lane_V3 normal)
{
    Lane_F32 z = random_unilateral(series);
    Lane_F32 r = square_root(lane_max(lane_f32_from_f32(0.0f), lane_f32_from_f32(1.0f) - square(z)));
    Lane_F32 phi = 2*Pi32*random_unilateral(series);

    Lane_Sin_Cos_Result phi_sin_cos = sin_cos(phi, lane_u32_from_u32(1));

    // The +Z hemisphere supplies one direction per antipodal pair.
    // Pick the direction in each pair that faces the surface normal.
    Lane_V3 result = lane_v3_make(r*phi_sin_cos.cos, r*phi_sin_cos.sin, z);
    Lane_U32 wrong_side_mask = v3_dot(result, normal) < 0.0f;
    v3_conditional_assign(&result, wrong_side_mask, -result);

    return result;
}

procedure Lane_F32
uniform_hemisphere_pdf(void)
{
    Lane_F32 result = lane_f32_from_f32(1.0f) / (lane_f32_from_f32(2.0f) * Pi32);

    return result;
}

procedure U32
get_total_pixel_size(Image_U32 image)
{
    U32 result = image.width*image.height*sizeof(U32);
    return result;
}

procedure U32 *
get_pixel_pointer(Image_U32 image, U32 x, U32 y)
{
    U32 *result = image.pixels + y*image.width + x;

    return result;
}

// NOTE(denis): allocate the image using malloc.
procedure Image_U32
image_U32_make(U32 width, U32 height)
{
    Image_U32 image = {};
    image.width = width;
    image.height = height;

    U32 output_pixel_size = get_total_pixel_size(image);
    image.pixels = (U32 *)malloc(output_pixel_size);

    return image;
}

template<B32 use_meshes>
procedure void
cast_sample_rays(Cast_State *state)
{
    // In.
    World *world = state->world;
    U32 rays_per_pixel = state->rays_per_pixel;
    U32 max_bounce_count = state->max_bounce_count;
    Lane_F32 film_width = lane_f32_from_f32(state->film_width);
    Lane_F32 film_height = lane_f32_from_f32(state->film_height);
    Lane_F32 half_pixel_width = lane_f32_from_f32(state->half_pixel_width); 
    Lane_F32 half_pixel_height = lane_f32_from_f32(state->half_pixel_height);
    Lane_F32 film_x = state->film_x + half_pixel_width;
    Lane_F32 film_y = state->film_y + half_pixel_height;
    Lane_V3  film_center = lane_v3_from_v3(state->film_center); 
    Lane_F32 half_film_width = lane_f32_from_f32(state->half_film_width);
    Lane_F32 half_film_height = lane_f32_from_f32(state->half_film_height);
    Lane_V3  camera_dir_x = lane_v3_from_v3(state->camera_dir_x); 
    Lane_V3  camera_dir_y = lane_v3_from_v3(state->camera_dir_y); 
    Lane_V3  camera_dir_z = lane_v3_from_v3(state->camera_dir_z); 
    Lane_V3  camera_pos = lane_v3_from_v3(state->camera_pos);
    Random_Series series = state->series;

    // NOTE(denis): Are we woried about wrapping here?
    Lane_U32 bounces_computed = lane_u32_from_u32(0);
    U64 loops_computed = 0; 
    Lane_V3 final_color = {};

    U32 lane_width = LANE_WIDTH;
    U32 lane_ray_count = rays_per_pixel / lane_width;
    Assert((lane_ray_count*LANE_WIDTH) == rays_per_pixel);

    F32 contrib = 1.0f / ((F32)(rays_per_pixel));
    for(U32 ray_index = 0;
        ray_index < lane_ray_count;
        ++ray_index)
    {
        // TODO(denis): add stratification.
        Lane_F32 off_x = film_x + random_bilateral(&series) * half_pixel_width;
        Lane_F32 off_y = film_y + random_bilateral(&series) * half_pixel_height;
        Lane_V3 film_position = film_center + off_x*half_film_width*camera_dir_x + off_y*half_film_height*camera_dir_y;

        Lane_V3 ray_origin = camera_pos;
        Lane_V3 ray_direction = v3_normalize_or_zero(film_position - camera_pos);

        // TODO(denis): This is a completely ad-hoc tolerance for now. 
        Lane_F32 tolerance = lane_f32_from_f32(0.0001f);
        Lane_F32 min_hit_distance = lane_f32_from_f32(0.001f);

        Lane_V3 sample = lane_v3_from_v3(v3_make(0, 0, 0));
        Lane_V3 attenuation = lane_v3_from_v3(v3_make(1.0f, 1.0f, 1.0f));

        Lane_U32 lane_mask = lane_u32_from_u32(0xFFFFFFFF);

        // TODO(denis): Monte-Carlo termination?
        for(U32 bounce_count = 0;
            bounce_count < max_bounce_count;
            ++bounce_count)
        {
            Lane_Hit hit =
            {
                lane_f32_from_f32(F32Max),
                lane_u32_from_u32(0),
                lane_v3_from_v3(v3_make(0, 0, 0)),
            };

            Lane_U32 lane_increment = lane_u32_from_u32(1);
            bounces_computed += (lane_increment & lane_mask);
            loops_computed += LANE_WIDTH;

            for(U32 plane_index = 0;
                plane_index < world->plane_count;
                ++plane_index)
            {
                intersect_plane(world->planes[plane_index], ray_origin, ray_direction,
                                tolerance, min_hit_distance, &hit);
            }

            for(U32 sphere_index = 0;
                sphere_index < world->sphere_count;
                ++sphere_index)
            {
                intersect_sphere(world->spheres[sphere_index], ray_origin, ray_direction,
                                 tolerance, min_hit_distance, &hit);
            }

            if(use_meshes)
            {
                intersect_meshes(world, ray_origin, ray_direction, min_hit_distance, lane_mask, &hit);
            }

            //
            // TODO(denis): n-way load
            //

            // NOTE(denis): it's ANTI BLAZING FAST
            Lane_V3 material_emit_color = lane_mask & v3_gather_member(world->materials, hit.material_index, emit_color);
            Lane_V3 material_reflect_color = v3_gather_member(world->materials, hit.material_index, reflect_color);
            Lane_F32 material_specular = f32_gather_member(world->materials, hit.material_index, specular);

            //
            // 
            //

            sample += v3_hadamard(attenuation, material_emit_color);
            lane_mask &= (hit.material_index != lane_u32_from_u32(0));

            if(mask_is_zeroed(lane_mask))
            {
                break;
            }
            else
            {
                // NOTE(denis): from PBRT book.
                // SampledSpectrum fcos = bsdf.f(wo, wp) * AbsDot(wp, isect.shading.n);

                // if (!fcos)
                //     return Le;
                // NOTE(denis):
                //
                // Впадлу писать на английском.
                //
                // Текущая модель такая:
                // Считаем wo и wp, где WO старый вектор от нормали, куда мы попадаем, 
                // а wp новый рандомный.
                // Далее считаем pdf и brdf
                // считаем косинус угла между нормалью и новым рандомным вектором, дальше считаем attenuation 
                // с учетом pdf, brdf и т.д/ 
                //
                //
                // diffuse_mask выбирается полностью рандомно.
                // Усреднение получается так -
                // условно 1024 rays per sample, specular 0.7, то с шансом 70% мы будем отражать свет
                // а с шансом 30% цвет будет матовый.
                Lane_U32 diffuse_mask = random_unilateral(&series) >= material_specular;

                Lane_V3 pure_bounce = ray_direction - 2.0f*v3_dot(ray_direction, hit.normal)*hit.normal;

                Lane_V3 random_bounce = sample_uniform_hemisphere(&series, hit.normal);

                // wo - old ray_direction from the normal.
                // wp - new random direction in sphere.
                Lane_V3 wo = -ray_direction;
                Lane_V3 wp = pure_bounce;

                v3_conditional_assign(&wp, diffuse_mask, random_bounce);

                Lane_F32 pdf = uniform_hemisphere_pdf();
                Lane_V3 brdf = material_reflect_color*lane_f32_from_f32(1.0f/Pi32);

                // TODO(denis): Real reflectance.
                Lane_F32 cos_atten = lane_max(v3_dot(wp, hit.normal), lane_f32_from_f32(0.0f));

                Lane_V3 mirror_attenuation  = v3_hadamard(attenuation, material_reflect_color);
                Lane_V3 diffuse_attenuation = v3_hadamard(attenuation, brdf)*(cos_atten/pdf);
                attenuation = mirror_attenuation;
                v3_conditional_assign(&attenuation, diffuse_mask, diffuse_attenuation);

                ray_origin += hit.distance*ray_direction;
                ray_direction = wp;
            }
        }

        final_color += lane_f32_from_f32(contrib)*sample;
    }

    state->bounces_computed += u32_horizontal_add(bounces_computed); 
    state->loops_computed += loops_computed;
    state->final_color = v3_horizontal_add(final_color);
    state->series = series;
}

procedure B32X
render_tile(Work_Queue *queue)
{
    U64 work_order_index = locked_add_and_return_previous_value(&queue->next_work_order_index, 1);
    if(work_order_index >= queue->work_order_count)
    {
        return false; 
    }

    Work_Order *order = queue->work_orders + work_order_index;

    Image_U32 image = order->image;
    U32 x_min = order->x_min; 
    U32 y_min = order->y_min;
    U32 one_past_x_max = order->one_past_x_max;
    U32 one_past_y_max = order->one_past_y_max;
    F32 film_dist = 1.0f;

    Cast_State state;

    state.world = order->world;
    state.rays_per_pixel = queue->rays_per_pixel;
    state.max_bounce_count = queue->max_bounce_count;
    state.series = order->entropy;

    state.camera_pos = order->world->camera_pos;
    state.camera_dir_z = v3_normalize_or_zero(state.camera_pos - order->world->camera_target);
    state.camera_dir_x = v3_normalize_or_zero(v3_cross(v3_make(0, 0, 1), state.camera_dir_z));
    state.camera_dir_y = v3_normalize_or_zero(v3_cross(state.camera_dir_z, state.camera_dir_x));

    state.film_width = 1.0f;
    state.film_height = 1.0f;
    // NOTE(denis): If our image is wide, we want our film aspect ration
    // be the same, so we need just shrink the height down.
    // Same if our image is like portrait.
    if(image.width > image.height)
    {
        state.film_height = state.film_width * ((F32)image.height / (F32)image.width);
    }
    else if(image.height > image.width)
    {
        state.film_width = state.film_height * ((F32)image.width / (F32)image.height);
    }

    state.half_film_width = state.film_width*0.5f;
    state.half_film_height = state.film_height*0.5f;
    state.film_center = state.camera_pos - (film_dist*state.camera_dir_z);

    state.half_pixel_width = 1.0f / image.width;
    state.half_pixel_height = 1.0f / image.height;

    state.bounces_computed = 0;
    state.loops_computed = 0;
    void (*cast)(Cast_State *) = order->world->mesh_count ? cast_sample_rays<true> : cast_sample_rays<false>;

    for(U32 y = y_min;
        y < one_past_y_max;
        y++)
    {
        U32 *out = get_pixel_pointer(image, x_min, y);

        state.film_y = -1.0f + 2.0f*((F32)y / image.height);
        for(U32 x = x_min;
            x < one_past_x_max;
            x++)
        {
            // TODO(denis): learn this math.
            state.film_x = -1.0f + 2.0f*((F32)x / image.width);

            cast(&state);

            V4 bmp_color = 
            {
                255.0f*exact_linear_to_srgb(state.final_color.r),
                255.0f*exact_linear_to_srgb(state.final_color.g),
                255.0f*exact_linear_to_srgb(state.final_color.b),
                255.0f,
            };

            U32 bmp_value = bgra_pack_4x8(bmp_color);

            //                                     a r g b      a r g b
            *out++ = bmp_value;   // (y < 32) ? 0xFFFF0000 : 0xFF0000FF;
        }
    }

    locked_add_and_return_previous_value(&queue->bounces_computed, state.bounces_computed);
    locked_add_and_return_previous_value(&queue->loops_computed, state.loops_computed);
    locked_add_and_return_previous_value(&queue->tile_retired_count, 1);

    return true;
}

procedure B32
load_obj_mesh(Arena *arena, Arena *scratch, wchar_t const *path, U32 material_index, Triangle_Mesh *mesh)
{
    char path_text[4096];
    char const *file_name = path_to_utf8(path, path_text, ArrayCount(path_text)) ? path_text : "OBJ file";

    String source;
    if(!read_scene_obj(scratch, path, &source))
    {
        fprintf(stderr, "[ERROR] Unable to read %s.\n", file_name);
        return false;
    }

    Obj_Parse_Result parsed = obj_parse(scratch, source);
    if(parsed.error)
    {
        fprintf(stderr, "[ERROR] OBJ %s, line %llu, parse error %d.\n",
                file_name, parsed.error_line, (int)parsed.error);
        return false;
    }

    Obj_Mesh *obj = &parsed.mesh;
    U64 positions_size = obj->position_count*sizeof(V3);
    U64 triangles_offset = AlignPow2(positions_size, AlignOf(Triangle));
    U64 size = triangles_offset + obj->triangle_count*sizeof(Triangle);
    U64 start = AlignPow2(arena->pos, DefaultAlign);
    if(start > arena->memory_size || size > arena->memory_size - start)
    {
        fprintf(stderr, "[ERROR] Scene arena is full while loading %s.\n", file_name);
        return false;
    }

    U8 *storage = (U8 *)arena_push(arena, size, DefaultAlign);
    mesh->positions = (V3 *)storage;
    mesh->triangles = (Triangle *)(storage + triangles_offset);
    mesh->material_index = material_index;
    mesh->triangle_count = 0;
    memory_copy(mesh->positions, obj->positions, positions_size);

    for(U32 triangle_index = 0;
        triangle_index < obj->triangle_count;
        ++triangle_index)
    {
        Obj_Corner const *corners = obj->triangles[triangle_index].corners;
        U32 p0_index = corners[0].position;
        U32 p1_index = corners[1].position;
        U32 p2_index = corners[2].position;
        V3 p0 = mesh->positions[p0_index];
        V3 p1 = mesh->positions[p1_index];
        V3 p2 = mesh->positions[p2_index];
        V3 n = v3_cross(p1 - p0, p2 - p0);
        F32 normal_length_sq = v3_length_square(n);
        if(normal_length_sq > 0.0f && normal_length_sq <= F32Max)
        {
            Triangle *triangle = mesh->triangles + mesh->triangle_count++;
            triangle->position_index[0] = p0_index;
            triangle->position_index[1] = p1_index;
            triangle->position_index[2] = p2_index;
            triangle->n = n*(1.0f / square_root(normal_length_sq));
        }
    }

    if(mesh->triangle_count == 0)
    {
        fprintf(stderr, "[ERROR] OBJ %s has no nondegenerate triangles.\n", file_name);
        return false;
    }

    for(U32 axis = 0;
        axis < 3;
        ++axis)
    {
        F32 bound_min = F32Max;
        F32 bound_max = -F32Max;
        for(U32 position_index = 0;
            position_index < obj->position_count;
            ++position_index)
        {
            F32 p = mesh->positions[position_index].E[axis];
            bound_min = Min(bound_min, p);
            bound_max = Max(bound_max, p);
        }

        // Expand the slabs slightly to keep rounded edge hits in the candidate set.
        F32 pad = (4.0f*FLT_EPSILON)*Max(1.0f, Max(fabsf(bound_min), fabsf(bound_max)));
        mesh->bounds_min.E[axis] = bound_min - pad;
        mesh->bounds_max.E[axis] = bound_max + pad;
    }

    printf("Loaded OBJ %s: %u triangles\n", file_name, mesh->triangle_count);

    return true;
}

procedure B32
load_room(World *world, Arena *arena)
{
    wchar_t const *paths[] =
    {
        L"room_scene_data/walls.obj",
        L"room_scene_data/floor.obj",
        L"room_scene_data/ball.obj",
        L"room_scene_data/lantern.obj",
        L"room_scene_data/frame.obj",
    };

    local_persist Material materials[ArrayCount(paths) + 1] = {};
    materials[0].emit_color    = v3_make(0.09f, 0.15f, 0.23f);
    materials[1].reflect_color = v3_make(0.16f, 0.25f, 0.34f);
    materials[2].reflect_color = v3_make(0.36f, 0.38f, 0.43f);
    materials[3].reflect_color = v3_make(0.10f, 0.67f, 0.49f);
    materials[4].emit_color    = v3_make(5.50f, 2.75f, 0.94f);
    materials[5].reflect_color = v3_make(0.20f, 0.14f, 0.10f);

    world->materials = materials;
    world->material_count = ArrayCount(materials);
    world->camera_pos = v3_make(2.75f, -7.60f, 2.50f);
    world->camera_target = v3_make(0.25f, 0.50f, 1.26f);
    world->mesh_count = ArrayCount(paths);
    world->meshes = push_array_no_zero(arena, Triangle_Mesh, world->mesh_count);

    Arena *scratch = arena_alloc(Megabytes(1));
    B32 result = true;
    U32 triangle_count = 0;
    for(U32 mesh_index = 0;
        mesh_index < world->mesh_count;
        ++mesh_index)
    {
        Triangle_Mesh *mesh = world->meshes + mesh_index;
        if(!load_obj_mesh(arena, scratch, paths[mesh_index], mesh_index + 1, mesh))
        {
            result = false;
            break;
        }
        triangle_count += mesh->triangle_count;
        arena_clear(scratch);
    }
    arena_free(scratch);

    if(result)
    {
        printf("Room: %u meshes, %u triangles\n", world->mesh_count, triangle_count);
    }

    return result;
}

procedure B32
load_user_scene(World *world, Arena *arena, wchar_t const *path)
{
    Triangle_Mesh *mesh = push_struct_no_zero(arena, Triangle_Mesh);
    Arena *scratch = arena_alloc(LargeArenaDefaultSize);
    B32 loaded = load_obj_mesh(arena, scratch, path, 1, mesh);
    arena_free(scratch);
    if(!loaded)
    {
        return false;
    }

    V3 center = 0.5f*mesh->bounds_min + 0.5f*mesh->bounds_max;
    F32 radius = v3_length(mesh->bounds_max - center);
    if(!(radius >= 0.001f && radius <= F32Max / 8.0f))
    {
        fprintf(stderr, "[ERROR] Scene bounds are outside the renderer's supported range.\n");
        return false;
    }

    local_persist Material materials[4] = {};
    materials[0].emit_color    = v3_make(0.25f, 0.33f, 0.45f);
    materials[1].reflect_color = v3_make(0.76f, 0.73f, 0.68f);
    materials[2].reflect_color = v3_make(0.33f, 0.36f, 0.40f);
    materials[3].emit_color    = v3_make(5.0f, 4.2f, 3.4f);

    local_persist Plane floor;
    floor.n = v3_make(0, 0, 1);
    floor.d = -mesh->bounds_min.z + 0.01f*radius;
    floor.material_index = 2;

    local_persist Sphere light;
    light.p = center + radius*v3_make(-3.0f, -2.5f, 3.0f);
    light.r = radius;
    light.material_index = 3;

    world->material_count = ArrayCount(materials);
    world->materials = materials;
    world->plane_count = 1;
    world->planes = &floor;
    world->sphere_count = 1;
    world->spheres = &light;
    world->mesh_count = 1;
    world->meshes = mesh;
    world->camera_pos = center + (4.5f*radius)*v3_normalize(v3_make(3, -8, 3));
    world->camera_target = center;

    return true;
}

procedure World
spheres_world_make(void)
{
    local_persist Material materials[7] = {};
    materials[0].emit_color    = v3_make(0.3f, 0.4f, 0.5f); 
    materials[1].reflect_color = v3_make(0.5f, 0.5f, 0.5f); 
    materials[1].specular      = 0.0f;
    materials[2].reflect_color = v3_make(0.7f, 0.5f, 0.3f); 
    materials[2].specular      = 1.0f;
    materials[3].emit_color    = v3_make(4.0f, 0.0f, 0.0f); 
    materials[4].reflect_color = v3_make(0.2f, 0.8f, 0.2f); 
    materials[4].specular      = 1.0f;
    materials[5].reflect_color = v3_make(0.4f, 0.8f, 0.9f); 
    materials[5].specular      = 0.7f;
    materials[6].reflect_color = v3_make(0.95f, 0.95f, 0.95f); 
    materials[6].specular      = 1.0f;

    local_persist Plane planes[2] = {};
    planes[0].n = v3_make(0, 0, 1);
    planes[0].d = 0;
    planes[0].material_index = 1;

    planes[1].n = v3_make(1, 0, 0);
    planes[1].d = 2;
    planes[1].material_index = 6;

    //planes[2].n = v3_make(0, 1, 0);
    //planes[2].d = -10;
    //planes[2].material_index = 4;

    local_persist Sphere spheres[3] = {};
    //spheres[0].p = v3_make(0, 0, 0);
    //spheres[0].r = 1.0f;
    //spheres[0].material_index = 2;
    spheres[0].p = v3_make(1, -2, 0);
    spheres[0].r = 1.0f;
    spheres[0].material_index = 3;

    spheres[1].p = v3_make(1, 4, 0);
    spheres[1].r = 1.0f;
    spheres[1].material_index = 2;

    spheres[2].p = v3_make(1, 10, 0);
    spheres[2].r = 1.0f;
    spheres[2].material_index = 4;

    //spheres[2].p = v3_make(-2, -1, 2);
    //spheres[2].r = 1.0f;
    //spheres[2].material_index = 4;
    //spheres[3].p = v3_make(1, -1, 3);
    //spheres[3].r = 1.0f;
    //spheres[3].material_index = 5;
    //spheres[1].p = v3_make(5, -2, 0);
    //spheres[1].r = 2.0f;
    //spheres[1].material_index = 6;

    World world = {};
    world.material_count = ArrayCount(materials); 
    world.materials = materials;
    world.plane_count = ArrayCount(planes);
    world.planes = planes;
    world.sphere_count = ArrayCount(spheres);
    world.spheres = spheres;
    world.camera_pos = v3_make(5.0f, -15.0f, 3.0f);

    return world;
}

int wmain(int argc, wchar_t **argv)
{
    if(argc > 2 || (argc == 2 && argv[1][0] == L'\0'))
    {
        fprintf(stderr, "Usage: path_tracer.exe [path-to-scene.obj]\n");
        return 1;
    }

    wchar_t absolute_path[32768];
    wchar_t const *user_scene_path = 0;
    if(argc == 2)
    {
        if(!resolve_scene_path(argv[1], absolute_path, ArrayCount(absolute_path)))
        {
            return 1;
        }

        user_scene_path = absolute_path;
    }

    if(!set_render_data_directory())
    {
        return 1;
    }

    printf("CLOCK_PER_SEC %d\n", CLOCKS_PER_SEC);

    World world = {};
    Arena *scene_arena = 0;
    B32 loaded = true;

#if SCENE == SCENE_ROOM
    if(!user_scene_path && scene_file_exists(L"scene.obj"))
    {
        user_scene_path = L"scene.obj";
    }
#endif

    if(user_scene_path)
    {
        scene_arena = arena_alloc(LargeArenaDefaultSize);
        loaded = load_user_scene(&world, scene_arena, user_scene_path);
    }
    else
    {
#if SCENE == SCENE_ROOM
        scene_arena = arena_alloc(Megabytes(4));
        loaded = load_room(&world, scene_arena);
#elif SCENE == SCENE_SPHERES
        world = spheres_world_make();
        printf("Scene: Spheres\n");
#else
#error "Invalid scene selection"
#endif
    }
    if(!loaded)
    {
        arena_free(scene_arena);
        return 1;
    }

    Image_U32 image = image_U32_make(1280, 720);

    U32 core_count = get_cpu_core_count();
    U32 tile_width = image.width / core_count;
    U32 tile_height = tile_width;
    // TODO(denis): find the sweet spot on my machine.
    tile_width = tile_height = 64;
    U32 tile_count_x = (image.width + tile_width - 1) / tile_width;
    U32 tile_count_y = (image.height + tile_height - 1) / tile_height;
    U32 total_tile_count = tile_count_x*tile_count_y;

    Work_Queue queue = {};
    queue.work_orders = (Work_Order *)malloc(total_tile_count*sizeof(Work_Order));
    queue.max_bounce_count = 8;
    queue.rays_per_pixel = 1024;

    printf("Configuration: %d cores with %d %d%d (%dk/tile) tiles, %d-wide lanes\n", 
           core_count, total_tile_count, tile_width, tile_height, tile_width*tile_height*4/1024,
           LANE_WIDTH);
    printf("Quality: %d rays/pixel, %d bounces(max) per ray\n",
            queue.rays_per_pixel, queue.max_bounce_count);

    for(U32 tile_y = 0;
        tile_y < tile_count_y;
        tile_y++)
    {
        U32 min_y = tile_y*tile_height;
        U32 one_past_max_y = min_y + tile_height; 
        if(one_past_max_y > image.height)
        {
            one_past_max_y = image.height;
        }

        for(U32 tile_x = 0;
            tile_x < tile_count_x;
            ++tile_x)
        {
            U32 min_x = tile_x*tile_width;
            U32 one_past_max_x = min_x + tile_width; 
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

            // NOTE(denis): replace this with real entropy;
#if LANE_WIDTH==8
                Random_Series entropy = {lane_u32_from_u32(12986142 + tile_x*39845 + tile_y*8210352,
                                                           390810 + tile_x*12084 + tile_y*38502,
                                                           12047 + tile_x*305224 + tile_y*89054, 
                                                           230457 + tile_x*3256732 + tile_y*3572435,
                                                           325082 + tile_x*83135907 + tile_y*830314,
                                                           24870523 + tile_x*35802 + tile_y*8235,
                                                           85202 + tile_x*40325 + tile_y*932523,
                                                           30857 + tile_x*1243058 + tile_y*50835)};
#else
                Random_Series entropy = {lane_u32_from_u32(12986142 + tile_x*39845 + tile_y*8210352,
                                                           390810 + tile_x*12084 + tile_y*38502,
                                                           12047 + tile_x*305224 + tile_y*89054, 
                                                           230457 + tile_x*3256732 + tile_y*3572435)};
#endif
                order->entropy = entropy;  
        }
    }
    Assert(queue.work_order_count == total_tile_count);

    // NOTE(denis): this locked add stricly for fencing? 
    locked_add_and_return_previous_value(&queue.next_work_order_index, 0);

    clock_t start_clock = clock();

    // NOTE(denis): In pbrt there is a function called ParallelFor2D.
    for(U32 core_index = 1;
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
            fprintf(stderr, "\rRaycasting %d%%...   ", 100*(U32)queue.tile_retired_count / total_tile_count);
            fflush(stdout);
        }
    }

    clock_t end_clock = clock();
    clock_t time_elapsed = end_clock - start_clock;

    U64 used_bounces = queue.bounces_computed;
    U64 total_bounces = queue.loops_computed;
    U64 wasted_bounces = total_bounces - used_bounces;

    fprintf(stderr, "\n");
    printf("Raycasting time: %dms\n", time_elapsed);
    printf("Total bounces: %llu\n", used_bounces);
    printf("Total loops: %llu\n", total_bounces);
    printf("Wasted bounces: %llu (%.02f%%)\n", wasted_bounces, 100.0f * (F32)wasted_bounces / (F32)total_bounces);
    printf("Performance: %fms/bounce\n", (F64)time_elapsed / (F64)queue.bounces_computed);

    B32 saved = image_write(image, L"demo.bmp");

    if(scene_arena)
    {
        arena_free(scene_arena);
    }

    if(!saved)
    {
        return 1;
    }

    fprintf(stderr, "Saved data/demo.bmp.\n");

    return 0;
}

#if PATH_TRACER_WIN32
#include "path_trace_io.h"
#include "win32_path_tracer.cpp"
#else
#error "You need to define a platform!"
#endif
