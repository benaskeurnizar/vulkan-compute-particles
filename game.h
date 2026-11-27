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
  uint32_t collision_call;
}pushConstants;


void initParticles(Particle* particles,int particlesCount,int width,int height);
