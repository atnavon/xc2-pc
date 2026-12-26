#version 460

layout (binding = 0, std140) uniform _U_POST
{
	mat4 gProjInv;
	vec4 Params;
	vec4 UVToScreenPos;
	vec4 LgtInfo;
	mat4 gProj;
	vec4 gClipParam;
} U_POST;

layout (binding = 0) uniform sampler2D gTDownDepth;
layout (binding = 1) uniform usampler2D gTExpStencil;

layout (location = 0) in vec3 inViewRay;
layout (location = 1) in vec2 inUV;

layout (location = 0) out vec4 outShadow;

const float MIN_STEPS = 16.0;
const float MAX_STEPS = 64.0;
const float FIRST_STEP = 1.0 / 33.0;
const uint STENCIL_NO_CAST = 1u;

float GetNoise(vec2 pixel)
{
	return fract(52.9829189 * fract(dot(pixel, vec2(0.06711056, 0.00583715))));
}

vec3 ViewToScreen(vec3 position)
{
	vec4 clip = U_POST.gProj * vec4(position, 1.0);

	return (clip.xyz / clip.w) * vec3(0.5, -0.5, 0.5) + 0.5;
}

float ViewDepthToScreen(float depth)
{
	return (depth * U_POST.gClipParam.x - U_POST.gClipParam.y) / (depth * U_POST.gClipParam.z);
}

void main()
{
	outShadow = vec4(0.0);

	float depth = textureLod(gTDownDepth, inUV, 0.0).x;

	if (depth > U_POST.Params.y)
	{
		return;
	}

	vec3 ray = U_POST.LgtInfo.xyz * U_POST.Params.x;
	vec3 viewStart = vec3(inViewRay.xy * (depth / -inViewRay.z), -depth);
	vec3 start = ViewToScreen(viewStart);
	vec3 delta = ViewToScreen(viewStart + ray) - start;
	float bias = (abs(delta.z) * U_POST.Params.z / 330.0 + abs(start.z) * 0.00001) * 0.1;
	float stepCount = clamp(ceil(length(delta.xy * vec2(textureSize(gTDownDepth, 0)))), MIN_STEPS, MAX_STEPS);
	float noise = GetNoise(gl_FragCoord.xy + 5.588238 * U_POST.Params.w);

	for (float i = 0.0; i < stepCount; i += 1.0)
	{
		float ratio = mix(FIRST_STEP, 1.0, (i + noise) / stepCount);
		vec3 position = start + delta * ratio;
		float hitDepth = textureLod(gTDownDepth, position.xy, 0.0).x;

		if (position.z < ViewDepthToScreen(hitDepth) + bias)
		{
			continue;
		}

		if (dot(vec3(ray.xy * ratio, depth - hitDepth), U_POST.LgtInfo.xyz) < 0.0)
		{
			continue;
		}

		uvec4 stencil = textureGather(gTExpStencil, position.xy, 0);

		outShadow = vec4(all(equal(stencil & STENCIL_NO_CAST, uvec4(0u))) ? 1.0 : 0.0);

		return;
	}
}
