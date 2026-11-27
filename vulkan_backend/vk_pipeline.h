#pragma once

#include "vk_types.h"
#include "vk_device.h"
#include "vk_descriptor.h"


typedef struct{
  VkPipeline computePipeline;
  VkPipelineLayout pipelineLayout;      
}VkPipelineCtx;


void createPipelineCtx(VkPipelineCtx* pipelineCtx,VkDeviceCtx* deviceCtx,DescriptorCtx* descriptorCtx);
void cleanupPipelineCtx(VkPipelineCtx* pipelineCtx,VkDeviceCtx* deviceCtx);
