#include "vk_buffer.h"



uint32_t findMemoryType(VkDeviceCtx* deviceCtx,uint32_t typeFilter, VkMemoryPropertyFlags properties) {
  VkPhysicalDeviceMemoryProperties memProperties;
  vkGetPhysicalDeviceMemoryProperties(deviceCtx->physicalDevice, &memProperties);
  for(uint32_t i=0;i<memProperties.memoryTypeCount;i++){
    if(typeFilter & (1<<i) && (memProperties.memoryTypes[i].propertyFlags & properties) == properties ){
      return i;
    }
  }
  fprintf(stderr,"failed to find suitable memory type!\n");
  exit(EXIT_FAILURE);
}

void createBuffer(VkDeviceCtx* deviceCtx,VkDeviceSize size,VkBufferUsageFlags usage,VkMemoryPropertyFlags properties,VkBuffer* buffer,VkDeviceMemory* bufferMemory){
  VkBufferCreateInfo bufferInfo = {0};
  bufferInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
  bufferInfo.size = size; //sizeof(vertices[0])*vertexCount;
  bufferInfo.usage = usage;
  bufferInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;

  if(vkCreateBuffer(deviceCtx->device,&bufferInfo,NULL,(buffer))!=VK_SUCCESS){
    fprintf(stderr,"failed to create vertex buffer!\n");
    exit(EXIT_FAILURE);
  }

  VkMemoryRequirements memRequirements;
  vkGetBufferMemoryRequirements(deviceCtx->device, *buffer, &memRequirements);

  VkMemoryAllocateInfo allocInfo = {0};
  allocInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
  allocInfo.allocationSize = memRequirements.size;
  allocInfo.memoryTypeIndex = findMemoryType(deviceCtx,memRequirements.memoryTypeBits,properties);

  if(vkAllocateMemory(deviceCtx->device,&allocInfo,NULL,(bufferMemory))!=VK_SUCCESS){
    fprintf(stderr,"failed to allocate vertex buffer memory!\n");
    exit(EXIT_FAILURE);
  }

  if (vkBindBufferMemory(deviceCtx->device, *buffer, *bufferMemory, 0) != VK_SUCCESS) {
    fprintf(stderr, "failed to bind buffer memory!\n");
    exit(EXIT_FAILURE);
  }
}

void copyBuffer(CommandCtx* commandCtx,VkDeviceCtx* deviceCtx,VkBuffer srcBuffer,VkBuffer dstBuffer,VkDeviceSize size){
  // we must first allocatea temporary commandbuffe
  VkCommandBufferAllocateInfo allocInfo = {0};
  allocInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
  allocInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
  allocInfo.commandPool = commandCtx->pool;
  allocInfo.commandBufferCount = 1;

  VkCommandBuffer commandBuffer;
  vkAllocateCommandBuffers(deviceCtx->device,&allocInfo,&commandBuffer);

  // and immidiatly start recording the command buffer
  VkCommandBufferBeginInfo beginInfo = {0};
  beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
  beginInfo.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
  vkBeginCommandBuffer(commandBuffer,&beginInfo);

  VkBufferCopy copyRegion = {0};
  copyRegion.srcOffset = 0;//Optional
  copyRegion.dstOffset = 0;//Optional
  copyRegion.size = size;
  vkCmdCopyBuffer(commandBuffer,srcBuffer,dstBuffer,1,&copyRegion);
  vkEndCommandBuffer(commandBuffer);

  VkSubmitInfo submitInfo = {0};
  submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
  submitInfo.commandBufferCount = 1;
  submitInfo.pCommandBuffers = &commandBuffer;
  vkQueueSubmit(deviceCtx->computeQueue,1,&submitInfo,VK_NULL_HANDLE);
  vkQueueWaitIdle(deviceCtx->computeQueue);

  vkFreeCommandBuffers(deviceCtx->device,commandCtx->pool,1,&commandBuffer);
}

void createParticlesBuffer(FrameUniforms* particlesBuffers,VkDeviceCtx* deviceCtx,CommandCtx* commandCtx,Particle* particles,int particlesCount){
  VkDeviceSize bufferSize = sizeof(particles[0])*particlesCount;
  VkBuffer stagingBuffer = {0};
  VkDeviceMemory stagingBufferMemory = {0};
  createBuffer(deviceCtx,bufferSize,VK_BUFFER_USAGE_TRANSFER_SRC_BIT,VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,&stagingBuffer,&stagingBufferMemory);

  //NOTE: Filling the vertex buffer
  // mapping the buffer memory into CPU accessible memory with vkMapMemory.
  void* data;
  vkMapMemory(deviceCtx->device, stagingBufferMemory, 0, bufferSize, 0, &data);
  // This function allows us to access a region of the specified memory resource defined by an offset and size. 
  // Theoffset and size here are 0 and bufferInfo.size
  memcpy(data,particles,(size_t)bufferSize);
  vkUnmapMemory(deviceCtx->device, stagingBufferMemory);

  for(int i=0;i<2;i++){
    createBuffer(deviceCtx,bufferSize,VK_BUFFER_USAGE_STORAGE_BUFFER_BIT|VK_BUFFER_USAGE_TRANSFER_SRC_BIT|VK_BUFFER_USAGE_TRANSFER_DST_BIT,VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT,&(particlesBuffers->buffers[i]),&(particlesBuffers->memory[i]));
    // we can now call copy Buffer from the create Vertex Buffer function to move the vertex data to the device local buffer
    copyBuffer(commandCtx,deviceCtx,stagingBuffer,particlesBuffers->buffers[i],bufferSize);
  }

  vkDestroyBuffer(deviceCtx->device,stagingBuffer,NULL);
  vkFreeMemory(deviceCtx->device,stagingBufferMemory,NULL);
}

//void createGridBuffer(GridBuffer* grid,VkDeviceCtx* deviceCtx,CommandCtx* commandCtx,uint32_t* cellCount,uint32_t* cellStart,uint32_t* cellParticles,uint32_t num_cells,uint32_t particlesCount)

void createGridBuffer(GridBuffer* grid,VkDeviceCtx* deviceCtx,CommandCtx* commandCtx,uint32_t num_cells,uint32_t particlesCount){
  int max_particles_per_cell = 8;
  VkDeviceSize cellCountSize = sizeof(uint32_t)*num_cells;
  VkDeviceSize cellStartSize = sizeof(uint32_t)*num_cells;
  VkDeviceSize cellParticlesSize = sizeof(uint32_t)*num_cells* max_particles_per_cell;

  //VkBuffer stagingBuffer = {0};
  //VkDeviceMemory stagingBufferMemory = {0};
  //NOTE: first the cell count buffer
  //createBuffer(deviceCtx,cellCountSize,VK_BUFFER_USAGE_TRANSFER_SRC_BIT,VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,&stagingBuffer,&stagingBufferMemory);

  //void* data;
  // vkMapMemory(deviceCtx->device, stagingBufferMemory, 0, cellCountSize, 0, &data);
  //memcpy(data,cellCount,(size_t)cellCountSize);
  //vkUnmapMemory(deviceCtx->device,stagingBufferMemory);
  
  createBuffer(deviceCtx,cellCountSize,VK_BUFFER_USAGE_STORAGE_BUFFER_BIT | VK_BUFFER_USAGE_TRANSFER_DST_BIT,VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT,&(grid->cellCountBuffer),&(grid->cellCountMemory));
  //copyBuffer(commandCtx,deviceCtx,stagingBuffer,grid->cellCountBuffer,cellCountSize);

  //vkDestroyBuffer(deviceCtx->device,stagingBuffer,NULL);
  //vkFreeMemory(deviceCtx->device,stagingBufferMemory,NULL);

  //NOTE: now the cell start buffer
  //createBuffer(deviceCtx,cellStartSize,VK_BUFFER_USAGE_TRANSFER_SRC_BIT,VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,&stagingBuffer,&stagingBufferMemory);

  //vkMapMemory(deviceCtx->device, stagingBufferMemory, 0, cellStartSize, 0, &data);
  //memcpy(data,cellStart,(size_t)cellStartSize);
  //vkUnmapMemory(deviceCtx->device,stagingBufferMemory);
  
  createBuffer(deviceCtx,cellStartSize,VK_BUFFER_USAGE_STORAGE_BUFFER_BIT | VK_BUFFER_USAGE_TRANSFER_DST_BIT,VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT,&(grid->cellStartBuffer),&(grid->cellStartMemory));
  //copyBuffer(commandCtx,deviceCtx,stagingBuffer,grid->cellStartBuffer,cellStartSize);

  // vkDestroyBuffer(deviceCtx->device,stagingBuffer,NULL);
  //vkFreeMemory(deviceCtx->device,stagingBufferMemory,NULL);

  //NOTE: now the cell particles buffer
  //createBuffer(deviceCtx,cellParticlesSize,VK_BUFFER_USAGE_TRANSFER_SRC_BIT,VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,&stagingBuffer,&stagingBufferMemory);

  //vkMapMemory(deviceCtx->device, stagingBufferMemory, 0, cellParticlesSize, 0, &data);
  //memcpy(data,cellParticles,(size_t)cellParticlesSize);
  //vkUnmapMemory(deviceCtx->device,stagingBufferMemory);
  
  createBuffer(deviceCtx,cellParticlesSize,VK_BUFFER_USAGE_STORAGE_BUFFER_BIT | VK_BUFFER_USAGE_TRANSFER_DST_BIT,VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT,&(grid->cellParticlesBuffer),&(grid->cellParticlesMemory));
  //copyBuffer(commandCtx,deviceCtx,stagingBuffer,grid->cellParticlesBuffer,cellParticlesSize);

  //vkDestroyBuffer(deviceCtx->device,stagingBuffer,NULL);
  //vkFreeMemory(deviceCtx->device,stagingBufferMemory,NULL);
}

void createReadBackBuffer(ReadbackBuffers* readbackBuffer,VkDeviceCtx* deviceCtx,Particle* particles,int particlesCount){
  VkDeviceSize bufferSize = sizeof(particles[0])*particlesCount;
  createBuffer(deviceCtx,bufferSize,VK_BUFFER_USAGE_TRANSFER_DST_BIT,VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,&(readbackBuffer->buffer),&(readbackBuffer->memory));
  vkMapMemory(deviceCtx->device, readbackBuffer->memory, 0, bufferSize, 0, &(readbackBuffer->mapped));

}

void cleanReadBackBuffer(ReadbackBuffers* readbackBuffer,VkDeviceCtx* deviceCtx){
  vkUnmapMemory(deviceCtx->device,readbackBuffer->memory);
  vkDestroyBuffer(deviceCtx->device,readbackBuffer->buffer,NULL);
  vkFreeMemory(deviceCtx->device,readbackBuffer->memory,NULL);
}

void cleanParticleBuffers(FrameUniforms* particlesBuffers,VkDeviceCtx* deviceCtx,CommandCtx* commandCtx){
  vkDestroyBuffer(deviceCtx->device, particlesBuffers->buffers[0], NULL);
  vkFreeMemory(deviceCtx->device, particlesBuffers->memory[0], NULL);

  vkDestroyBuffer(deviceCtx->device, particlesBuffers->buffers[1], NULL);
  vkFreeMemory(deviceCtx->device, particlesBuffers->memory[1], NULL);
}


void cleanGridBuffer(GridBuffer* gridBuffer,VkDeviceCtx* deviceCtx,CommandCtx* commandCtx){
  vkDestroyBuffer(deviceCtx->device, gridBuffer->cellCountBuffer, NULL);
  vkFreeMemory(deviceCtx->device, gridBuffer->cellCountMemory, NULL);

  vkDestroyBuffer(deviceCtx->device, gridBuffer->cellStartBuffer, NULL);
  vkFreeMemory(deviceCtx->device, gridBuffer->cellStartMemory, NULL);

  vkDestroyBuffer(deviceCtx->device, gridBuffer->cellParticlesBuffer, NULL);
  vkFreeMemory(deviceCtx->device, gridBuffer->cellParticlesMemory, NULL);
}
