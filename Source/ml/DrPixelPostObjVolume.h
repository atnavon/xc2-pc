#pragma once

#include "ml.h"

#include "DrPixelPostObj.h"

MM_NAMESPACE(ml)

enum DrPixelPostObjVolumeFlag : uint8
{
	DrPixelPostObjVolumeFlag_ClearHistory,
	DrPixelPostObjVolumeFlag_COUNT,
};

MM_ENUM_BITMAP(DrPixelPostObjVolumeFlag, DrPixelPostObjVolumeFlags);

class DrPixelPostObjVolume : public ml::DrPixelPostObj
{
public:
	explicit DrPixelPostObjVolume(ml::DrManager* InDrawManager, ml::DrPixelManager* InPixelManager, ml::DrPixelPostManager* InPixelPostManager);
	~DrPixelPostObjVolume();
	void InitializeTargets(ml::DrViewResizeState InState);
	void Render();
	void RenderDownscale();
	void RenderDownscaleTemporal();
	void RenderVolume();
	void SetVolumePosition(const mm::Vec3& InPosition);
	grlib::Texture* GetVolumeTexture() const;

private:
	ml::DrPixelPostObjVolumeFlags Flags;
	grlib::ColorTarget* DownTarget_Dbl[2] = {};
	grlib::ColorTarget* VolumeTarget = nullptr;
	mm::Vec3 VolumePosition = mm::Vec3::Zero;
};

MM_NAMESPACE_END()
