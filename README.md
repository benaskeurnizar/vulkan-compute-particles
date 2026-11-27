# Vulkan Compute Example

![demo](demo.gif)

A particle simulation with collisions, computed on the GPU with Vulkan
compute shaders (written in Slang) and drawn with SDL3.

## Requirements
- Windows with Visual Studio Build Tools (`cl`)
- [Vulkan SDK](https://vulkan.lunarg.com) (the `VULKAN_SDK` variable must be set)
- [SDL3 development package for MSVC](https://github.com/libsdl-org/SDL/releases) (`SDL3-devel-x.y.z-VC.zip`)
- [Slang compiler](https://github.com/shader-slang/slang/releases) (`slangc`), only if you edit the shader

## Setup
Put the SDL3 files in the project:
- headers: `includes/SDL3/`
- `SDL3.lib` and `SDL3.dll` (from the package's `lib\x64`): `libs/`

## Build
1. Open "x64 Native Tools Command Prompt for VS".
2. Run `build.bat`. The exe is created in `builds/`, and `SDL3.dll` is copied next to it.
3. Run it from the repo root: `builds\program.exe`

## Shader
The compiled shader (`shaders/*.spv`) is included. After editing the Slang source, rebuild it:

    slangc shaders\particles.slang -target spirv -entry main -o shaders\particles.spv
