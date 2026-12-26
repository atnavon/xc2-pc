#pragma once

#include "ml.h"

MM_NAMESPACE(ml)

class DrMdoSeamMpfInstanceList : public mm::NoCopy
{
public:
	DrMdoSeamMpfInstanceList();
	~DrMdoSeamMpfInstanceList();
	void InitializeEtc(ml::DrMdoSeamReadBuffer* InReadBuffer);
	void ReleaseReadBuffer(ml::DrMdoSeamReadMemManager& InReadMemManager);
	const ml::bin::DrMdoMpfRenderTreeNode* GetBinRenderTreeNode(uint32 InIndex);
	const ml::bin::DrMdoMpfInstance* GetBinInstance(uint32 InIndex);
	uint32 GetRenderTreeNodeChildIndex(const ml::bin::DrMdoMpfRenderTreeNode* InBinNode, uint32 InIndex);
	const uint32* GetRenderTreeNodeInstanceIndices(const ml::bin::DrMdoMpfRenderTreeNode* InBinNode);
	uint32 GetRenderTreeRootNodeCount() const;

private:
	const void* BinInstanceList = nullptr;
	uint32 InstanceCount = 0;
	const ml::bin::DrMdoMpfInstance* BinInstances = nullptr;
	const ml::bin::DrMdoMpfRenderTreeNode* BinRenderTreeNodes = nullptr;
	uint32 RenderTreeRootNodeCount = 0;
	ml::DrMdoSeamReadBuffer* ReadBufferObj = nullptr;
};

MM_NAMESPACE_END()
