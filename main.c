#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include "vulkan_setup.h"
#include "compute.h"
#include "game.h"
#include "SDL3\SDL.h"

#define WIDTH  1200
#define HEIGHT 800



int main(){
  printf("welcom to Vulkan Compute start!\n");

  if (!SDL_Init(SDL_INIT_VIDEO)) {
    fprintf(stderr, "SDL_Init failed: %s\n", SDL_GetError());
    return 1;
  }

  SDL_Window* window = SDL_CreateWindow("particles", WIDTH, HEIGHT, 0);
  if (!window) { fprintf(stderr, "window: %s\n", SDL_GetError()); return 1; }
  
  SDL_Renderer* renderer = SDL_CreateRenderer(window, NULL);
  if (!renderer) { fprintf(stderr, "window: %s\n", SDL_GetError()); return 1; }
  SDL_SetRenderVSync(renderer, 1);

  int particlesCount = 10000;
  Particle* particles = malloc(sizeof(Particle) * particlesCount);
  initParticles(particles,particlesCount,WIDTH,HEIGHT);

  vulkanStruct vc;
  initVulkan(&vc,particles,particlesCount,WIDTH,HEIGHT);

  int running = 1;
  int frameCount = 0;
  int firstFrame = 1;
  while(running){
    SDL_Event e;
    while (SDL_PollEvent(&e)) {
      if (e.type == SDL_EVENT_QUIT) running = false;
    }
    computeFrame(& vc,&particles,particlesCount,frameCount,&firstFrame,WIDTH,HEIGHT);
    frameCount = (frameCount+1)%2;
    SDL_SetRenderDrawColor(renderer, 10, 10, 20, 255);
    SDL_RenderClear(renderer);
    for(int i=0;i<particlesCount;i++){
      SDL_SetRenderDrawColor(renderer, particles[i].color[0]*255, particles[i].color[1]*255, particles[i].color[2]*255, 255);
      SDL_FRect r = { particles[i].position[0] - 2.0f, particles[i].position[1] - 2.0f, 4.0f, 4.0f };
      SDL_RenderFillRect(renderer, &r);
    }
    SDL_RenderPresent(renderer);
  }
  cleanupVulkan(&vc);
  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  SDL_Quit();
 
  return 0;
}
