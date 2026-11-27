#pragma once

#include "vk_types.h"
#include "vk_instance.h"

typedef struct{
  VkPhysicalDevice physicalDevice;
  VkDevice device;
  VkQueue computeQueue;
}VkDeviceCtx;

typedef struct{
  uint32_t computeFamily;
  bool computeFamilyHasValue;   // manual "has_value" flag
}QueueFamilyIndices;


void createDeviceCtx(VkInstanceCtx* Instance,VkDeviceCtx* Device);
QueueFamilyIndices findQueueFamilies(VkPhysicalDevice device);
bool checkDeviceExtensionSupport(VkPhysicalDevice device);

void cleanupDeviceCtx(VkDeviceCtx* Device);
