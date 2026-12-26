#pragma once

#include "ml.h"

MM_NAMESPACE(ml)

enum DrMdoLightFlag : uint8
{
	DrMdoLightFlag_Initialized,
	DrMdoLightFlag_Disp,
	DrMdoLightFlag_COUNT,
};

MM_ENUM_BITMAP(DrMdoLightFlag, DrMdoLightFlags);

class DrMdoLightData : public mm::NoCopy
{
public:
	DrMdoLightData();
	~DrMdoLightData();
	static void Reserve(mm::PackedBufferBuilder& InBuilder, const ml::bin::DrMdoModelData* InBinModelData);
	static ml::DrMdoLightData* Create(mm::PackedBufferBuilder& InBuilder, const ml::bin::DrMdoModelData* InBinModelData, const ml::bin::DrMdoCtlNomData* InBinControlData);
	void Initialize();
	void Finalize();
	void Update(const mm::Mat44* InNodeMatrices, const mm::Mat44& InWorldMatrix, ml::DrMdoEtcParamData* InEtcParamData, float InAlpha);
	void SetDisp(bool bInEnable);

private:
	const ml::bin::DrMdoCtlNomLightData* BinControlLightData = nullptr;
	const ml::bin::DrMdoLightData* BinLightData = nullptr;
	uint32 LightCount = 0;
	ml::DrMdoLightFlags Flags;
	ml::DrLightObj** LightObjs = nullptr;
};

MM_NAMESPACE_END()
