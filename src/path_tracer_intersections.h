#if !defined(PATH_TRACER_INTERSECTIONS_H)
#define PATH_TRACER_INTERSECTIONS_H

procedure __forceinline void
intersect_plane(Plane plane, Lane_V3 ray_origin, Lane_V3 ray_direction,
                Lane_F32 tolerance, Lane_F32 min_hit_distance, Lane_Hit *hit)
{
    Lane_V3 plane_n = lane_v3_from_v3(plane.n);
    Lane_F32 plane_d = lane_f32_from_f32(plane.d);

    Lane_F32 denominator = v3_dot(plane_n, ray_direction);
    Lane_U32 denominator_mask = (denominator < -tolerance) | (denominator > tolerance);
    if(!mask_is_zeroed(denominator_mask))
    {
        Lane_F32 t = (-plane_d - v3_dot(plane_n, ray_origin)) / denominator;
        Lane_U32 hit_mask = denominator_mask & (t > min_hit_distance) & (t < hit->distance);
        if(!mask_is_zeroed(hit_mask))
        {
            Lane_U32 material_index = lane_u32_from_u32(plane.material_index);
            f32_conditional_assign(&hit->distance, hit_mask, t);
            u32_conditional_assign(&hit->material_index, hit_mask, material_index);
            v3_conditional_assign(&hit->normal, hit_mask, plane_n);
        }
    }
}

procedure __forceinline void
intersect_sphere(Sphere sphere, Lane_V3 ray_origin, Lane_V3 ray_direction,
                 Lane_F32 tolerance, Lane_F32 min_hit_distance, Lane_Hit *hit)
{
    Lane_V3 sphere_p = lane_v3_from_v3(sphere.p);
    Lane_F32 sphere_r = lane_f32_from_f32(sphere.r);

    Lane_V3 relative_origin = ray_origin - sphere_p;
    Lane_F32 a = v3_dot(ray_direction, ray_direction);
    Lane_F32 b = 2.0f*v3_dot(ray_direction, relative_origin);
    Lane_F32 c = v3_dot(relative_origin, relative_origin) - sphere_r*sphere_r;

    Lane_F32 root_term = square_root(b*b - 4.0f*a*c);
    Lane_U32 root_mask = root_term > tolerance;
    if(!mask_is_zeroed(root_mask))
    {
        Lane_F32 denominator = 2.0f*a;
        Lane_F32 tp = (-b + root_term) / denominator;
        Lane_F32 tn = (-b - root_term) / denominator;

        Lane_F32 t = tp;
        Lane_U32 pick_mask = (tn > min_hit_distance) & (tn < tp);
        f32_conditional_assign(&t, pick_mask, tn);

        Lane_U32 hit_mask = root_mask & (t > min_hit_distance) & (t < hit->distance);
        if(!mask_is_zeroed(hit_mask))
        {
            Lane_V3 normal = v3_normalize_or_zero(t*ray_direction + relative_origin);
            Lane_U32 material_index = lane_u32_from_u32(sphere.material_index);
            f32_conditional_assign(&hit->distance, hit_mask, t);
            u32_conditional_assign(&hit->material_index, hit_mask, material_index);
            v3_conditional_assign(&hit->normal, hit_mask, normal);
        }
    }
}

procedure __forceinline Lane_U32
intersect_slab(Lane_F32 offset_min, Lane_F32 offset_max, Lane_F32 direction,
               Lane_F32 inverse_direction, Lane_F32 *near_t, Lane_F32 *far_t)
{
    Lane_F32 t0 = offset_min*inverse_direction;
    Lane_F32 t1 = offset_max*inverse_direction;
    Lane_F32 near_axis = lane_min(t0, t1);
    Lane_F32 far_axis = lane_max(t0, t1);

    Lane_F32 zero = lane_f32_from_f32(0.0f);
    Lane_U32 parallel = direction == zero;
    f32_conditional_assign(&near_axis, parallel, lane_f32_from_f32(-F32Max));
    f32_conditional_assign(&far_axis, parallel, lane_f32_from_f32(F32Max));

    *near_t = lane_max(*near_t, near_axis);
    *far_t = lane_min(*far_t, far_axis);

    Lane_U32 result = (direction != zero) | ((offset_min <= zero) & (offset_max >= zero));

    return result;
}

procedure __forceinline Lane_U32
intersect_mesh_bounds(Triangle_Mesh const *mesh, Lane_V3 ray_origin,
                      Lane_V3 ray_direction, Lane_V3 inverse_direction,
                      Lane_F32 min_hit_distance, Lane_F32 max_hit_distance, Lane_U32 lane_mask)
{
    Lane_V3 offset_min = lane_v3_from_v3(mesh->bounds_min) - ray_origin;
    Lane_V3 offset_max = lane_v3_from_v3(mesh->bounds_max) - ray_origin;
    Lane_F32 near_t = min_hit_distance;
    Lane_F32 far_t = max_hit_distance;

    Lane_U32 x_mask = intersect_slab(offset_min.x, offset_max.x, ray_direction.x, inverse_direction.x, &near_t, &far_t);
    Lane_U32 y_mask = intersect_slab(offset_min.y, offset_max.y, ray_direction.y, inverse_direction.y, &near_t, &far_t);
    Lane_U32 z_mask = intersect_slab(offset_min.z, offset_max.z, ray_direction.z, inverse_direction.z, &near_t, &far_t);
    Lane_U32 result = lane_mask & x_mask & y_mask & z_mask & (near_t <= far_t);

    return result;
}

procedure __forceinline Lane_V3
triangle_permute(Lane_V3 v, Lane_U32 z_is_x, Lane_U32 z_is_y)
{
    Lane_V3 result = v;
    v3_conditional_assign(&result, z_is_x, lane_v3_make(v.y, v.z, v.x));
    v3_conditional_assign(&result, z_is_y, lane_v3_make(v.z, v.x, v.y));

    return result;
}

// PBRT 6.5.3. The axis permutation and shear are shared by all triangles for this ray.
procedure __forceinline Lane_Triangle_Space
triangle_space_make(Lane_V3 ray_direction)
{
    Lane_F32 abs_x = lane_max(ray_direction.x, -ray_direction.x);
    Lane_F32 abs_y = lane_max(ray_direction.y, -ray_direction.y);
    Lane_F32 abs_z = lane_max(ray_direction.z, -ray_direction.z);

    Lane_Triangle_Space result;
    result.z_is_x = (abs_x > abs_y) & (abs_x > abs_z);
    result.z_is_y = (abs_y >= abs_x) & (abs_y > abs_z);
    Lane_V3 d = triangle_permute(ray_direction, result.z_is_x, result.z_is_y);
    result.scale_z = 1.0f / d.z;
    result.shear_x = -d.x*result.scale_z;
    result.shear_y = -d.y*result.scale_z;

    return result;
}

procedure __forceinline Lane_V3
triangle_project_vertex(V3 vertex, Lane_V3 ray_origin, Lane_Triangle_Space space)
{
    Lane_V3 p = lane_v3_from_v3(vertex) - ray_origin;
    p = triangle_permute(p, space.z_is_x, space.z_is_y);
    p.x += space.shear_x*p.z;
    p.y += space.shear_y*p.z;

    return p;
}

procedure __declspec(noinline) void
triangle_edges_f64(Lane_V3 p0, Lane_V3 p1, Lane_V3 p2,
                   Lane_F32 *e0, Lane_F32 *e1, Lane_F32 *e2)
{
    StaticAssert(sizeof(Lane_F32) == LANE_WIDTH*sizeof(F32), lane_edge_storage);
    F32 x0[LANE_WIDTH], y0[LANE_WIDTH], x1[LANE_WIDTH], y1[LANE_WIDTH], x2[LANE_WIDTH], y2[LANE_WIDTH];
    F32 edge0[LANE_WIDTH], edge1[LANE_WIDTH], edge2[LANE_WIDTH];
    memory_copy_array(x0, &p0.x);
    memory_copy_array(y0, &p0.y);
    memory_copy_array(x1, &p1.x);
    memory_copy_array(y1, &p1.y);
    memory_copy_array(x2, &p2.x);
    memory_copy_array(y2, &p2.y);
    memory_copy_array(edge0, e0);
    memory_copy_array(edge1, e1);
    memory_copy_array(edge2, e2);

    for(U32 lane = 0;
        lane < LANE_WIDTH;
        ++lane)
    {
        if(edge0[lane] == 0.0f || edge1[lane] == 0.0f || edge2[lane] == 0.0f)
        {
            edge0[lane] = (F32)((F64)x1[lane]*y2[lane] - (F64)y1[lane]*x2[lane]);
            edge1[lane] = (F32)((F64)x2[lane]*y0[lane] - (F64)y2[lane]*x0[lane]);
            edge2[lane] = (F32)((F64)x0[lane]*y1[lane] - (F64)y0[lane]*x1[lane]);
        }
    }

    memory_copy(e0, edge0, sizeof(edge0));
    memory_copy(e1, edge1, sizeof(edge1));
    memory_copy(e2, edge2, sizeof(edge2));
}

procedure __forceinline Lane_F32
triangle_max_abs(Lane_F32 a, Lane_F32 b, Lane_F32 c)
{
    Lane_F32 positive = lane_max(lane_max(a, b), c);
    Lane_F32 negative = -lane_min(lane_min(a, b), c);
    Lane_F32 result = lane_max(positive, negative);

    return result;
}

procedure __forceinline void
intersect_triangle(Triangle const *triangle, V3 const *positions, U32 material_index,
                   Lane_V3 ray_origin, Lane_V3 ray_direction, Lane_Triangle_Space space,
                   Lane_F32 min_hit_distance, Lane_U32 lane_mask, Lane_Hit *hit)
{
    Lane_V3 p0 = triangle_project_vertex(positions[triangle->position_index[0]], ray_origin, space);
    Lane_V3 p1 = triangle_project_vertex(positions[triangle->position_index[1]], ray_origin, space);
    Lane_V3 p2 = triangle_project_vertex(positions[triangle->position_index[2]], ray_origin, space);

    Lane_F32 e0 = p1.x*p2.y - p1.y*p2.x;
    Lane_F32 e1 = p2.x*p0.y - p2.y*p0.x;
    Lane_F32 e2 = p0.x*p1.y - p0.y*p1.x;
    Lane_F32 zero = lane_f32_from_f32(0.0f);
    Lane_U32 edge_mask = (e0 == zero) | (e1 == zero) | (e2 == zero);
    if(!mask_is_zeroed(lane_mask & edge_mask))
    {
        triangle_edges_f64(p0, p1, p2, &e0, &e1, &e2);
    }

    Lane_U32 nonnegative = (e0 >= zero) & (e1 >= zero) & (e2 >= zero);
    Lane_U32 nonpositive = (e0 <= zero) & (e1 <= zero) & (e2 <= zero);
    Lane_F32 det = e0 + e1 + e2;
    Lane_U32 hit_mask = lane_mask & (nonnegative | nonpositive) & (det != zero);
    if(mask_is_zeroed(hit_mask))
    {
        return;
    }

    p0.z *= space.scale_z;
    p1.z *= space.scale_z;
    p2.z *= space.scale_z;
    Lane_F32 t_scaled = e0*p0.z + e1*p1.z + e2*p2.z;
    Lane_U32 negative_det = det < 0.0f;
    f32_conditional_assign(&det, negative_det, -det);
    f32_conditional_assign(&t_scaled, negative_det, -t_scaled);
    hit_mask &= (t_scaled > min_hit_distance*det) & (t_scaled < hit->distance*det);
    if(mask_is_zeroed(hit_mask))
    {
        return;
    }

    // PBRT's rounding bound rejects hits too close to the ray origin to be reliable.
    const F32 eps = 0.5f*FLT_EPSILON;
    const F32 gamma_2 = (2.0f*eps) / (1.0f - 2.0f*eps);
    const F32 gamma_3 = (3.0f*eps) / (1.0f - 3.0f*eps);
    const F32 gamma_5 = (5.0f*eps) / (1.0f - 5.0f*eps);
    Lane_F32 max_x = triangle_max_abs(p0.x, p1.x, p2.x);
    Lane_F32 max_y = triangle_max_abs(p0.y, p1.y, p2.y);
    Lane_F32 max_z = triangle_max_abs(p0.z, p1.z, p2.z);
    Lane_F32 delta_x = gamma_5*(max_x + max_z);
    Lane_F32 delta_y = gamma_5*(max_y + max_z);
    Lane_F32 delta_e = 2.0f*(gamma_2*max_x*max_y + delta_y*max_x + delta_x*max_y);
    Lane_F32 max_e = triangle_max_abs(e0, e1, e2);
    Lane_F32 error_scaled = 3.0f*(2.0f*gamma_3*max_e*max_z + delta_e*max_z);
    hit_mask &= t_scaled > error_scaled;
    if(!mask_is_zeroed(hit_mask))
    {
        Lane_F32 t = t_scaled / det;
        Lane_V3 normal = lane_v3_from_v3(triangle->n);
        v3_conditional_assign(&normal, v3_dot(normal, ray_direction) > 0.0f, -normal);
        f32_conditional_assign(&hit->distance, hit_mask, t);
        u32_conditional_assign(&hit->material_index, hit_mask, lane_u32_from_u32(material_index));
        v3_conditional_assign(&hit->normal, hit_mask, normal);
    }
}

procedure void
intersect_meshes(World const *world, Lane_V3 ray_origin, Lane_V3 ray_direction,
                 Lane_F32 min_hit_distance, Lane_U32 lane_mask, Lane_Hit *hit)
{
    Lane_V3 inverse_direction = lane_v3_make(1.0f / ray_direction.x,
                                            1.0f / ray_direction.y,
                                            1.0f / ray_direction.z);
    Lane_Triangle_Space space = triangle_space_make(ray_direction);

    for(U32 mesh_index = 0;
        mesh_index < world->mesh_count;
        ++mesh_index)
    {
        Triangle_Mesh const *mesh = world->meshes + mesh_index;
        Lane_U32 mesh_mask = intersect_mesh_bounds(mesh, ray_origin, ray_direction, inverse_direction,
                                                   min_hit_distance, hit->distance, lane_mask);
        if(!mask_is_zeroed(mesh_mask))
        {
            for(U32 triangle_index = 0;
                triangle_index < mesh->triangle_count;
                ++triangle_index)
            {
                intersect_triangle(mesh->triangles + triangle_index, mesh->positions, mesh->material_index,
                                   ray_origin, ray_direction, space, min_hit_distance, mesh_mask, hit);
            }
        }
    }
}

#endif
