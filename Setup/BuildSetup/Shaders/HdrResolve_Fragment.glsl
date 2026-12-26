#version 460

layout (binding = 0, std140) uniform _U_POST
{
	vec4 gParam;
	vec4 gOfs;
	vec4 gScal;
	vec4 gDepScal;
	vec4 gRatio;
} U_POST;

layout (binding = 0) uniform sampler2D gTColor;

#if ENABLE_DEPTH_OUT == 1
layout (binding = 1) uniform sampler2D gTDep;
#endif

#if ENABLE_SHARPEN == 1 && ENABLE_SAMPLE_BLOOM == 1
#if ENABLE_DEPTH_OUT == 1
layout (binding = 2) uniform sampler2D gTBloom;
#else
layout (binding = 1) uniform sampler2D gTBloom;
#endif
#endif

layout (location = 0) in vec2 inUV;

layout (location = 0) out vec4 outColor;

vec4 SampleSDR(vec2 offset)
{
	return min(texture(gTColor, inUV + offset), 1.0);
}

void main()
{
	vec4 color = texture(gTColor, inUV);

#if ENABLE_SHARPEN == 1
	float sharpness = U_POST.gParam.y;

#if ENABLE_SAMPLE_BLOOM == 1
	sharpness *= clamp(1.0 - dot(texture(gTBloom, inUV).rgb, vec3(0.299, 0.587, 0.114)) * U_POST.gParam.w, 0.0, 1.0);
#endif

	vec4 sum = SampleSDR(vec2(0.0, -U_POST.gOfs.w))
		+ SampleSDR(vec2(0.0, U_POST.gOfs.w))
		+ SampleSDR(vec2(-U_POST.gOfs.z, 0.0))
		+ SampleSDR(vec2(U_POST.gOfs.z, 0.0));
	vec4 center = min(color, 1.0);

	color = clamp(center * (1.0 + 4.0 * sharpness) - sum * sharpness, 0.0, 1.0) + (color - center);
#endif

	outColor = color;

#if ENABLE_DEPTH_OUT == 1
	float viewZ = -2.0 * dot(texture(gTDep, inUV).rgb, vec3(0.125, 31.875, 8128.125));

	gl_FragDepth = (viewZ * U_POST.gRatio.y + U_POST.gRatio.z) / -viewZ;
#endif
}
