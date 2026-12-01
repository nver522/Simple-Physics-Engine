# Physics Engine

A 2D rigid-body physics engine written from scratch in C. No physics library, just the math.

[raylib](https://www.raylib.com/) is used only to open the window and draw. Everything else (collision detection, collision response, mass properties, picking) is implemented by hand.

![A square being dragged by its corner with the mouse, rotating as it swings](docs/shot-1.webp)

| Spatial-partitioning grid | After an off-center collision |
|---|---|
| ![The debug grid with each shape's cells highlighted](docs/shot-2.webp) | ![A six-sided shape spinning away after being hit off-center](docs/shot-3.webp) |

## Features

- **Any convex polygon as a body.** Each body has its own mass, center of mass and moment of inertia, computed from its vertices, so irregular shapes rotate around the right point.
- **Separating Axis Theorem (SAT) collision detection** between convex polygons, producing a contact normal and penetration depth.
- **Impulse-based collision response** applied at the contact point, so off-center hits make shapes spin. Restitution is set to 0.5.
- **Mouse dragging:** grab any shape at any point and the drag acts like a spring, applying both force and torque.
- **Mouse picking** with a ray-casting point-in-polygon test.
- **Spatial partitioning:** a uniform 60 px grid tracks which cells each body covers.
- **Debug overlays** toggled from the keyboard.

## Controls

| Input | Action |
|---|---|
| Left click + drag | Grab a shape and pull it around |
| `C` | Show / hide centers of mass |
| `P` | Show / hide the spatial-partitioning grid |
| `D` | Show / hide the picking ray |

## Code tour

| File | What it does |
|---|---|
| `object.c` | Body creation (`MakeBox`, `MakePolygon`), mass properties, integration |
| `collision.c` | SAT test and impulse resolution |
| `mouse_drag.c` | Picking a body and the spring-like drag force |
| `space_partitioning.c` | Grid cell bookkeeping for each body |
| `tools.c` | Vector and polygon helpers |
| `input.c` | Mouse and keyboard handling |
| `window.c` / `world.c` | Main loop: draw, handle input, step the world |
| `globals.c` | Window size, pixels per meter (60), grid cell size |

The world uses meters internally, converted to pixels at 60 px per meter.

## Building

The project is a Visual Studio 2022 solution (`physics_engine/physics_engine.sln`) that gets raylib through [vcpkg](https://vcpkg.io/).

1. Install vcpkg and hook it into Visual Studio:

   ```bash
   vcpkg install raylib:x64-windows
   vcpkg integrate install
   ```

2. Open `physics_engine/physics_engine.sln`, pick the **x64** configuration and press **F5**.

The window is 800 × 600.

### Other platforms

The code is plain C with raylib as its only dependency. On Linux, with raylib installed, something like this should work:

```bash
cd physics_engine/physics_engine
cc *.c -o physics_engine -lraylib -lm
```

`main.c` includes `"Window.h"` but the file on disk is `window.h`. That's fine on Windows, but on a case-sensitive file system change the include to `"window.h"` first. On macOS, also replace the `<malloc.h>` includes with `<stdlib.h>`.
