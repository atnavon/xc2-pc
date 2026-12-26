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

layout (location = 0) in vec4 vPos;
layout (location = 1) in vec4 vTex0;

layout (location = 0) out vec3 outViewRay;
layout (location = 1) out vec2 outUV;

const float MASK_DEPTH = -0.999938905;

void main()
{
	gl_Position = vec4(vPos.xy, MASK_DEPTH, 1.0);
	outViewRay = (U_POST.gProjInv * vPos).xyz;
	outUV = vTex0.xy;
}
