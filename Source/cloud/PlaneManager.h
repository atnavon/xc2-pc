#pragma once

#include "cloud.h"

#include "grlib/Buffer2.h"

MM_NAMESPACE(cloud)

class PlaneManager : public mm::NoCopy
{
public:
	PlaneManager();
	~PlaneManager();
	void Update();
	void UpdateSide();
	void UpdateModelUniform(bool bInSide);
	void UpdateColorUniform(bool bInSide);
	void UpdateBlurUniform();
	void RenderFirst();
	void RenderLast();
	void RenderOcclusion(bool bInSide);
	void RenderBuffer(bool bInSide);
	void RenderBlur(bool bInSide);
	void RenderDepth(bool bInSide);
	void RenderOutput(bool bInSide);

private:
	bool bSkipAdjust = true;
	float CurFrequency[2] = { 1.0f, 1.0f };
	float CurRoughness[2] = { 1.0f, 1.0f };
	float CurLayerFrequency[2] = { 1.0f, 1.0f };
	float CurLayerRoughness[2] = { 1.0f, 1.0f };
	float HoleSize = 0.0f;
	float SideHeight = 0.0f;
	bool bSideInvert = false;
	mm::Mat44 SideRotationMatrix = mm::Mat44::Identity;
	mm::Vec3 ScrollPos[2] = { mm::Vec3::Zero, mm::Vec3::Zero };
	mm::Vec3 NoiseScrollPos[2] = { mm::Vec3::Zero, mm::Vec3::Zero };
	mm::Vec3 LayerScrollPos[2] = { mm::Vec3::Zero, mm::Vec3::Zero };
	mm::Vec3 LayerNoiseScrollPos[2] = { mm::Vec3::Zero, mm::Vec3::Zero };
	mm::Vec3 FarScrollPos[2] = { mm::Vec3::Zero, mm::Vec3::Zero };
	grlib::Buffer2 ModelUniformBlock[2];
	grlib::Buffer2 ColorUniformBlock[2];
	grlib::Buffer2 BlurUniformBlock[2];
};

MM_NAMESPACE_END()
