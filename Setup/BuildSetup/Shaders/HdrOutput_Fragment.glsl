#version 460

layout (binding = 0, std140) uniform _U_POST
{
	vec4 gParm;
} U_POST;

layout (binding = 0) uniform sampler2D s0;

layout (location = 0) in vec2 inUV;

layout (location = 0) out vec4 outColor;

const float DISPLAY_GAMMA = 2.2;

const mat3 BT709_TO_BT2020 = mat3(
	0.6274, 0.0691, 0.0164,
	0.3293, 0.9195, 0.0880,
	0.0433, 0.0114, 0.8956);

vec3 EncodePQ(vec3 color)
{
	const float m1 = 2610.0 / 16384.0;
	const float m2 = 2523.0 / 4096.0 * 128.0;
	const float c1 = 3424.0 / 4096.0;
	const float c2 = 2413.0 / 4096.0 * 32.0;
	const float c3 = 2392.0 / 4096.0 * 32.0;

	vec3 powered = pow(color, vec3(m1));

	return pow((c1 + c2 * powered) / (1.0 + c3 * powered), vec3(m2));
}

void main()
{
	vec3 color = min(pow(max(texture(s0, inUV).rgb, 0.0), vec3(DISPLAY_GAMMA)), U_POST.gParm.y);
	vec3 nits = BT709_TO_BT2020 * color * U_POST.gParm.x;

	outColor = vec4(EncodePQ(clamp(nits / 10000.0, 0.0, 1.0)), 1.0);
}
