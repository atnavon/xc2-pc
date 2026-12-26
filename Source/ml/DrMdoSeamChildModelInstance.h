#pragma once

#include "ml.h"

MM_NAMESPACE(ml)

class DrMdoSeamChildModelInstance : public mm::NoCopy
{
public:
	~DrMdoSeamChildModelInstance();
	void Initialize(const void* InBinBase, const ml::bin::DrMdoSeamChildModel* InBinModel, const ml::bin::DrMdoSeamChildModelInstance* InBinInstance, const DirectX::XMFLOAT4X4* InBinMatrix);
	void Finalize();
	void Update(const ml::DrMdoSeamReadManager& InReadManager, const char* InStreamingFileDirectory, bool bInDisp, float InSpeed);

private:
	const void* BinBase = nullptr;
	const ml::bin::DrMdoSeamChildModel* BinModel = nullptr;
	const ml::bin::DrMdoSeamChildModelInstance* BinInstance = nullptr;
	const DirectX::XMFLOAT4X4* BinMatrix = nullptr;
	ml::DrMdoCtlObj* ModelObj = nullptr;
	float ReleaseElapsed = 0.0f;
};

MM_NAMESPACE_END()
