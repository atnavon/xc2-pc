#pragma once

#include "ml.h"

#include "DrMdoCtlMat.h"

MM_NAMESPACE(ml)

class DrMdoCtlNode : public ml::DrMdoCtlMat
{
public:
	explicit DrMdoCtlNode(uint8 InViewIndex);
	virtual ~DrMdoCtlNode() override;
	void ReserveNodeWork(mm::PackedBufferBuilder& InBuilder);
	void InitNodeWork(mm::PackedBufferBuilder& InBuilder);
	void UpdateNode();
	void UpdateCameraOverlap();
	void UpdateNodesUniformBlock();
	uint32 GetNodeCount() const;
	const mm::Mat44& GetNodeMatrix(uint32 InNodeIndex);
	mm::Mat44* GetNodeMatrixPtr(uint32 InNodeIndex);
	const char* GetNodeBoneName(uint32 InNodeIndex) const;
	int32 GetNodeIndex(const char* InBoneName) const;
};

MM_NAMESPACE_END()
