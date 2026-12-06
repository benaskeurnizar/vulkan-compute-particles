#pragma once

#include "vk_types.h"
#include "vk_device.h"
#include "vk_buffer.h"

typedef struct {
  VkDescriptorSetLayout layout;
  VkDescriptorPool pool;
  VkDescriptorSet* sets;   // array, size MAX_FRAMES_IN_FLIGHT
} DescriptorCtx;


void createDescriptorLayout(DescriptorCtx* descriptorsCtx,VkDeviceCtx* deviceCtx);
void createDescriptorPoolsSets(DescriptorCtx* descriptorsCtx,VkDeviceCtx* deviceCtx, FrameUniforms* particleUniforms,GridBuffer* gridBuffer);
void cleanDescriptorLayout(DescriptorCtx* descriptorsCtx,VkDeviceCtx* deviceCtx);
void cleanupDescriptorPoolSets(DescriptorCtx* descriptorsCtx,VkDeviceCtx* deviceCtx);
