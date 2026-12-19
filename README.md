# Physics Engine

A 2D rigid-body physics engine written from scratch in C. Collision detection, collision response, mass properties and mouse picking are all implemented by hand. [raylib](https://www.raylib.com/) is only used to open the window and draw.

Bodies can be any convex polygon, and collisions use the Separating Axis Theorem with impulse-based response, so off-center hits make shapes spin.

https://github.com/user-attachments/assets/f59cfcfc-4dba-4358-bca7-31c2a6f1c9a2

## Building

On Windows, the project is a Visual Studio 2022 solution that gets raylib through [vcpkg](https://vcpkg.io/).

1. Install raylib with vcpkg and integrate it with Visual Studio:

   ```bash
   vcpkg install raylib:x64-windows
   vcpkg integrate install
   ```

2. Open `physics_engine/physics_engine.sln`, pick the x64 configuration and press F5 to build and run.

### Other platforms

The code is C with raylib as its only dependency. On Linux, with raylib installed, something like this should work:

```bash
cd physics_engine/physics_engine
cc *.c -o physics_engine -lraylib -lm
```
## Controls

Left click and drag to grab a shape and pull it around. The drag acts like a spring, so it applies both force and torque.

- `C` shows or hides centers of mass
- `P` shows or hides the spatial-partitioning grid
