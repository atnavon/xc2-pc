#pragma once

#include "ml.h"

#include "DrMdoCtlNode.h"

MM_NAMESPACE(ml)

class DrMdoCtlAnim : public ml::DrMdoCtlNode
{
public:
	explicit DrMdoCtlAnim(uint8 InViewIndex);
	virtual ~DrMdoCtlAnim() override;
	void InitMaterialAnim(const ml::bin::DrMdoMaterialAnimData* InBinData);
	void UpdateMaterialAnimFirst(float InDeltaTime, ml::DrMdoEtcParamData* InEtcParamData);
	void UpdateMaterialAnimLast(float InDeltaTime, const mm::Bitmap32& InMaterialRenderBitmap, ml::DrMdoEtcParamData* InEtcParamData);
	void UpdateMaterialAnim(float InDeltaTime, const mm::Bitmap32& InMaterialRenderBitmap, ml::DrMdoEtcParamData* InEtcParamData);
	void EvalAnim(const ml::bin::DrMdoMaterialAnim* InBinAnim, float InDeltaTime, ml::DrMdoMaterial& InMaterial, float* InWorkValues, ml::DrMdoEtcParamData* InEtcParamData);
	void EvalAnimTimeOnly(const ml::bin::DrMdoMaterialAnim* InBinAnim, float InDeltaTime);
	float EvalHermite(const ml::bin::DrMdoMaterialAnimChannel* InBinChannel, float InTime) const;
};

MM_NAMESPACE_END()
