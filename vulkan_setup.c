
#include "vulkan_setup.h"

void createQueryPool(vulkanStruct* vc){
  VkPhysicalDeviceProperties props = {0};
  vkGetPhysicalDeviceProperties(vc->deviceCtx.physicalDevice,&props);
  vc->timeStampPeriod = props.limits.timestampPeriod;
  
  VkQueryPoolCreateInfo poolInfo = {0};
  poolInfo.sType = VK_STRUCTURE_TYPE_QUERY_POOL_CREATE_INFO;
  poolInfo.queryType = VK_QUERY_TYPE_TIMESTAMP;
  poolInfo.queryCount = 4;//NOTE: based on what???  it is how many timestamps you plan to write per frame. Each vkCmdWriteTimestamp uses one slot
  if(vkCreateQueryPool(vc->deviceCtx.device,&poolInfo,NULL,&vc->queryPool) != VK_SUCCESS){
    fprintf(stderr,"failed to create query pool! \n");
    exit(EXIT_FAILURE);
  }
}


void initVulkan(vulkanStruct* vc,Particle* particles,int particleCount,int width,int height){
  createInstanceCtx(&(vc->instanceCtx));
  createDeviceCtx(&(vc->instanceCtx),&(vc->deviceCtx));
  createDescriptorLayout(&(vc->descriptorsCtx),&(vc->deviceCtx));
  createPipelineCtx(&(vc->pipelineCtx),&(vc->deviceCtx),&(vc->descriptorsCtx));
  createCommandCtx(&(vc->commandsCtx),&(vc->deviceCtx));

  vc->particleBuffers = (FrameUniforms*)calloc(1,sizeof(FrameUniforms));
  createParticlesBuffer((vc->particleBuffers),&(vc->deviceCtx),&(vc->commandsCtx),particles,particleCount);

  vc->readbackBuffer = (ReadbackBuffers*)calloc(1,sizeof(ReadbackBuffers));
  createReadBackBuffer((vc->readbackBuffer),&(vc->deviceCtx),particles,particleCount);

  vc->gridBuffer.cell_size = 4.0;
  vc->gridBuffer.cols = (width+ vc->gridBuffer.cell_size - 1)/ vc->gridBuffer.cell_size;
  vc->gridBuffer.rows = (height+ vc->gridBuffer.cell_size - 1)/ vc->gridBuffer.cell_size;
  vc->gridBuffer.num_cells = vc->gridBuffer.cols * vc->gridBuffer.rows;
  createGridBuffer(&(vc->gridBuffer),&(vc->deviceCtx),&(vc->commandsCtx),vc->gridBuffer.num_cells,particleCount);
  
  createDescriptorPoolsSets(&(vc->descriptorsCtx),&(vc->deviceCtx),vc->particleBuffers,&(vc->gridBuffer));

  createSyncObjects(&(vc->syncCtx),&(vc->deviceCtx));

  createQueryPool(vc);

  
}


void cleanupVulkan(vulkanStruct* vc){

  vkDeviceWaitIdle(vc->deviceCtx.device);

  vkDestroyQueryPool(vc->deviceCtx.device,vc->queryPool,NULL);
  cleanupSyncObjects(&(vc->syncCtx),&(vc->deviceCtx));
  cleanupDescriptorPoolSets(&(vc->descriptorsCtx),&(vc->deviceCtx));
  
  cleanParticleBuffers(vc->particleBuffers,&(vc->deviceCtx),&(vc->commandsCtx));
  free(vc->particleBuffers);

  cleanReadBackBuffer(vc->readbackBuffer,&(vc->deviceCtx));
  free(vc->readbackBuffer);

  cleanGridBuffer(&(vc->gridBuffer),&(vc->deviceCtx),&(vc->commandsCtx));

  cleanupCommandCtx(&(vc->commandsCtx),&(vc->deviceCtx));
  cleanupPipelineCtx(&(vc->pipelineCtx),&(vc->deviceCtx));
  cleanDescriptorLayout(&(vc->descriptorsCtx),&(vc->deviceCtx));
  cleanupDeviceCtx(&(vc->deviceCtx));
  cleanupInstanceCtx(&(vc->instanceCtx));

  
}

/*


1. Descriptor Set Layout
        ↓
2. Pipeline Layout
        ↓
3. Graphics Pipeline
        ↓
4. Descriptor Pool
        ↓
5. Descriptor Sets
        ↓
6. Update Descriptor Sets
        ↓
7. Render

 */
