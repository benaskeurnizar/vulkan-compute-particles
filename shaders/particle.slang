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
    uint mode;
    float cellSize;
    uint  cols;
    uint  rows;
    uint  numCells;
};

[[vk::push_constant]]
PushConstants pc;

[[vk::binding(0,0)]]StructuredBuffer<Particle> particlesIn;
[[vk::binding(1,0)]]RWStructuredBuffer<Particle> particlesOut;
[[vk::binding(2,0)]]RWStructuredBuffer<uint> cellCount;
[[vk::binding(3,0)]]RWStructuredBuffer<uint> cellStart;
[[vk::binding(4,0)]]RWStructuredBuffer<uint> cellParticles;

void collision_helper(inout float2 dv,inout float2 dp,uint cell_index,Particle p,uint index){
     uint max_per_cell = 8;
     float radius = pc.particleDiameter / 2.0;
     uint count = min(cellCount[cell_index], max_per_cell);
     for(uint i=0;i<count;i++){
     	      uint particle_index = cellParticles[cell_index*max_per_cell+i];
	      if(index == particle_index){
	      	       continue;
	      }
	      float2 d = particlesIn[particle_index].position - p.position;
	      float dist = length(d);
	      if(dist >= radius*2.0 || dist < 1e-6) continue;
	      
	      float2 n = d/dist;

	      float vrel = dot(p.velocity - particlesIn[particle_index].velocity, n);
       	      if(vrel > 0.0) dv -= 0.75 * vrel * n;
       	      dp -= 0.5 * (radius*2.0 - dist) * n;
     }
}

void collisions(uint index){
     float cell_size = pc.particleDiameter;
     float radius = pc.particleDiameter / 2.0;
     uint max_per_cell = 8;
     Particle p = particlesIn[index];
     uint cell_x = (uint)clamp(p.position.x / cell_size, 0.0, (float)(pc.cols - 1));
     uint cell_y = (uint)clamp(p.position.y / cell_size, 0.0, (float)(pc.rows - 1));
     int cx = (int)cell_x, cy = (int)cell_y;
     float2 dv = float2(0.0, 0.0);
     float2 dp = float2(0.0, 0.0);
     for(int dy = -1;dy < 2;dy++){
     	     for(int dx = -1;dx < 2;dx++){
	     	     int nx = cx+dx;int ny = cy+dy;
		     if (nx < 0 || ny < 0 || nx >= (int)pc.cols || ny >= (int)pc.rows) continue;
		     uint cell_index = ((uint)ny*pc.cols)+(uint)nx;
		     collision_helper(dv,dp,cell_index,p,index);
	     }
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

void incrementCellCount(uint particle_index){
     uint max_per_cell = 8;
     float cell_size = pc.particleDiameter;

     Particle p = particlesIn[particle_index];
     uint cell_x = (uint)clamp(p.position.x / cell_size, 0.0, (float)(pc.cols - 1));
     uint cell_y = (uint)clamp(p.position.y / cell_size, 0.0, (float)(pc.rows - 1));
     uint cell_index = (cell_y*pc.cols)+cell_x;
     uint slot;
     InterlockedAdd(cellCount[cell_index],1,slot);
     if(slot < max_per_cell){
     	     cellParticles[cell_index*max_per_cell+slot] = particle_index;
     }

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

     if(pc.mode == 1){
	collisions(index);
	return;
     }

     if(pc.mode == 2){
     	incrementCellCount(index);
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


