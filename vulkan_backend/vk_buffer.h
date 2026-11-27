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

void copyBuffer(CommandCtx* commandCtx,VkDeviceCtx* deviceCtx,VkBuffer srcBuffer,VkBuffer dstBuffer,VkDeviceSize size);

void createParticlesBuffer(FrameUniforms* particlesBuffers,VkDeviceCtx* deviceCtx,CommandCtx* commandCtx,Particle* particles,int particlesCount);
void cleanParticleBuffers(FrameUniforms* particlesBuffers,VkDeviceCtx* deviceCtx,CommandCtx* commandCtx);

void createReadBackBuffer(ReadbackBuffers* readbackBuffer,VkDeviceCtx* deviceCtx,Particle* particles,int particlesCount);
void cleanReadBackBuffer(ReadbackBuffers* readbackBuffer,VkDeviceCtx* deviceCtx);
