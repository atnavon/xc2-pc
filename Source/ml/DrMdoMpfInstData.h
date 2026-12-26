#pragma once

#include "ml.h"

MM_NAMESPACE(ml)

class DrMdoMpfInstData : public mm::NoCopy
{
public:
	DrMdoMpfInstData();
	~DrMdoMpfInstData();
	void Initialize(const ml::bin::DrMdoMpfData* InBinData);
	void UpdateRenderList(const ml::DrCalcViewManager& InViewManager, ml::DrMdoMpfRenderData* InRenderData, ml::DrMdoSeamMpfInstanceList* InInstanceList);
	void TraverseRenderTree(const ml::DrCalcViewManager& InViewManager, const ml::bin::DrMdoMpfRenderTreeNode* InBinNode, float InViewDistance);
	void AddRenderInstances(const ml::DrCalcViewManager& InViewManager, uint32 InObjectIndex, const uint32* InInstanceIndices, uint32 InInstanceCount);

private:
	const ml::bin::DrMdoMpfObject* BinObjects = nullptr;
	ml::DrMdoMpfRenderData* RenderData = nullptr;
	ml::DrMdoSeamMpfInstanceList* InstanceList = nullptr;
	float DistanceScale = 1.0f;
};

MM_NAMESPACE_END()
