#pragma once
#include <stdint.h>

#include "vk_instance.h"
#include "vk_device.h"
#include "vk_sync.h"
#include "vk_pipeline.h"
#include "vk_command.h"
#include "vk_descriptor.h"
#include "vk_buffer.h"


typedef struct{
  VkInstanceCtx instanceCtx;
  VkDeviceCtx deviceCtx;
 
  VkSyncCtx syncCtx;
  VkPipelineCtx pipelineCtx;
  CommandCtx commandsCtx;
  DescriptorCtx descriptorsCtx;
  
  FrameUniforms* particleBuffers;
  ReadbackBuffers* readbackBuffer;
  GridBuffer gridBuffer;

  VkQueryPool queryPool;
  float timeStampPeriod;
}vulkanStruct;

void initVulkan(vulkanStruct* vc,Particle* particles,int particleCount,int width,int height);

void cleanupVulkan(vulkanStruct* vc);
