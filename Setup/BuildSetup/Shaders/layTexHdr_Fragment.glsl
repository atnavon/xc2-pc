#version 460

#if MENU_MASKOBJ_TYPE == 2
#define MASK_INPUT_COUNT 1
#else
#define MASK_INPUT_COUNT 0
#endif

#if MENU_SECTEX_TYPE == 2
#define SECOND_INPUT_COUNT 1
#else
#define SECOND_INPUT_COUNT 0
#endif

layout (binding = 0, std140) uniform _U_MENU
{
	vec4 gPosCalc[2];
	vec4 gUVCalc[2];
	vec4 gCalcCol;
	vec4 gAddCol;
	vec4 gEtcParm1;
	vec4 gEtcParm2;
} U_MENU;

layout (binding = 0) uniform sampler2D s0;

#if MENU_SECTEX_TYPE == 2
layout (binding = 3, std140) uniform _U_SETX
{
	vec4 gSecUVParams;
	vec4 gSecBlend;
} U_SETX;

layout (binding = 2) uniform sampler2D sect;

layout (location = MASK_INPUT_COUNT) in vec4 inSecondUV;
#endif

#if MENU_MASKOBJ_TYPE == 2
layout (binding = 3) uniform sampler2D mskt;

layout (location = 0) in vec4 inMaskUV;
#endif

layout (location = MASK_INPUT_COUNT + SECOND_INPUT_COUNT) in vec4 inUV;
layout (location = MASK_INPUT_COUNT + SECOND_INPUT_COUNT + 1) in vec4 inColor;

layout (location = 0) out vec4 outColor;

void main()
{
	vec4 color = texture(s0, inUV.xy);

#if MENU_SECTEX_TYPE == 2
	vec4 second = texture(sect, inSecondUV.xy);

	color.rgb = mix(second.rgb, color.rgb, second.a * U_SETX.gSecBlend.x);
#endif

	float alpha = color.a * inColor.a;

#if MENU_MASKOBJ_TYPE == 2
	alpha *= texture(mskt, inMaskUV.xy).r;
#endif

	outColor = vec4(max(color.rgb * inColor.rgb + U_MENU.gAddCol.rgb, 0.0), clamp(alpha, 0.0, 1.0));
}
