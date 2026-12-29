#version 460

layout (binding = 0, std140) uniform _U_POST
{
	vec4 gScal;
	vec4 zcoeff;
	vec4 deppam;
	vec4 ratio;
#ifdef SWITCH2_EDITION
	vec4 hdrpam;
#endif
	vec4 hdrParm;
} U_POST;

layout (binding = 0) uniform sampler2D s0;

#if DEP == 1 || TRANS_Z == 1
layout (binding = 1) uniform sampler2D dep;
#endif

#if TRANS_Z == 1
layout (binding = 2) uniform sampler3D t3dNear;
layout (binding = 3) uniform sampler3D t3dFar;
#else
layout (binding = 2) uniform sampler3D t3d;
#endif

layout (location = 0) in vec2 inUV;

layout (location = 0) out vec4 outColor;

const float DISPLAY_GAMMA = 2.2;

vec3 CompressHighlights(vec3 color)
{
	float displayRange = max(U_POST.hdrParm.x - 1.0, 0.001);
	float sceneRange = max(U_POST.hdrParm.y - 1.0, displayRange);
	float range = sceneRange / displayRange;
	vec3 excess = max(color - 1.0, 0.0) / displayRange;

	return min(color, 1.0) + min(excess * (1.0 + excess / (range * range)) / (1.0 + excess), 1.0) * displayRange;
}

void main()
{
	vec3 scene = max(texture(s0, inUV).rgb * U_POST.ratio.x, 0.0);
	vec3 coord = clamp(scene, 0.0, 1.0);
	vec3 highlight = 1.0 + max(scene - 1.0, 0.0) * U_POST.hdrParm.z;

#if SRGB == 1
	coord = pow(coord, vec3(U_POST.deppam.x));
	highlight = pow(highlight, vec3(U_POST.deppam.x));
#endif

	coord = coord * U_POST.ratio.z + U_POST.ratio.w;

#if DEP == 1 || TRANS_Z == 1
	float depth = dot(texture(dep, inUV).rgb, vec3(0.125, 31.875, 8128.125));
#endif

#if TRANS_Z == 1
	float blend = pow(clamp((depth - U_POST.zcoeff.x) * U_POST.zcoeff.y, 0.0, 1.0), U_POST.zcoeff.z) * U_POST.zcoeff.w;
	vec3 color = mix(texture(t3dNear, coord).rgb, texture(t3dFar, coord).rgb, blend);
#else
	vec3 color = texture(t3d, coord).rgb;
#endif

	vec3 extended = color * highlight;
	vec3 fitted = pow(CompressHighlights(pow(extended, vec3(DISPLAY_GAMMA))), vec3(1.0 / DISPLAY_GAMMA));

	outColor = vec4(mix(extended, fitted, greaterThan(extended, vec3(1.0))), 1.0);

#if DEP == 1
	float viewZ = -2.0 * depth;

	gl_FragDepth = (viewZ * U_POST.deppam.y + U_POST.deppam.z) / -viewZ;
#endif
}
