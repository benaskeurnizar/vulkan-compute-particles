#pragma once

#include "vk_types.h"
#include "vk_device.h"
#include "vk_command.h"
#include "game.h"

typedef struct {
  VkBuffer buffers[2];           
  VkDeviceMemory memory[2];
} FrameUniforms;

typedef struct {
  VkBuffer       buffer;
  VkDeviceMemory memory;
  void*          mapped;
} ReadbackBuffers;

typedef struct{
  uint32_t cols,rows;
  uint32_t num_cells;
  float cell_size;

  VkBuffer cellCountBuffer;
  VkBuffer cellStartBuffer;// where its particles start in cellParticles
  VkBuffer cellParticlesBuffer;

  VkDeviceMemory cellCountMemory;
  VkDeviceMemory cellStartMemory;
  VkDeviceMemory cellParticlesMemory;
}GridBuffer;

void copyBuffer(CommandCtx* commandCtx,VkDeviceCtx* deviceCtx,VkBuffer srcBuffer,VkBuffer dstBuffer,VkDeviceSize size);

void createParticlesBuffer(FrameUniforms* particlesBuffers,VkDeviceCtx* deviceCtx,CommandCtx* commandCtx,Particle* particles,int particlesCount);
void cleanParticleBuffers(FrameUniforms* particlesBuffers,VkDeviceCtx* deviceCtx,CommandCtx* commandCtx);

void createReadBackBuffer(ReadbackBuffers* readbackBuffer,VkDeviceCtx* deviceCtx,Particle* particles,int particlesCount);
void cleanReadBackBuffer(ReadbackBuffers* readbackBuffer,VkDeviceCtx* deviceCtx);


//void createGridBuffer(GridBuffer* grid,VkDeviceCtx* deviceCtx,CommandCtx* commandCtx,uint32_t* cellCount,uint32_t* cellStart,uint32_t* cellParticles,uint32_t num_cells,uint32_t particlesCount);

void createGridBuffer(GridBuffer* grid,VkDeviceCtx* deviceCtx,CommandCtx* commandCtx,uint32_t num_cells,uint32_t particlesCount);

void cleanGridBuffer(GridBuffer* gridBuffer,VkDeviceCtx* deviceCtx,CommandCtx* commandCtx);
