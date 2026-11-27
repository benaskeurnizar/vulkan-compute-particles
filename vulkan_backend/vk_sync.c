#include "vk_sync.h"

void createSyncObjects(VkSyncCtx* syncCtx,VkDeviceCtx* deviceCtx){
  VkFenceCreateInfo fenceInfo = {0};
  fenceInfo.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
  fenceInfo.flags = VK_FENCE_CREATE_SIGNALED_BIT;

  bool ok = vkCreateFence(deviceCtx->device, &fenceInfo,NULL, &(syncCtx->computeFence)) == VK_SUCCESS;
  if(!ok){
    fprintf(stderr,"failed to create sync objects!\n");
    exit(EXIT_FAILURE);
  }
  
}


void cleanupSyncObjects(VkSyncCtx* syncCtx,VkDeviceCtx* deviceCtx){  
   vkDestroyFence(deviceCtx->device, syncCtx->computeFence, NULL);
}
