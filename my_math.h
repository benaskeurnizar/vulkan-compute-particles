#pragma once

#include <math.h>

#define PI 3.14159265358979323846f

typedef float vec2[2];
typedef float vec3[3];
typedef float vec4[4];

typedef float mat3[3][3];
typedef float mat4[4][4];

int maxi(int a,int b);

int mini(int a,int b);
  
float max4(float a,float b,float c,float d);
float min4(float a, float b, float c, float d);

float clamp(float value, float min, float max);
int clampi(int value, int min, int max);

float deg_to_rad(float deg);
void vec3_normalize(vec3 v);

float vec3_dot(vec3 a,vec3 b);
void vec3_cross(vec3 a, vec3 b, vec3 result);

