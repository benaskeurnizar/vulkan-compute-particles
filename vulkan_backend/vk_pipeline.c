#include "vk_pipeline.h"


#include "game.h"

void createPipelineLayout(VkPipelineCtx* pipelineCtx,VkDeviceCtx* deviceCtx,DescriptorCtx* descriptorCtx){
  VkPushConstantRange pc;
  pc.stageFlags = VK_SHADER_STAGE_COMPUTE_BIT;
  pc.offset = 0;
  pc.size = sizeof(pushConstants);
  //Pipeline layout
  VkPipelineLayoutCreateInfo pipelineLayoutInfo = {0};
  pipelineLayoutInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
  pipelineLayoutInfo.setLayoutCount = 1; 
  pipelineLayoutInfo.pSetLayouts = &(descriptorCtx->layout); 
  pipelineLayoutInfo.pushConstantRangeCount = 1; 
  pipelineLayoutInfo.pPushConstantRanges = &pc; 
  if(vkCreatePipelineLayout(deviceCtx->device, &pipelineLayoutInfo,NULL, &(pipelineCtx->pipelineLayout)) != VK_SUCCESS) {
    fprintf(stderr,"failed to create pipeline layout!\n");
    exit(EXIT_FAILURE);
  }
}

VkShaderModule createShaderModule(VkDeviceCtx* deviceCtx,const char* code,int size){
  if((uintptr_t)code % 4 !=0){
    fprintf(stderr,"unaligned memory passed to createShaderModule\n");
    exit(EXIT_FAILURE);
  }
  VkShaderModuleCreateInfo createInfo = {0};
  createInfo.sType= VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
  createInfo.codeSize = size;
  createInfo.pCode = (const uint32_t*)code;
  
  VkShaderModule shaderModule;
  if(vkCreateShaderModule(deviceCtx->device,&createInfo,NULL,&shaderModule)!=VK_SUCCESS){
    fprintf(stderr, "failed to create shader module ! \n");
    exit(EXIT_FAILURE);
  }
  return shaderModule;
}

char* readShaderFile(int* size,const char* address){
  FILE* f = fopen(address,"rb");
  if(!f){
    fprintf(stderr,"failed to open the file : %s !\n",address);
    exit(EXIT_FAILURE);
  }
  fseek(f,0,SEEK_END);
  *size = (int)ftell(f);
  fseek(f,0,SEEK_SET);
  if(!(*size)){
    fprintf(stderr,"error while opening file %s , size was 0!\n",address);
    fclose(f);
    exit(EXIT_FAILURE);
  }
  char* result = calloc(*size,sizeof(char));
  if (!result) {
    fprintf(stderr, "out of memory while reading file %s!\n", address);
    fclose(f);
    exit(EXIT_FAILURE);
  }
  size_t read_size = fread((void*)result,sizeof(char),*size,f);
  // Optional check: verify all requested bytes were actually read
  if (read_size != (size_t)*size) {
    fprintf(stderr, "warning: expected %d bytes, but only read %zu from %s\n", *size, read_size, address);
  }
  fclose(f);
  return result;
}

void getAttributeDescriptions(VkVertexInputAttributeDescription* out){
  out[0].binding = 0;
  out[0].location = 0;
  out[0].format = VK_FORMAT_R32G32_SFLOAT;
  out[0].offset = offsetof(Particle,velocity);

  out[1].binding=0;
  out[1].location=1;
  out[1].format= VK_FORMAT_R32G32_SFLOAT;
  out[1].offset=offsetof(Particle,position);

  out[2].binding=0;
  out[2].location=2;
  out[2].format= VK_FORMAT_R32G32B32A32_SFLOAT;
  out[2].offset=offsetof(Particle,color);
}
VkVertexInputBindingDescription getBindingDescription(){
  VkVertexInputBindingDescription bindingDescription = {0};
  bindingDescription.binding = 0;
  bindingDescription.stride = sizeof(Particle);
  bindingDescription.inputRate = VK_VERTEX_INPUT_RATE_VERTEX;

  return bindingDescription;
}

void createComputePipeline(VkPipelineCtx* pipelineCtx,VkDeviceCtx* deviceCtx,DescriptorCtx* descriptorCtx){
  int shader_size;
  // char shader_name[] = "compute_shader.spv";
  //char* shader_address =  pathJoin(SHADERS,vert_name,strlen(shader_name),&shader_size);
  char* shader_address = "../shaders/particles.spv";

  char* shaderCode = readShaderFile(&shader_size,shader_address);

  //free(shader_address);
  
  
  VkShaderModule shaderModule = createShaderModule(deviceCtx,shaderCode,shader_size);

  VkPipelineShaderStageCreateInfo computeShaderStageInfo = {0};
  computeShaderStageInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
  computeShaderStageInfo.stage = VK_SHADER_STAGE_COMPUTE_BIT;
  computeShaderStageInfo.module = shaderModule;
  computeShaderStageInfo.pName = "main";

  // The compute pipeline
  VkComputePipelineCreateInfo pipelineInfo = {0};
  pipelineInfo.sType = VK_STRUCTURE_TYPE_COMPUTE_PIPELINE_CREATE_INFO;
  pipelineInfo.pNext = NULL;
  pipelineInfo.flags = 0;
  pipelineInfo.stage = computeShaderStageInfo;
  pipelineInfo.layout = pipelineCtx->pipelineLayout;
  pipelineInfo.basePipelineHandle = VK_NULL_HANDLE; // Optional
  pipelineInfo.basePipelineIndex =-1; // Optional
  if(vkCreateComputePipelines(deviceCtx->device,VK_NULL_HANDLE, 1, &pipelineInfo, NULL,&(pipelineCtx->computePipeline)) != VK_SUCCESS){
    fprintf(stderr,"failed to create compute pipeline!\n");
    exit(EXIT_FAILURE);
  }
  
  free(shaderCode);
  vkDestroyShaderModule(deviceCtx->device,shaderModule,NULL);
}

void createPipelineCtx(VkPipelineCtx* pipelineCtx,VkDeviceCtx* deviceCtx,DescriptorCtx* descriptorCtx){
  createPipelineLayout(pipelineCtx,deviceCtx,descriptorCtx);
  createComputePipeline(pipelineCtx,deviceCtx,descriptorCtx);
}



void cleanupPipelineCtx(VkPipelineCtx* pipelineCtx,VkDeviceCtx* deviceCtx){
  vkDestroyPipeline(deviceCtx->device,pipelineCtx->computePipeline,NULL);
  vkDestroyPipelineLayout(deviceCtx->device,pipelineCtx->pipelineLayout,NULL);
}
