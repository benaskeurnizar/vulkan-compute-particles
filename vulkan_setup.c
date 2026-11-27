
#include "vulkan_setup.h"




void initVulkan(vulkanStruct* vc,Particle* particles,int particleCount){
  createInstanceCtx(&(vc->instanceCtx));
  createDeviceCtx(&(vc->instanceCtx),&(vc->deviceCtx));
  createDescriptorLayout(&(vc->descriptorsCtx),&(vc->deviceCtx));
  createPipelineCtx(&(vc->pipelineCtx),&(vc->deviceCtx),&(vc->descriptorsCtx));
  createCommandCtx(&(vc->commandsCtx),&(vc->deviceCtx));

  vc->particleBuffers = (FrameUniforms*)calloc(1,sizeof(FrameUniforms));
  createParticlesBuffer((vc->particleBuffers),&(vc->deviceCtx),&(vc->commandsCtx),particles,particleCount);

  vc->readbackBuffer = (ReadbackBuffers*)calloc(1,sizeof(ReadbackBuffers));
  createReadBackBuffer((vc->readbackBuffer),&(vc->deviceCtx),particles,particleCount);

  createDescriptorPoolsSets(&(vc->descriptorsCtx),&(vc->deviceCtx),(vc->particleBuffers));

  createSyncObjects(&(vc->syncCtx),&(vc->deviceCtx));
}


void cleanupVulkan(vulkanStruct* vc){
  vkDeviceWaitIdle(vc->deviceCtx.device);

  cleanupSyncObjects(&(vc->syncCtx),&(vc->deviceCtx));
  cleanupDescriptorPoolSets(&(vc->descriptorsCtx),&(vc->deviceCtx));
  
  cleanParticleBuffers(vc->particleBuffers,&(vc->deviceCtx),&(vc->commandsCtx));
  free(vc->particleBuffers);

  cleanReadBackBuffer(vc->readbackBuffer,&(vc->deviceCtx));
  free(vc->readbackBuffer);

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
