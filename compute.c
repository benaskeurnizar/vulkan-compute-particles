#include "compute.h"
#include "vk_buffer.h"
#include "game.h"

void recordCommands(vulkanStruct* vc,int particlesCount,int frameCount,int width,int height){
  VkCommandBuffer commandBuffer =
    vc->commandsCtx.buffers[frameCount];

  VkCommandBufferBeginInfo beginInfo = {0};
  beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;

  if (vkBeginCommandBuffer(commandBuffer, &beginInfo) != VK_SUCCESS) {
    fprintf(stderr, "failed to begin recording command buffer!\n");
    exit(EXIT_FAILURE);
  }

  vkCmdResetQueryPool(commandBuffer,vc->queryPool,0,4);

  vkCmdBindPipeline(commandBuffer,
		    VK_PIPELINE_BIND_POINT_COMPUTE,
		    vc->pipelineCtx.computePipeline);

  vkCmdBindDescriptorSets(
			  commandBuffer,
			  VK_PIPELINE_BIND_POINT_COMPUTE,
			  vc->pipelineCtx.pipelineLayout,
			  0,
			  1,
			  &vc->descriptorsCtx.sets[0],
			  0,
			  NULL);

  pushConstants pc = {0};
  pc.width = width;
  pc.height = height;
  pc.particleCount = particlesCount;
  pc.particleDiameter = 4.0;
  pc.mode = 0;
  pc.cellSize = vc->gridBuffer.cell_size;
  pc.cols = vc->gridBuffer.cols;
  pc.rows = vc->gridBuffer.rows;
  pc.numCells = vc->gridBuffer.num_cells;
  //NOTE: INTEGRATE
  vkCmdPushConstants(commandBuffer,vc->pipelineCtx.pipelineLayout, VK_SHADER_STAGE_COMPUTE_BIT,0,sizeof(pushConstants),&pc);

  int groups = (particlesCount+255)/256 ;
  vkCmdWriteTimestamp(commandBuffer,VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT,vc->queryPool,0);
  vkCmdDispatch(commandBuffer,
		groups,
		1,
		1);

  VkMemoryBarrier memBarrier = {0};
  memBarrier.sType = VK_STRUCTURE_TYPE_MEMORY_BARRIER;
  memBarrier.srcAccessMask = VK_ACCESS_SHADER_WRITE_BIT;
  memBarrier.dstAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT | VK_ACCESS_SHADER_WRITE_BIT;
  
  vkCmdPipelineBarrier( commandBuffer,
		       VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT,
		       VK_PIPELINE_STAGE_TRANSFER_BIT | VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT,
		       0,
		       1,
		       &memBarrier,
		       0,
		       NULL,
		       0,
		       NULL);
  //NOTE: CLEAR cellCount
  vkCmdWriteTimestamp(commandBuffer,VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT,vc->queryPool,1);
  vkCmdFillBuffer(commandBuffer,vc->gridBuffer.cellCountBuffer,0,sizeof(uint32_t)*vc->gridBuffer.num_cells,0);
  VkMemoryBarrier memBarrier1 = {0};
  memBarrier1.sType = VK_STRUCTURE_TYPE_MEMORY_BARRIER;
  memBarrier1.srcAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT | VK_ACCESS_SHADER_WRITE_BIT;
  memBarrier1.dstAccessMask = VK_ACCESS_SHADER_WRITE_BIT | VK_ACCESS_SHADER_READ_BIT;
  
  vkCmdPipelineBarrier( commandBuffer,
			VK_PIPELINE_STAGE_TRANSFER_BIT | VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT,
			VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT,
		       0,
		       1,
		       &memBarrier1,
		       0,
		       NULL,
		       0,
		       NULL);
  
  //NOTE: GRID PASS
  vkCmdBindDescriptorSets(
			  commandBuffer,
			  VK_PIPELINE_BIND_POINT_COMPUTE,
			  vc->pipelineCtx.pipelineLayout,
			  0,
			  1,
			  &vc->descriptorsCtx.sets[1],
			  0,
			  NULL);
  pc.mode = 2;
  vkCmdPushConstants(commandBuffer,vc->pipelineCtx.pipelineLayout, VK_SHADER_STAGE_COMPUTE_BIT,0,sizeof(pushConstants),&pc);
  vkCmdDispatch(commandBuffer,
		groups,
		1,
		1);

  VkMemoryBarrier memBarrier2 = {0};
  memBarrier2.sType = VK_STRUCTURE_TYPE_MEMORY_BARRIER;
  memBarrier2.srcAccessMask = VK_ACCESS_SHADER_WRITE_BIT ;
  memBarrier2.dstAccessMask = VK_ACCESS_SHADER_READ_BIT ;
  
  vkCmdPipelineBarrier( commandBuffer,
		       VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT,
		       VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT,
		       0,
		       1,
		       &memBarrier2,
		       0,
		       NULL,
		       0,
		       NULL);

  //NOTE: COLLISION
  vkCmdBindDescriptorSets(
			  commandBuffer,
			  VK_PIPELINE_BIND_POINT_COMPUTE,
			  vc->pipelineCtx.pipelineLayout,
			  0,
			  1,
			  &vc->descriptorsCtx.sets[1],
			  0,
			  NULL);
  pc.mode = 1;
  vkCmdPushConstants(commandBuffer,vc->pipelineCtx.pipelineLayout, VK_SHADER_STAGE_COMPUTE_BIT,0,sizeof(pushConstants),&pc);
  vkCmdDispatch(commandBuffer,
		groups,
		1,
		1);

  VkMemoryBarrier memBarrier3 = {0};
  memBarrier3.sType = VK_STRUCTURE_TYPE_MEMORY_BARRIER;
  memBarrier3.srcAccessMask = VK_ACCESS_SHADER_WRITE_BIT;
  memBarrier3.dstAccessMask = VK_ACCESS_TRANSFER_READ_BIT | VK_ACCESS_SHADER_READ_BIT;
  
  vkCmdPipelineBarrier( commandBuffer,
		       VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT,
		       VK_PIPELINE_STAGE_TRANSFER_BIT | VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT,
		       0,
		       1,
		       &memBarrier3,
		       0,
		       NULL,
		       0,
		       NULL);
  vkCmdWriteTimestamp(commandBuffer,VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT,vc->queryPool,2);
  
  VkBufferCopy copyRegion = {0};
  copyRegion.srcOffset = 0;//Optional
  copyRegion.dstOffset = 0;//Optional
  copyRegion.size = sizeof(Particle)*particlesCount;
  //NOTE: I SUPPOSED THAT INDEX = 1- frameCount since before i did :
  /*
    in.buffer = particleUniforms->buffers[i];
    out.buffer = particleUniforms->buffers[1-i];
   */
  vkCmdCopyBuffer(commandBuffer,vc->particleBuffers->buffers[0],vc->readbackBuffer->buffer,1,&copyRegion);

  vkCmdWriteTimestamp(commandBuffer,VK_PIPELINE_STAGE_TRANSFER_BIT,vc->queryPool,3);

  if (vkEndCommandBuffer(commandBuffer) != VK_SUCCESS) {
    fprintf(stderr, "failed to endcommand buffer!\n");
    exit(EXIT_FAILURE);
  }
}

void computeFrame(vulkanStruct* vc,Particle** particles,int particlesCount,int frameCount,int* firstFrame,int width,int height){
  //NOTE: frameCount is updated like this : = (frameCount+1)%MAX_FRAMES_IN_FLIGHT
  vkWaitForFences(vc->deviceCtx.device, 1, &(vc->syncCtx.computeFence), VK_TRUE, UINT64_MAX);

  vkResetCommandBuffer(vc->commandsCtx.buffers[frameCount], 0);

  if(!(*firstFrame)){
    // copy the data from gpu to my own buffer in the cpu
    memcpy(*particles,vc->readbackBuffer->mapped,sizeof(Particle)*particlesCount);
    uint64_t stamps[4];
    vkGetQueryPoolResults(vc->deviceCtx.device,vc->queryPool,0,4,sizeof(uint64_t)*4,stamps,sizeof(uint64_t),VK_QUERY_RESULT_64_BIT|VK_QUERY_RESULT_WAIT_BIT);

    float delta_integral_ms = (float)(stamps[1]-stamps[0])*vc->timeStampPeriod/1000000.0f;
    float delta_collision_ms = (float)(stamps[2]-stamps[1])*vc->timeStampPeriod/1000000.0f;
    float delta_transfer_ms = (float)(stamps[3]-stamps[2])*vc->timeStampPeriod/1000000.0f;
    printf("integrate %.3f ms | collision %.3f ms | copy %.3f ms\n",
       delta_integral_ms, delta_collision_ms, delta_transfer_ms);
  }else{
    *firstFrame = 0;
  }

  //TODO: RESET AND SUBMIT....
  vkResetFences(vc->deviceCtx.device,1,&(vc->syncCtx.computeFence));
  recordCommands(vc,particlesCount,frameCount,width,height);

  VkSubmitInfo submitInfo = {0};
  submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
  submitInfo.commandBufferCount = 1;
  submitInfo.pCommandBuffers = &(vc->commandsCtx.buffers[frameCount]);
  
  if(vkQueueSubmit(vc->deviceCtx.computeQueue,1,&submitInfo,vc->syncCtx.computeFence) != VK_SUCCESS){
    fprintf(stderr,"failed to submit compute command buffer!\n");
    exit(EXIT_FAILURE);
  }
  
}
