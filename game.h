#pragma once

#include <stdint.h>
#include "my_math.h"

typedef struct{
  vec2 position;
  vec2 velocity;
  vec4 color;
}Particle;

typedef struct{
  uint32_t particleCount;
  float particleDiameter;
  uint32_t width,height;
  uint32_t mode;
  float cellSize;
  uint32_t  cols;
  uint32_t  rows;
  uint32_t  numCells;
}pushConstants;




void initParticles(Particle* particles,int particlesCount,int width,int height);
