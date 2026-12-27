#version 460

layout (binding = 0, std140) uniform _U_POST
{
	vec4 gSize;
	vec4 ofs[5];
} U_POST;

layout (binding = 0) uniform sampler2D s0;

layout (location = 0) in vec2 inUV;

layout (location = 0) out vec4 outColor;

float GetWeight(float position)
{
	int index = int(position);
	float weight = index < 3 ? U_POST.ofs[index + 2].z : 0.0;
	float nextWeight = index < 2 ? U_POST.ofs[index + 3].z : 0.0;

	return mix(weight, nextWeight, position - float(index));
}

vec3 SampleColor(vec2 uv)
{
	return clamp(texture(s0, uv).rgb, 0.0, 50.0);
}

void main()
{
	vec2 spacing = (U_POST.ofs[3].xy - U_POST.ofs[2].xy) * U_POST.gSize.xy;
	float spacingLength = spacing.x + spacing.y;
	vec2 texelStep = spacing / spacingLength / U_POST.gSize.xy;
	float strength = U_POST.ofs[2].z + (U_POST.ofs[3].z + U_POST.ofs[4].z) * 2.0;
	float minWeight = strength * 0.001;
	float extent = U_POST.ofs[4].z > minWeight ? 3.0 : U_POST.ofs[3].z > minWeight ? 2.0 : 1.0;
	int radius = int(ceil(spacingLength * extent)) - 1;
	vec2 uv = (inUV - 0.5) * (1.0 + U_POST.gSize.zw) + 0.5;
	float weightSum = GetWeight(0.0);
	vec3 color = SampleColor(uv) * weightSum;

	for (int i = 1; i <= radius; ++i)
	{
		vec2 offset = texelStep * float(i);
		float weight = GetWeight(float(i) / spacingLength);

		color += (SampleColor(uv + offset) + SampleColor(uv - offset)) * weight;
		weightSum += weight * 2.0;
	}

	outColor = vec4(color * (strength / max(weightSum, 0.000001)), 1.0);
}
