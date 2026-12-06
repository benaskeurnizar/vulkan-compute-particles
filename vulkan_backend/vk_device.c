#include "vk_device.h"

QueueFamilyIndices findQueueFamilies(VkPhysicalDevice device) {
  QueueFamilyIndices indices = {0};

  uint32_t queueFamilyCount = 0;
  vkGetPhysicalDeviceQueueFamilyProperties(device,&queueFamilyCount,NULL);

  VkQueueFamilyProperties* queueFamilies = (VkQueueFamilyProperties*)calloc(queueFamilyCount,sizeof(VkQueueFamilyProperties));
  vkGetPhysicalDeviceQueueFamilyProperties(device,&queueFamilyCount,queueFamilies);
  for(uint32_t i=0;i<queueFamilyCount;i++){
    if(queueFamilies[i].queueFlags & VK_QUEUE_COMPUTE_BIT){     
      indices.computeFamily = i;
      indices.computeFamilyHasValue = true;      
    }
    if(indices.computeFamilyHasValue){
      break;
    }
  }
  free(queueFamilies);
  return indices;
}


bool checkDeviceExtensionSupport(VkPhysicalDevice device){
  uint32_t extensionsCount;
  vkEnumerateDeviceExtensionProperties(device,NULL,&extensionsCount,NULL);

  VkExtensionProperties* availableExtensions = (VkExtensionProperties*)malloc(sizeof(VkExtensionProperties)*extensionsCount);
  vkEnumerateDeviceExtensionProperties(device,NULL,&extensionsCount,availableExtensions);

  int count = deviceExtensionsCount;
  for(uint32_t i=0;i<extensionsCount;i++){
    for(int j=0;j< deviceExtensionsCount;j++){
      if(strcmp(deviceExtensions[j],availableExtensions[i].extensionName)==0){
	count--;
	break;
      }
    }
  }
  free(availableExtensions);   // <-- add this before returning
  return count <=0;
}


bool isDeviceSuitable(VkPhysicalDevice device){
  QueueFamilyIndices indices = findQueueFamilies(device);
  bool extensionsSupported = checkDeviceExtensionSupport(device);
  
  bool timeStampSupported = false;
  if(indices.computeFamilyHasValue){
    uint32_t count = 0;
    vkGetPhysicalDeviceQueueFamilyProperties(device,&count,NULL);
    VkQueueFamilyProperties* fams = (VkQueueFamilyProperties*)malloc(sizeof(VkQueueFamilyProperties)*count);
    vkGetPhysicalDeviceQueueFamilyProperties(device,&count,fams);
    if(fams[indices.computeFamily].timestampValidBits > 0){
      timeStampSupported = true;
    }
    free(fams);
  }
  return indices.computeFamilyHasValue && extensionsSupported && timeStampSupported;
}

void pickPhysicalDevice(VkInstanceCtx* Instance,VkDeviceCtx* Device){
  uint32_t deviceCount = 0;
  vkEnumeratePhysicalDevices(Instance->instance,&deviceCount,NULL);
  if(deviceCount == 0){
    fprintf(stderr,"failed to find GPUs with Vulkan support! \n");
    exit(EXIT_FAILURE);
  }
  VkPhysicalDevice* devices = (VkPhysicalDevice*)calloc(deviceCount,sizeof(VkPhysicalDevice));
  vkEnumeratePhysicalDevices(Instance->instance,&deviceCount,devices);
  for(uint32_t i=0;i<deviceCount;i++){
    if(isDeviceSuitable(devices[i])){
      Device->physicalDevice = devices[i];
      break;
    }
  }
  if(Device->physicalDevice == VK_NULL_HANDLE){
    fprintf(stderr,"failed to find GPUs with Vulkan support! \n");
    exit(EXIT_FAILURE);
  }

  
  free(devices);
}


void createLogicalDevice(VkDeviceCtx* Device){
  QueueFamilyIndices indices = findQueueFamilies(Device->physicalDevice);

  int allocation_size = 1;
  uint32_t queueFamily;
  if(indices.computeFamilyHasValue){
    queueFamily = indices.computeFamily;
  }else{
    fprintf(stderr,"IDK, something maybe wrong?? \n");
    exit(EXIT_FAILURE);
  }
  
  VkDeviceQueueCreateInfo* queueCreateInfos = (VkDeviceQueueCreateInfo*)malloc(sizeof(VkDeviceQueueCreateInfo)*allocation_size);
  float queuePriority = 1.0f;
  for(int i=0;i<allocation_size;i++){
    memset(&queueCreateInfos[i], 0, sizeof(VkDeviceQueueCreateInfo));
    queueCreateInfos[i].sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
    queueCreateInfos[i].queueFamilyIndex = queueFamily;
    queueCreateInfos[i].queueCount = 1;
    queueCreateInfos[i].pQueuePriorities = &queuePriority;
  }

  VkPhysicalDeviceFeatures deviceFeatures = {0};

  VkDeviceCreateInfo createInfo = {0};
  createInfo.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
  createInfo.pQueueCreateInfos = &(queueCreateInfos[0]);
  createInfo.queueCreateInfoCount = allocation_size;
  createInfo.pEnabledFeatures = &deviceFeatures;

  createInfo.enabledExtensionCount = deviceExtensionsCount;
  createInfo.ppEnabledExtensionNames = deviceExtensions;

  if(vkCreateDevice(Device->physicalDevice,&createInfo,NULL,&(Device->device)) != VK_SUCCESS){
    fprintf(stderr,"failed to create logical device! \n");
    exit(EXIT_FAILURE);
  }
  printf("logical device created successfully!\n");
  vkGetDeviceQueue(Device->device, indices.computeFamily, 0, &(Device->computeQueue));

  free(queueCreateInfos);
  
}

void createDeviceCtx(VkInstanceCtx* Instance,VkDeviceCtx* Device){
  memset(Device, 0, sizeof(*Device));
  pickPhysicalDevice(Instance,Device);
  createLogicalDevice(Device);
}

void cleanupDeviceCtx(VkDeviceCtx* Device){
  vkDestroyDevice(Device->device,NULL);
}
