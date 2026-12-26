#pragma once

#include "ml.h"

#include "mm/Bitmap.h"

MM_NAMESPACE(ml)

class DrMdoOcclusionData : public mm::NoCopy
{
public:
	~DrMdoOcclusionData();
	static void Reserve(mm::PackedBufferBuilder& InBuilder, const ml::bin::DrMdoModelData* InBinModelData);
	static ml::DrMdoOcclusionData* Create(mm::PackedBufferBuilder& InBuilder, const ml::bin::DrMdoModelData* InBinModelData);
	void Finalize();
	void SetVolumeMatrix(uint32 InIndex, const mm::Mat44& InMatrix);
	void SetVolumeOcclusionRatio(uint32 InIndex, float InRatio);
	uint32 GetVolumeCount() const;
	const ml::bin::DrMdoOcclusionVolume* GetBinVolume(uint32 InIndex) const;
	float GetVolumeOcclusionRatio(uint32 InIndex) const;
	const mm::Mat44* GetVolumeMatrices();
	mm::Bitmap32& GetActiveVolumeBitmap();
	grlib::BufferArray2* GetUniformBlockArray();
	ml::DrOccQueryObjGroup* GetQueryGroup();

private:
	const ml::bin::DrMdoOcclusionVolume* BinVolumes = nullptr;
	uint32 VolumeCount = 0;
	grlib::BufferArray2* UniformBlockArray = nullptr;
	mm::Bitmap32 ActiveVolumeBitmap;
	mm::Mat44* Matrices = nullptr;
	float* Ratios = nullptr;
	ml::DrOccQueryObjGroup* QueryGroup = nullptr;
};

MM_NAMESPACE_END()
