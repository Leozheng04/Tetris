# Tetris using Raylib

I built this desktop version of Tetris in C++ using raylib. Move and rotate the falling pieces to fill horizontal rows, clear lines, and build your score.

## What you need

- **CMake 3.31.3 or newer** to configure and build the project.
- **A C/C++ toolchain with C++17 support**, such as Apple Clang, GCC, or Visual Studio Build Tools.
- **raylib** installed with its CMake package files.
- **Git** to clone the repository, or download and extract the ZIP from GitHub.

## Build and run on macOS

### 1. Install the tools

If you haven’t installed Apple’s Command Line Tools yet, run this command and finish the installer:

```bash
xcode-select --install
```

With [Homebrew](https://brew.sh/) installed, run:

```bash
brew install cmake raylib
```

### 2. Download the project

```bash
git clone https://github.com/Leozheng04/Tetris.git
cd Tetris
```

### 3. Build and launch the game

Run these commands from the `Tetris` folder:

```bash
# Fix the CMake filename on case-sensitive filesystems.
if [ ! -f CMakeLists.txt ]; then cp Cmakelists.txt CMakeLists.txt; fi

cmake -S . -B build-local -DCMAKE_PREFIX_PATH="$(brew --prefix raylib)"
cmake --build build-local
./build-local/Tetris
```

`build-local` keeps your build separate from the `build` folder included in the repository. The next time you want to play, just run `./build-local/Tetris` from the project folder.

## Controls

| Key | Action |
| --- | --- |
| ← / → | Move the piece left or right |
| ↑ | Rotate the piece |
| ↓ | Move the piece down one row |
| Any arrow key after game over | Start a new game |

## Screenshots

| Opening | Midgame | Game Over |
| --- | --- | --- |
| ![First piece falling](screenshots/opening.png) | ![Pieces stacking up](screenshots/midgame.png) | ![Game over screen](screenshots/game-over.png) |
