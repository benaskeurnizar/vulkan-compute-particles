#pragma once

#include "vk_types.h"
#include "vk_device.h"

typedef struct{
  VkFence computeFence;
}VkSyncCtx;


void createSyncObjects(VkSyncCtx* syncCtx,VkDeviceCtx* deviceCtx);

void cleanupSyncObjects(VkSyncCtx* syncCtx,VkDeviceCtx* deviceCtx);
