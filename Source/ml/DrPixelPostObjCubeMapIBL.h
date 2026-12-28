#pragma once

#include "ml.h"

#include "DrPixelPostObj.h"

MM_NAMESPACE(ml)

class DrPixelPostObjCubeMapIBL : public ml::DrPixelPostObj
{
public:
	explicit DrPixelPostObjCubeMapIBL(ml::DrManager* InDrawManager, ml::DrPixelManager* InPixelManager, ml::DrPixelPostManager* InPixelPostManager);
	~DrPixelPostObjCubeMapIBL();
	void Render();
	void UpdateUniformBlock(void* OutBuffer, const mm::Mat44* InSHMatrices, const mm::Mat44& InProxyMatrix, const mm::Vec3& InPosition) const;
	mm::Mat44 GetCubeFaceMatrix(grlib::CubeFace InFace) const;
	grlib::Texture* GetCubeTexture() const;
	grlib::Buffer2* GetUniformBlock() const;
	const mm::Mat44* GetSHMatrices() const;

private:
	static constexpr float BLEND_DURATION = 30.0f;

	uint8 DblNow = 0;
	grlib::Buffer2* UniformBlock = nullptr;
	grlib::ColorTarget* CubeTarget_Dbl[2] = {};
	mm::Mat44 SHMatrices_Dbl[2][3];
	mm::Vec3 PrevPosition = mm::Vec3::Zero;
	bool bClear = true;
	float BlendFrameCounter = 0.0f;
};

MM_NAMESPACE_END()
