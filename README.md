# CPU Path Tracer

A multithreaded CPU path tracer for Windows with SIMD ray intersections and OBJ mesh import.

## Run

Build with `src\build.bat` from an MSVC x64 developer shell. The build script runs the renderer and opens the result. To render again with an existing build, run `start_path_trace.bat`. The renderer saves the result to `data/demo.bmp`, and the launcher appends the render settings and timing to `data/demo_config.txt`.

## Render an OBJ from Blender

1. Export a low-poly scene as **Wavefront OBJ** with **Triangulated Mesh** enabled. Set the forward axis to **Y** and the up axis to **Z**.
2. Run `start_path_trace.bat "C:\Models\My Scene.obj"` and open `data/demo.bmp`. Relative OBJ paths are resolved from the directory where you ran the launcher.

You can also save your export as `data/scene.obj` and run the launcher without an argument. With the default build and no argument or `data/scene.obj`, the renderer uses the bundled lantern room.

The OBJ preview uses imported geometry, a default diffuse material, and a camera and lighting provided by the renderer.
