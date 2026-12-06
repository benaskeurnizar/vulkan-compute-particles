#include "vk_descriptor.h"
#include "vk_device.h"

#include "game.h"


void createDescriptorLayout(DescriptorCtx* descriptorsCtx,VkDeviceCtx* deviceCtx){
  VkDescriptorSetLayoutBinding ssboLayoutBinding1 = {0};
  ssboLayoutBinding1.binding = 0;
  ssboLayoutBinding1.descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER;
  ssboLayoutBinding1.descriptorCount = 1;
  ssboLayoutBinding1.stageFlags=VK_SHADER_STAGE_COMPUTE_BIT;
  ssboLayoutBinding1.pImmutableSamplers = NULL;//Optional

  VkDescriptorSetLayoutBinding ssboLayoutBinding2 = {0};
  ssboLayoutBinding2.binding = 1;
  ssboLayoutBinding2.descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER;
  ssboLayoutBinding2.descriptorCount = 1;
  ssboLayoutBinding2.stageFlags=VK_SHADER_STAGE_COMPUTE_BIT;
  ssboLayoutBinding2.pImmutableSamplers = NULL;//Optional

  VkDescriptorSetLayoutBinding ssboLayoutBinding3 = {0};
  ssboLayoutBinding3.binding = 2;
  ssboLayoutBinding3.descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER;
  ssboLayoutBinding3.descriptorCount = 1;
  ssboLayoutBinding3.stageFlags=VK_SHADER_STAGE_COMPUTE_BIT;
  ssboLayoutBinding3.pImmutableSamplers = NULL;//Optional

  VkDescriptorSetLayoutBinding ssboLayoutBinding4 = {0};
  ssboLayoutBinding4.binding = 3;
  ssboLayoutBinding4.descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER;
  ssboLayoutBinding4.descriptorCount = 1;
  ssboLayoutBinding4.stageFlags=VK_SHADER_STAGE_COMPUTE_BIT;
  ssboLayoutBinding4.pImmutableSamplers = NULL;//Optional

  VkDescriptorSetLayoutBinding ssboLayoutBinding5 = {0};
  ssboLayoutBinding5.binding = 4;
  ssboLayoutBinding5.descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER;
  ssboLayoutBinding5.descriptorCount = 1;
  ssboLayoutBinding5.stageFlags=VK_SHADER_STAGE_COMPUTE_BIT;
  ssboLayoutBinding5.pImmutableSamplers = NULL;//Optional

  VkDescriptorSetLayoutBinding bindings[] = {ssboLayoutBinding1,ssboLayoutBinding2,ssboLayoutBinding3,ssboLayoutBinding4,ssboLayoutBinding5};
  VkDescriptorSetLayoutCreateInfo layoutInfo = {0};
  layoutInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
  layoutInfo.bindingCount = sizeof(bindings)/sizeof(bindings[0]);
  layoutInfo.pBindings = bindings;
  if(vkCreateDescriptorSetLayout(deviceCtx->device,&layoutInfo,NULL,&(descriptorsCtx->layout)) != VK_SUCCESS ){
     fprintf(stderr,"failed to create descriptor set layout !\n");
     exit(EXIT_FAILURE);
  }
}


void createDescriptorPool(DescriptorCtx* descriptorsCtx,VkDeviceCtx* deviceCtx){
  uint32_t descriptorCount = MAX_FRAMES_IN_FLIGHT;
  VkDescriptorPoolSize poolSize = {0};
  poolSize.type = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER;
  poolSize.descriptorCount = descriptorCount*5;

  VkDescriptorPoolCreateInfo poolInfo = {0};
  poolInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
  poolInfo.poolSizeCount = 1;
  poolInfo.pPoolSizes = &poolSize;
  poolInfo.maxSets = descriptorCount;

  if(vkCreateDescriptorPool(deviceCtx->device,&poolInfo,NULL,&(descriptorsCtx->pool))!=VK_SUCCESS){
    fprintf(stderr,"failed to create descriptor pool!\n");
    exit(EXIT_FAILURE);
  }
}

void updateDescritorTemp(DescriptorCtx* descriptorsCtx,VkDeviceCtx* deviceCtx,VkBuffer buffer,uint32_t binding,uint32_t set){
  VkDescriptorBufferInfo descInfo = {0};
  descInfo.buffer = buffer;
  descInfo.range = VK_WHOLE_SIZE;
      
  VkWriteDescriptorSet write = {0};
  write.sType=VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
  write.dstSet= descriptorsCtx->sets[set];
  write.dstBinding=binding;
  write.dstArrayElement=0;
  write.descriptorType=VK_DESCRIPTOR_TYPE_STORAGE_BUFFER;
  write.descriptorCount=1;
  write.pBufferInfo = &descInfo;

  vkUpdateDescriptorSets(deviceCtx->device, 1, &write, 0,NULL);
}

void createDescriptorSets(DescriptorCtx* descriptorsCtx,VkDeviceCtx* deviceCtx,FrameUniforms* particleUniforms,GridBuffer* gridBuffer){

  uint32_t descriptorCount =  MAX_FRAMES_IN_FLIGHT;
  VkDescriptorSetLayout* layouts = (VkDescriptorSetLayout*)malloc(sizeof(VkDescriptorSetLayout) *descriptorCount);

  for (int i = 0; i < (descriptorCount); i++) {
    layouts[i] = descriptorsCtx->layout;
  }

  VkDescriptorSetAllocateInfo allocInfo = {0};
  allocInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
  allocInfo.descriptorPool = descriptorsCtx->pool;
  allocInfo.descriptorSetCount = (uint32_t)descriptorCount;
  allocInfo.pSetLayouts = layouts;

 
  descriptorsCtx->sets = (VkDescriptorSet*)malloc(sizeof(VkDescriptorSet)*descriptorCount);
  if(vkAllocateDescriptorSets(deviceCtx->device,&allocInfo,descriptorsCtx->sets)!=VK_SUCCESS){
    fprintf(stderr,"failed to create descriptor sets!\n");
    exit(EXIT_FAILURE);
  }

  uint32_t setIndex = 0;
  for(size_t i=0;i<MAX_FRAMES_IN_FLIGHT;i++){
    VkDescriptorBufferInfo in = {0};
    VkDescriptorBufferInfo out = {0};
    in.buffer = particleUniforms->buffers[i];
    out.buffer = particleUniforms->buffers[1-i];
    in.range = VK_WHOLE_SIZE;out.range = VK_WHOLE_SIZE;
      
    VkWriteDescriptorSet writes[2] = {0};
    writes[0].sType=VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
    writes[0].dstSet= descriptorsCtx->sets[setIndex];
    writes[0].dstBinding=0;
    writes[0].dstArrayElement=0;
    writes[0].descriptorType=VK_DESCRIPTOR_TYPE_STORAGE_BUFFER;
    writes[0].descriptorCount=1;
    writes[0].pBufferInfo = &in;
    writes[0].pImageInfo = NULL; // Optional
    writes[0].pTexelBufferView = NULL; // Optional

    writes[1].sType=VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
    writes[1].dstSet= descriptorsCtx->sets[setIndex];
    writes[1].dstBinding=1;
    writes[1].dstArrayElement=0;
    writes[1].descriptorType=VK_DESCRIPTOR_TYPE_STORAGE_BUFFER;
    writes[1].descriptorCount=1;
    writes[1].pBufferInfo = &out;
    writes[1].pImageInfo = NULL; // Optional
    writes[1].pTexelBufferView = NULL; // Optional
    vkUpdateDescriptorSets(deviceCtx->device, 2, writes, 0,NULL);

   
    updateDescritorTemp(descriptorsCtx,deviceCtx,gridBuffer->cellCountBuffer,2,setIndex);
    updateDescritorTemp(descriptorsCtx,deviceCtx,gridBuffer->cellStartBuffer,3,setIndex);
    updateDescritorTemp(descriptorsCtx,deviceCtx,gridBuffer->cellParticlesBuffer,4,setIndex);
   
    setIndex++;
  }
  free(layouts);
}

void createDescriptorPoolsSets(DescriptorCtx* descriptorsCtx,VkDeviceCtx* deviceCtx, FrameUniforms* particleUniforms,GridBuffer* gridBuffer){
  createDescriptorPool(descriptorsCtx,deviceCtx);
  createDescriptorSets(descriptorsCtx,deviceCtx,particleUniforms,gridBuffer);
}


void cleanDescriptorLayout(DescriptorCtx* descriptorsCtx,VkDeviceCtx* deviceCtx){
  vkDestroyDescriptorSetLayout(deviceCtx->device,descriptorsCtx->layout,NULL);
}


void cleanupDescriptorPoolSets(DescriptorCtx* descriptorsCtx,VkDeviceCtx* deviceCtx){
  vkDestroyDescriptorPool(deviceCtx->device, descriptorsCtx->pool, NULL);
  free(descriptorsCtx->sets); 
}
