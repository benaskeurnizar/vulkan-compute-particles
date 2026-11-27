#include "vk_instance.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


const char* validationLayers[] = { "VK_LAYER_KHRONOS_validation"};
int validationLayerCount = sizeof(validationLayers) / sizeof(validationLayers[0]);

const char* deviceExtensions[] = {0};
const int deviceExtensionsCount = 0;

#define MAX_FRAMES_IN_FLIGHT 2

#ifdef NDEBUG
const bool enableValidationLayers = false;
#else
const bool enableValidationLayers = true;
#endif

static VKAPI_ATTR VkBool32 VKAPI_CALL debugCallback(
						    VkDebugUtilsMessageSeverityFlagBitsEXT messageSeverity,
						    VkDebugUtilsMessageTypeFlagsEXT messageType,
						    const VkDebugUtilsMessengerCallbackDataEXT* pCallbackData,
						    void* pUserData){
  fprintf(stderr,"Validation Layer : %s\n",pCallbackData->pMessage);
  return VK_FALSE;
}

bool checkValidationLayerSupport(){
  uint32_t layerCount;
  vkEnumerateInstanceLayerProperties(&layerCount,NULL);
  VkLayerProperties* availableLayers = (VkLayerProperties*)calloc(layerCount,sizeof(VkLayerProperties));
  vkEnumerateInstanceLayerProperties(&layerCount,availableLayers);
  bool result = true;
  for(int j=0;j<validationLayerCount ;j++){
    bool layerFound = false;
    for(uint32_t i=0;i<layerCount;i++){
      if(strcmp(validationLayers[j],availableLayers[i].layerName)==0){
	layerFound = true;
	break;
      }
    }
    if(!layerFound){
      result = false;
    }
  }
  free(availableLayers);
  return result;
}

void populateDebugMessengerCreateInfo(VkDebugUtilsMessengerCreateInfoEXT* createInfo){
  //*createInfo = {0};
  createInfo->sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CREATE_INFO_EXT;
  createInfo->messageSeverity = VK_DEBUG_UTILS_MESSAGE_SEVERITY_VERBOSE_BIT_EXT |
    VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT |
    VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT;
  createInfo->messageType = VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT |
    VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT |
    VK_DEBUG_UTILS_MESSAGE_TYPE_PERFORMANCE_BIT_EXT;
  createInfo->pfnUserCallback = debugCallback;
  createInfo->pUserData = NULL; // optional
}


int createInstance(VkInstanceCtx* instanceCtx){
  if( enableValidationLayers && !checkValidationLayerSupport()){
    fprintf(stderr, "validation layers requested, but not available!\n");
    exit(EXIT_FAILURE);
  }

  VkApplicationInfo appInfo = {0};
  appInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
  appInfo.pApplicationName = "Compute Start";
  appInfo.applicationVersion = VK_MAKE_VERSION(1,0,0);
  appInfo.pEngineName = "No Engine";
  appInfo.engineVersion = VK_MAKE_VERSION(1,0,0);
  appInfo.apiVersion = VK_API_VERSION_1_3;

  VkInstanceCreateInfo createInfo = {0};
  createInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
  createInfo.pApplicationInfo = &appInfo;
  VkDebugUtilsMessengerCreateInfoEXT debugCreateInfo = {0};
  if(enableValidationLayers){
    createInfo.enabledLayerCount = (uint32_t)validationLayerCount;
    createInfo.ppEnabledLayerNames = validationLayers;
    populateDebugMessengerCreateInfo(&debugCreateInfo);
    createInfo.pNext = (VkDebugUtilsMessengerCreateInfoEXT*) &debugCreateInfo;
  }else{
    createInfo.enabledLayerCount = 0;
    createInfo.pNext = NULL;
  }

  const char* extensions[1];
  int numExtensions = 0;
  if (enableValidationLayers) {
    extensions[numExtensions++] = VK_EXT_DEBUG_UTILS_EXTENSION_NAME;
  }
  createInfo.enabledExtensionCount = numExtensions;
  createInfo.ppEnabledExtensionNames = extensions;

  VkResult result = vkCreateInstance(&createInfo,NULL,&(instanceCtx->instance));
  if(result != VK_SUCCESS){
    fprintf(stderr, "failed to create the instance!\n");
    exit(EXIT_FAILURE);
  }
  return 1;
}

VkResult CreateDebugUtilsMessengerEXT(VkInstance instance, const VkDebugUtilsMessengerCreateInfoEXT* pCreateInfo, const VkAllocationCallbacks* pAllocator,VkDebugUtilsMessengerEXT* pDebugMessenger){
  //VkResult (func*)(VkInstance,const VkDebugUtilsMessengerCreateInfoEXT*,const VkAllocationCallbacks* ,VkDebugUtilsMessengerEXT*);
  PFN_vkCreateDebugUtilsMessengerEXT func = (PFN_vkCreateDebugUtilsMessengerEXT) vkGetInstanceProcAddr(instance,"vkCreateDebugUtilsMessengerEXT");
  if(func != NULL){
    return func(instance,pCreateInfo,pAllocator,pDebugMessenger);
  }else{
    return VK_ERROR_EXTENSION_NOT_PRESENT;
  }
}


void setupDebugMessenger(VkInstanceCtx* instanceCtx){
  if(!enableValidationLayers)return;

  VkDebugUtilsMessengerCreateInfoEXT createInfo = {0};
  populateDebugMessengerCreateInfo(&createInfo);

  if (CreateDebugUtilsMessengerEXT(instanceCtx->instance, &createInfo, NULL, &(instanceCtx->debugMessenger)) != VK_SUCCESS) {
    fprintf(stderr,"failed to set up debug messenger \n");
  }
  
}

void DestroyDebugUtilsMessengerEXT(VkInstance instance,VkDebugUtilsMessengerEXT debugMessenger,const VkAllocationCallbacks* pAllocator){
  // Provided by VK_EXT_debug_utils
  void (*func)(VkInstance,VkDebugUtilsMessengerEXT, const VkAllocationCallbacks* ); //NOTE: PFN_vkDestroyDebugUtilsMessengerEXT
  func = (PFN_vkDestroyDebugUtilsMessengerEXT) vkGetInstanceProcAddr(instance,"vkDestroyDebugUtilsMessengerEXT");
  if(func != NULL){
    func(instance,debugMessenger,pAllocator);
  }
}


void createInstanceCtx(VkInstanceCtx* instanceCtx){
  int instanceCreation = createInstance(instanceCtx);
  if(instanceCreation){
    printf("instance created sucessfully!\n");
  }
  setupDebugMessenger(instanceCtx);
}


void cleanupInstanceCtx(VkInstanceCtx* instanceCtx){
  if(enableValidationLayers){
     DestroyDebugUtilsMessengerEXT(instanceCtx->instance,instanceCtx->debugMessenger,NULL);
  }
  vkDestroyInstance(instanceCtx->instance,NULL);
}
