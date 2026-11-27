# Vulkan Compute Example

![demo](demo.gif)

A particle simulation with collisions, computed on the GPU with Vulkan
compute shaders (written in Slang) and drawn with SDL3.

## Requirements
- Windows with Visual Studio Build Tools (`cl`)
- [Vulkan SDK](https://vulkan.lunarg.com)
- [Slang compiler](https://github.com/shader-slang/slang/releases) (`slangc`) on your PATH
- [SDL3 development package for MSVC](https://github.com/libsdl-org/SDL/releases) (`SDL3-devel-x.y.z-VC.zip`)

## Project layout
- `shaders/` holds the Slang source and the compiled `.spv` files.
- The program loads the shaders from `shaders/`, so run it from the repo root.

## Build
1. Unzip SDL3 and set its include and lib paths in `build.bat`.
2. Open "x64 Native Tools Command Prompt for VS".
3. Run `build.bat`. It compiles the shaders and builds the exe.
4. Copy `SDL3.dll` (from SDL3's `lib\x64` folder) next to the exe.
