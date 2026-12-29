#version 460

layout (binding = 0, std140) uniform _U_POST
{
	vec4 gParam;
	vec4 gCoordToUV;
	vec4 gViewUp;
	vec4 gScal;
} U_POST;

layout (binding = 0) uniform sampler2D gTSource;
layout (binding = 1) uniform sampler2D gTDepth;
layout (binding = 3) uniform sampler2D gTEtc;

layout (location = 0) in vec2 inUV;

layout (location = 0) out vec4 outShadow;

const float WEIGHTS[4] = float[](0.199471146, 0.176032662, 0.120985366, 0.0);
const float EXTENT = 3.0;
const float MAX_STEP = 2.0;
const int MATERIAL_TOON = 2;

float GetWeight(float position)
{
	int index = min(int(position), 2);

	return mix(WEIGHTS[index], WEIGHTS[index + 1], min(position - float(index), 1.0));
}

vec2 SampleShadow(vec2 uv, float depth, float weight)
{
	weight /= max(abs(depth - textureLod(gTDepth, uv, 0.0).x), 1.0);

	return vec2(textureLod(gTSource, uv, 0.0).x, 1.0) * weight;
}

void main()
{
	if ((int(textureLod(gTEtc, inUV, 0.0).w * 255.0 + 0.5) & 7) != MATERIAL_TOON)
	{
		discard;
	}

	vec2 axis = TAP_AXIS == 1 ? vec2(1.0, 0.0) : vec2(0.0, 1.0);
	vec2 texelSize = axis / vec2(textureSize(gTSource, 0));
	float spacing = max(dot(U_POST.gCoordToUV.xy, axis) / (texelSize.x + texelSize.y), 1.0);
	float tapStep = min(spacing, MAX_STEP);
	float depth = textureLod(gTDepth, inUV, 0.0).x;
	vec2 shadow = SampleShadow(inUV, depth, WEIGHTS[0]);

	for (float position = (1.0 + tapStep) * 0.5; position < spacing * EXTENT; position += tapStep)
	{
		float weight = GetWeight(position / spacing) * tapStep;

		shadow += SampleShadow(inUV + texelSize * position, depth, weight);
		shadow += SampleShadow(inUV - texelSize * position, depth, weight);
	}

	outShadow = vec4(shadow.x / shadow.y, 0.0, 0.0, 1.0);
}
