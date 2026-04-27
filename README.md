# FdF — Wireframe 3D Map Renderer

> **42KL Core — Module 2**

FdF ("Fil de Fer" — French for *wireframe*) is an interactive 3D landscape visualiser. It reads a heightmap from a `.fdf` file (a grid of integer altitude values) and renders it as a wireframe model using the **MiniLibX** graphics library. The renderer supports isometric and parallel projections, rotation on all three axes, zoom, panning, and colour gradients.

---

## 📁 Project Structure

```
m2/fdf/
├── include/
│   └── fdf.h            # All structs, constants and function prototypes
├── src/
│   ├── fdf.c            # Entry point, MiniLibX initialisation
│   ├── map.c / map2.c   # Map parsing and point allocation
│   ├── line.c           # Bresenham's line-drawing algorithm
│   ├── isometric.c      # Isometric projection transform
│   ├── parallel.c       # Parallel (orthographic) projection
│   ├── rotate.c         # X / Y / Z rotation matrices
│   ├── scale_offset.c   # Zoom and pan calculations
│   ├── color.c          # Colour interpolation (gradient blending)
│   ├── keyhook.c / keyhook2.c / keyhook3.c  # Keyboard input
│   ├── menu.c / menu2.c / menu3.c           # On-screen HUD / legend
│   ├── utils.c / utils2.c / utils3.c        # Helpers
│   └── ft_word_count.c  # String word-count helper
├── libft/               # Bundled libft
├── minilibx-linux/      # MiniLibX library (Linux)
├── test_maps/           # Sample .fdf heightmap files
├── Makefile             # Build system (no cmake required)
└── run.sh               # Quick-launch script
```

---

## 🗺️ Map Format

Maps are plain-text `.fdf` files where each space-separated integer on a row represents the **altitude** of a point on a grid. Optionally, each value may be followed by `,0xRRGGBB` to override the point's colour.

```
0  0  0  0
0  5  5  0
0  5  5  0
0  0  0  0
```

Included sample maps: `42.fdf`, `mars.fdf`, `julia.fdf`, `pyramide.fdf`, `elem.fdf`, and many more.

---

## 🎮 Controls

### View / Projection

| Key | Action |
|---|---|
| `I` | Toggle Isometric projection |
| `1`–`6` | Parallel views: Front, Back, Left, Right, Top, Bottom |

### Navigation

| Key | Action |
|---|---|
| `W` / `S` | Pan up / down |
| `A` / `D` | Pan left / right |
| `+` / `-` | Zoom in / out |
| `Mouse Scroll` | Zoom in / out |

### Rotation

| Key | Action |
|---|---|
| `↑` / `↓` | Rotate around X axis |
| `←` / `→` | Rotate around Y axis |
| `Q` / `E` | Rotate around Z axis |
| Hold `Ctrl` | Fine-grained rotation |
| Hold `Shift` | Coarse rotation |

### Colour

| Key | Action |
|---|---|
| `[` | Cycle low-altitude colour |
| `]` | Cycle high-altitude colour |

### Misc

| Key | Action |
|---|---|
| `R` | Reset view to default |
| `M` | Toggle on-screen menu / legend |
| `Esc` | Quit |

---

## 📐 Rendering Pipeline

```
Parse .fdf ──► Build t_point grid ──► Apply rotation (X/Y/Z)
     ──► Apply projection (isometric / parallel)
     ──► Scale + offset to fit window
     ──► Draw lines between adjacent points (Bresenham)
     ──► Colour interpolation per segment
     ──► MiniLibX pixel put ──► mlx_put_image_to_window
```

---

## 🎨 Colour System

Each line segment is rendered with a smooth colour gradient interpolated between the altitude-based colours of its two endpoints using linear blending on the R, G, and B channels independently.

Default colours:
- High altitude → `RED (0xFF0000)`
- Low altitude → `BLUE (0x0000FF)`

Both can be cycled at runtime with `[` / `]`.

---

## 🛠️ Build

> Requires **MiniLibX** (bundled in `minilibx-linux/`) and X11 development headers.

```bash
# Build the fdf binary
make

# Clean object files
make clean

# Full clean
make fclean

# Rebuild
make re
```

---

## 🚀 Usage

```bash
./fdf test_maps/42.fdf
./fdf test_maps/mars.fdf
./fdf test_maps/julia.fdf
```

Or use the provided script:

```bash
./run.sh test_maps/pyramide.fdf
```

---

## ⚠️ Error Handling

| Condition | Behaviour |
|---|---|
| Missing or unreadable file | Prints error and exits |
| Non-integer value in map | Prints error and exits |
| Jagged rows (inconsistent width) | Prints error and exits |
| MLX initialisation failure | Prints error and exits |
| Out-of-bounds click / outside window | Graceful ignore |

---

## 📝 Notes

- Window is fixed at **1920 × 1080** pixels.
- All map points are stored in a dynamically allocated 2D `t_point` array.
- The on-screen HUD (`M` key) displays the current projection, rotation angles, zoom level, active colours, and coordinate ranges.
- MiniLibX must be compiled from source — `cd minilibx-linux && make` if not already built.
