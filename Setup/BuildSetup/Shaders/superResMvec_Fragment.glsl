#version 460

layout (binding = 0) uniform sampler2D s0;

layout (location = 0) in vec2 inUV;

layout (location = 0) out vec2 outVelocity;

void main()
{
	vec4 velocity = texture(s0, inUV);
	int signs = int(velocity.w * 3.01);
	vec2 movement = velocity.xy * velocity.xy * vec2((signs & 1) != 0 ? 1.0 : -1.0, (signs & 2) != 0 ? 1.0 : -1.0);

	outVelocity = vec2(-movement.x, movement.y);
}
