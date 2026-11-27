struct Particle {
    float2 position;
    float2 velocity;
    float4 color;
};

struct PushConstants {
    uint particleCount;
    float particleDiameter;
    uint width;
    uint height;
    uint collision_call;
};

[[vk::push_constant]]
PushConstants pc;

[[vk::binding(0,0)]]StructuredBuffer<Particle> particlesIn;
[[vk::binding(1,0)]]RWStructuredBuffer<Particle> particlesOut;


void collisions(uint index){
     Particle p = particlesIn[index];
     float radius = pc.particleDiameter / 2.0;
     float2 dv = float2(0.0, 0.0);
     float2 dp = float2(0.0, 0.0);
     for(uint i=0;i<pc.particleCount;i++){
     	      if(i==index){
		continue;
	      }
	      float2 d = particlesIn[i].position - p.position;
	      float dist = length(d);
	      if(dist >= radius*2.0 || dist < 1e-6) continue;
	      
	      float2 n = d/dist;

	      float vrel = dot(p.velocity - particlesIn[i].velocity, n);
       	      if(vrel > 0.0) dv -= 0.75 * vrel * n;
       	      dp -= 0.5 * (radius*2.0 - dist) * n;
     }
     p.velocity += dv;
     p.position += dp;
     // X boundaries
     if (p.position.x <= radius && p.velocity.x < 0) {
     	p.position.x = radius;
    	p.velocity.x *= -0.8;
     }
     else if (p.position.x >= pc.width - radius && p.velocity.x > 0) {
     	  p.position.x = pc.width - radius;
    	  p.velocity.x *= -0.8;
     }

     // Y boundaries
     if (p.position.y <= radius && p.velocity.y < 0) {
     	p.position.y = radius;
    	p.velocity.y *= -0.8;
      }
     else if (p.position.y >= pc.height - radius && p.velocity.y > 0) {
     	  p.position.y = pc.height - radius;
    	  p.velocity.y *= -0.8;
      }

     float maxSpeed = 600.0;
     float speed = length(p.velocity);
     float4 blue = float4(0.0, 0.0, 1.0, 1.0);
     float4 red  = float4(1.0, 0.0, 0.0, 1.0);		
     float t = clamp(speed / maxSpeed, 0.0, 1.0);
     p.color = lerp(blue,red,t);
     particlesOut[index] = p;
}

[shader("compute")]
[numthreads(256,1,1)]
void main(uint3 threadID : SV_DispatchThreadID){
     float2 A = float2(0.0,500.0);
     float Dt = 0.016;
     uint index = threadID.x;
     if(index >= pc.particleCount){
         return;
     }

     if(pc.collision_call == 1){
	collisions(index);
	return;
     }
     particlesOut[index].velocity = particlesIn[index].velocity + A*Dt;
     particlesOut[index].velocity *= 0.999;
     particlesOut[index].position = particlesIn[index].position + particlesOut[index].velocity * Dt;

     // Flip movement at window border
     float radius = pc.particleDiameter / 2.0;

     // X boundaries
     if (particlesOut[index].position.x <= radius && particlesOut[index].velocity.x < 0) {
     	particlesOut[index].position.x = radius;
    	particlesOut[index].velocity.x *= -0.8;
     }
     else if (particlesOut[index].position.x >= pc.width - radius && particlesOut[index].velocity.x > 0) {
     	  particlesOut[index].position.x = pc.width - radius;
    	  particlesOut[index].velocity.x *= -0.8;
     }

     // Y boundaries
     if (particlesOut[index].position.y <= radius && particlesOut[index].velocity.y < 0) {
     	particlesOut[index].position.y = radius;
    	particlesOut[index].velocity.y *= -0.8;
      }
     else if (particlesOut[index].position.y >= pc.height - radius && particlesOut[index].velocity.y > 0) {
     	  particlesOut[index].position.y = pc.height - radius;
    	  particlesOut[index].velocity.y *= -0.8;
      }

     float maxSpeed = 600.0;
     float speed = length(particlesOut[index].velocity);
     float4 blue = float4(0.0, 0.0, 1.0, 1.0);
     float4 red  = float4(1.0, 0.0, 0.0, 1.0);		
     float t = clamp(speed / maxSpeed, 0.0, 1.0);
     particlesOut[index].color = lerp(blue,red,t);
}


