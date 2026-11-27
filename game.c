#include "game.h"
#include <stdlib.h>

void initParticles(Particle* particles,int particlesCount,int width,int height){
  srand(42);

  float spacing = 5.0f;
  float margin  = 20.0f;
  int cols = (int)((width - 2 * margin) / spacing);

  for(int i = 0; i < particlesCount; i++){
    int col = i % cols;
    int row = i / cols;
    float offset = (row % 2) * (spacing / 2.0f);

    particles[i].position[0] = margin + col * spacing + offset
      + ((float)rand()/RAND_MAX - 0.5f);
    particles[i].position[1] = margin + row * spacing;

    particles[i].velocity[0] = ((float)rand()/RAND_MAX - 0.5f) * 40.0f;
    particles[i].velocity[1] = 0.0f;
    particles[i].color[0] = 0.0f;
    particles[i].color[1] = 0.0f;
    particles[i].color[2] = 1.0f;
    particles[i].color[3] = 1.0f;
  }


  /*
  for(int i=0;i<particlesCount;i++){
    particles[i].position[0] = ((float)rand()/RAND_MAX)*width;
    particles[i].position[1] = ((float)rand()/RAND_MAX)*height;

    particles[i].velocity[0] = ((float)rand() / RAND_MAX) * 2.0f - 1.0f;
    particles[i].velocity[1] = ((float)rand() / RAND_MAX) * 2.0f - 1.0f;

    particles[i].velocity[0]*=30.0f;
    particles[i].velocity[1]*=10.0f;

    particles[i].color[0] = ((float)rand() / RAND_MAX);
    particles[i].color[1] = ((float)rand() / RAND_MAX);
    particles[i].color[2] = ((float)rand() / RAND_MAX);
    particles[i].color[3] = 1.0;
    }*/
}
