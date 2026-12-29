#version 460

layout (binding = 0, std140) uniform _U_POST
{
	vec4 gFragToUV;
	mat4 gProjInv;
	mat4 gProj;
	mat4 gToPrevScreen;
} U_POST;

layout (binding = 0) uniform sampler2D s0;

layout (location = 0) in vec2 inUV;

layout (location = 0) out vec2 outVelocity;

void main()
{
	vec2 uv = gl_FragCoord.xy * U_POST.gFragToUV.xy + U_POST.gFragToUV.zw;
	float viewDepth = dot(texture(s0, uv).rgb, vec3(0.125, 31.875, 8128.125));
	vec4 farPos = U_POST.gProjInv * vec4(uv.x * 2.0 - 1.0, 1.0 - uv.y * 2.0, 1.0, 1.0);
	vec3 ray = farPos.xyz / farPos.w;
	vec4 prev = U_POST.gToPrevScreen * vec4(ray * (viewDepth / -ray.z), 1.0);

	outVelocity = vec2(0.0);

	if (prev.w > 0.0)
	{
		outVelocity = (prev.xy / prev.w) * vec2(0.5, -0.5) + 0.5 - uv;

#ifdef SWITCH2_EDITION
		outVelocity *= 2.0;
#endif
	}
}
