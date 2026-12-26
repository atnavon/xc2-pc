#pragma once

#include "ml.h"

#include "DrMdoCtlSeam.h"
#include "DrMdoSeamResource.h"

#include "mm/Bitmap.h"
#include "mm/IntrusiveList.h"

MM_NAMESPACE(ml)

class DrMdoSeamEnvChunk : public ml::DrMdoSeamResource
{
public:
	explicit DrMdoSeamEnvChunk(uint16 InIndex);
	virtual ~DrMdoSeamEnvChunk();
	virtual void FinalizeResource(ml::DrMdoSeamReadMemManager& InReadMemManager) override;
	void Initialize(const ml::bin::DrMdoSeamEnvChunk* InBinChunk, ml::DrMdoCtlMatWork* InMatWork, void* InMatWorkBuffer, grlib::Buffer3* InModelUniformBlock);
	void Finalize();
	bool Update(bool bInUnload);
	ml::DrMdoCtlMatWork* GetMatWork();
	mm::Bitmap32& GetMaterialRenderBitmap();
	ml::DrMdoRenderFlags GetRenderFlags() const;
	const mm::Vec3& GetVolumePos() const;

private:
	MM_INTRUSIVE_LIST_OBJ(ml::DrMdoSeamEnvChunk);
	ml::DrMdoCtlMatWork* MatWork = nullptr;
	ml::DrMdoRenderFlags RenderFlags;
	const ml::bin::DrMdoSeamEnvChunk* BinChunk = nullptr;
	mm::Bitmap32 MaterialRenderBitmap;
	mm::Vec3 VolumePos = mm::Vec3::Zero;
	void* WorkBuffer = nullptr;
	void* MatWorkBuffer = nullptr;
};

MM_NAMESPACE_END()
