# Vulkan Compute Example

![demo](demo.gif)

A particle simulation with collisions, computed on the GPU with Vulkan
compute shaders (Slang) and drawn with SDL3. Collisions use a uniform
spatial grid for neighbor search.

## Requirements
- Windows with Visual Studio Build Tools (`cl`)
- [Vulkan SDK](https://vulkan.lunarg.com) (the `VULKAN_SDK` variable must be set)
- [Slang compiler](https://github.com/shader-slang/slang/releases) (`slangc`), only if you edit the shader

SDL3 is included in `includes/` and `libs/`.

## Build
1. Open "x64 Native Tools Command Prompt for VS".
2. Run `build.bat`. The exe is created in `builds/`, and `SDL3.dll` is copied next to it.
3. Run it from the repo root: `builds\program.exe`

## Shader
The compiled shader (`shaders/*.spv`) is included. After editing the Slang source, rebuild it:

    slangc shaders\particles.slang -target spirv -entry main -o shaders\particles.spv

## Performance
GPU timestamp queries, median of steady frames. GPU: <your GPU name>

| Particles | Integrate | Grid + collision | Copy |
|---|---|---|---|
| 1,000 | 0.03 ms | 0.32 ms | 0.03 ms |
| 5,000 | 0.04 ms | 0.41 ms | 0.07 ms |
| 10,000 | 0.06 ms | 0.58 ms | 0.11 ms |

The original brute-force collision pass took 9.7 ms at 10,000 particles.
