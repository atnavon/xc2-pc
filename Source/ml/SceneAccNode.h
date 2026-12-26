#pragma once

#include "ml.h"

MM_NAMESPACE(ml)

class SceneAccNode : public mm::NoCopy
{
public:
	explicit SceneAccNode(ml::SceneObjModel* InSceneObjModel);
	uint32 GetNodeCount() const;
	const mm::Mat44& GetNodeMatrix(uint32 InNodeIndex);
	mm::Mat44* GetNodeMatrixPtr(uint32 InNodeIndex);
	const char* GetNodeBoneName(uint32 InNodeIndex);
	uint32 GetNodeIndex(const char* InBoneName);

private:
	ml::DrMdoCtlObj* Model = nullptr;
};

MM_NAMESPACE_END()
