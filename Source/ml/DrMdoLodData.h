#pragma once

#include "ml.h"

MM_NAMESPACE(ml)

class DrMdoLodData : public mm::NoCopy
{
public:
	static void Reserve(mm::PackedBufferBuilder& InBuilder, const ml::bin::DrMdoModelData* InBinModelData);
	static ml::DrMdoLodData* Create(mm::PackedBufferBuilder& InBuilder, const ml::bin::DrMdoModelData* InBinModelData);
	void Update(ml::DrMdoLodUpdateParams& InUpdateParams);
	bool IsHighDetail() const;
	uint32 GetDispBitmap() const;
	const ml::DrMdoLodLevel& GetLevel(uint32 InIndex) const;

private:
	ml::DrMdoLodLevel* Levels = nullptr;
	ml::DrMdoLodGroup* Groups = nullptr;
	uint32 LevelCount = 0;
	uint32 GroupCount = 0;
	bool bReset = false;
	bool bHighDetail = false;
	uint32 DispBitmap = 0;
};

struct DrMdoLodUpdateParams
{
	bool bReset;
	float ScreenShare;
	mm::Vec3 CameraPos;
	mm::Mat44* WorldMatrix;
};

MM_NAMESPACE_END()
