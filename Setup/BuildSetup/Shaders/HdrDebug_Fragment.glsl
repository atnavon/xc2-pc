#version 460

layout (binding = 0, std140) uniform _U_POST
{
	vec4 gParm;
} U_POST;

layout (binding = 0) uniform sampler2D s0;

layout (location = 0) in vec2 inUV;

layout (location = 0) out vec4 outColor;

void main()
{
	vec3 color = max(texture(s0, inUV).rgb * U_POST.gParm.x, vec3(0.0));
	float level = max(color.r, max(color.g, color.b));

	if (level <= 1.0)
	{
		float luma = dot(color, vec3(0.2126, 0.7152, 0.0722));

		outColor = vec4(vec3(pow(luma, U_POST.gParm.y) * 0.5), 1.0);
	}
	else if (level <= 2.0)
	{
		outColor = vec4(0.0, 0.0, 1.0, 1.0);
	}
	else if (level <= 4.0)
	{
		outColor = vec4(0.0, 1.0, 0.0, 1.0);
	}
	else if (level <= 8.0)
	{
		outColor = vec4(1.0, 1.0, 0.0, 1.0);
	}
	else if (level <= 16.0)
	{
		outColor = vec4(1.0, 0.0, 0.0, 1.0);
	}
	else
	{
		outColor = vec4(1.0, 0.0, 1.0, 1.0);
	}
}
