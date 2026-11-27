#include "my_math.h"

#define MY_PI 3.14159265358979323846f

static inline float my_rad(float degrees)
{
    return degrees * (MY_PI / 180.0f);
}

float maxf(float a, float b) {
    return (a > b) ? a : b;
}

float minf(float a, float b) {
    return (a < b) ? a : b;
}

int maxi(int a,int b) {
    return (a > b) ? a : b;
}

int mini(int a,int b) {
    return (a < b) ? a : b;
}


float max4(float a,float b,float c,float d){
  float m;
  if(a>b){
    m=a;
  }else{
    m=b;
  }
  if(c>m){
    m=c;
  }
  if(d>m){
    m = d;
  }
  return m;
}

float min4(float a, float b, float c, float d){
    float m = a < b ? a : b;
    float n = c < d ? c : d;
    return m < n ? m : n;
}

float clamp(float value, float min, float max){
    if(value < min) return min;
    if(value > max) return max;
    return value;
}

float smoothstep(float edge0, float edge1, float x)
{
    float t = clamp((x - edge0) / (edge1 - edge0), 0.0f, 1.0f);
    return t * t * (3.0f - 2.0f * t);
}

int clampi(int value, int min, int max){
    if(value < min) return min;
    if(value > max) return max;
    return value;
}

float deg_to_rad(float deg){
  return deg*PI/180.0;
}

void vec3_normalize(vec3 v){
  float ep = 0.001;
  float len = sqrtf(v[0]*v[0]+v[1]*v[1]+v[2]*v[2]);
  if(fabs(len) < (1.0+ep) && fabs(len)>(1.0-ep)){
    return;
  }
  v[0]/=len;v[1]/=len;v[2]/=len;
}

void vec3_cross(vec3 a, vec3 b, vec3 result){
    result[0] = a[1]*b[2] - a[2]*b[1];
    result[1] = a[2]*b[0] - a[0]*b[2];
    result[2] = a[0]*b[1] - a[1]*b[0];
}




float vec3_dot(vec3 a,vec3 b){
  float result = 0.0;
  for(int i=0;i<3;i++){
    result += a[i]*b[i];
  }
  return result;
}


void swapf(float* a,float* b){
  float x = *a;
  *a = *b;
  *b = x;
}

