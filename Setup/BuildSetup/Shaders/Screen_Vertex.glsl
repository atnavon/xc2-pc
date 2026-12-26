#version 460

layout (location = 0) in vec4 vPos;
layout (location = 1) in vec4 vTex0;

layout (location = 0) out vec2 outUV;

void main()
{
	gl_Position = vec4(vPos.xyz, 1.0);
	outUV = vTex0.xy;
}
