*This project has been created as part of the 42 curriculum by yussen, eratasoy.*

# cub3D

## Description

cub3D is a small first-person 3D maze explorer written in C, inspired by the
early-90s raycasting games such as Wolfenstein 3D. The program reads a scene
description from a `.cub` file and renders the maze from the player's point of
view in real time, using the **raycasting** technique and the **MiniLibX**
graphics library.

The goal of the project is to learn the fundamentals of 3D rendering without a
3D engine: casting one ray per screen column, finding the first wall it hits,
and drawing a vertical textured slice whose height depends on the distance.
It is also an exercise in rigorous input parsing, window and event handling,
and leak-free memory management in C.

### Features

- Parses and strictly validates a `.cub` scene file (textures, colors, map).
- A different wall texture for each side of a wall (north, south, east, west).
- Configurable floor and ceiling colors.
- Movement through the maze and rotation of the point of view.
- Clean exit with `ESC` or the window's close button, with no memory leaks.
- Any invalid configuration stops the program with `Error\n` followed by an
  explicit message.

### Controls

| Key | Action |
| --- | --- |
| `W` / `S` | Move forward / backward |
| `A` / `D` | Strafe left / right |
| `←` / `→` | Rotate the view left / right |
| `ESC` or close button | Quit the program |

## Instructions

### Requirements

cub3D targets **Linux** with an X11 display. You need `cc` (gcc or clang),
`make` and the X11 development headers used by MiniLibX:

```bash
sudo apt-get install gcc make xorg libxext-dev libbsd-dev   # Debian / Ubuntu
```

MiniLibX is not tracked in this repository. Clone it at the root of the project
before compiling:

```bash
git clone https://github.com/42Paris/minilibx-linux.git
```

### Compilation

```bash
make        # builds libft, MiniLibX and the cub3D executable
make clean  # removes object files
make fclean # removes object files and the executable
make re     # full rebuild
```

### Execution

```bash
./cub3D <path/to/map.cub>
```

Example:

```bash
./cub3D maps/deneme.cub
```

Texture paths written inside a `.cub` file are resolved relative to the
directory the program is launched from.

### The `.cub` file format

```
NO ./textures/north.xpm
SO ./textures/south.xpm
WE ./textures/west.xpm
EA ./textures/east.xpm

F 220,100,0
C 225,30,0

111111111111
100000000001
100000N00001
100000000001
111111111111
```

| Element | Meaning |
| --- | --- |
| `NO`, `SO`, `WE`, `EA` | Path to the `.xpm` texture used for the north, south, west and east faces of walls |
| `F`, `C` | Floor and ceiling color as `R,G,B`, each value between `0` and `255` |
| `0` | Empty space |
| `1` | Wall |
| `N`, `S`, `E`, `W` | Player start position and initial viewing direction |
| ` ` (space) | Void, outside of the map |

Rules enforced by the parser:

- The six elements can appear in any order and can be separated by empty lines
  or extra spaces, but each must appear exactly once.
- The map must come last and cannot contain empty lines.
- The map must contain exactly one player start position.
- The map must be closed: every walkable cell must be surrounded by walls, so
  that no open cell touches the void or the edge of the map.

### Technical choices

- **Parsing:** the whole file is read with `get_next_line`, the identifiers
  are parsed first, then the map is copied and validated. Closure is checked
  with a flood fill run from the player and from every other walkable region.
- **Rendering:** the frame is drawn into an off-screen MiniLibX image, then put
  on the window in a single call to avoid flickering. The ceiling and floor
  are filled first, then one ray is cast per screen column using the DDA
  algorithm, and the matching wall texture column is drawn.
- **Memory:** every allocation (file lines, map, texture paths, images,
  window, display) is owned by a single `t_game` structure, and one cleanup
  function frees it on both normal exit and error exit.

## Resources

### References

- [Lode's Computer Graphics Tutorial – Raycasting](https://lodev.org/cgtutor/raycasting.html):
  the classic reference for the DDA raycasting algorithm and textured walls.
- [F. Permadi – Ray-Casting Tutorial For Game Development](https://permadi.com/1996/05/ray-casting-tutorial-table-of-contents/):
  step-by-step explanation of the geometry behind raycasting.
- [MiniLibX documentation (42 Docs)](https://harm-smits.github.io/42docs/libs/minilibx):
  windows, images, hooks and events in MiniLibX.
- [42Paris/minilibx-linux](https://github.com/42Paris/minilibx-linux):
  the MiniLibX source code and its manual pages.
- [Digital Differential Analyzer (Wikipedia)](https://en.wikipedia.org/wiki/Digital_differential_analyzer_(graphics_algorithm)):
  the line-stepping algorithm used to find which grid cells a ray crosses.
- [Flood fill (Wikipedia)](https://en.wikipedia.org/wiki/Flood_fill):
  the algorithm used to check that the map is closed.
- [X PixMap format (Wikipedia)](https://en.wikipedia.org/wiki/X_PixMap):
  the image format used for the wall textures.

### Use of AI

An AI assistant (Claude, by Anthropic) was used on the parsing and setup part
of the project for the following tasks:

- **Code review:** reviewing the existing parser to find bugs, such as an
  uninitialized `t_game` structure, a missing floor or ceiling color not being
  detected, memory leaks on error paths and open map areas that the flood
  fill did not reach.
- **Implementation support:** fixing those bugs, adding explicit error
  messages, and writing the game loop and event hook setup (`the_game.c`), the
  frame and background drawing (`put_texture.c`), the initial player
  direction and camera plane (`init_player.c`) and parsing helpers
  (`parse_utils.c`).
- **Testing:** writing invalid and valid test maps and checking every case
  with Valgrind for leaks and memory errors.
- **Documentation:** drafting this README.

All AI suggestions were reviewed, tested and understood by the team before
being kept in the project.
