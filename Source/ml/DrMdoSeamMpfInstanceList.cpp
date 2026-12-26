#include "DrMdoSeamMpfInstanceList.h"

#include "DrMdoMpfBinary.h"
#include "DrMdoSeamMpfBinary.h"
#include "DrMdoSeamReadMemManager.h"

ml::DrMdoSeamMpfInstanceList::DrMdoSeamMpfInstanceList()
{
}

ml::DrMdoSeamMpfInstanceList::~DrMdoSeamMpfInstanceList()
{
}

void ml::DrMdoSeamMpfInstanceList::InitializeEtc(ml::DrMdoSeamReadBuffer* InReadBuffer)
{
	ReadBufferObj = InReadBuffer;

	const ml::bin::DrMdoSeamMpfEtcInstanceListData* BinEtcInstanceList = mm::Cast<ml::bin::DrMdoSeamMpfEtcInstanceListData>(InReadBuffer->Buffer);

	BinInstanceList = BinEtcInstanceList;
	InstanceCount = BinEtcInstanceList->InstanceCount;
	BinInstances = mm::Mem::Offset<ml::bin::DrMdoMpfInstance>(BinEtcInstanceList, BinEtcInstanceList->InstancesOffset);

	BinRenderTreeNodes = mm::Mem::Offset<ml::bin::DrMdoMpfRenderTreeNode>(BinEtcInstanceList, BinEtcInstanceList->RenderTreeNodesOffset);
	RenderTreeRootNodeCount = BinEtcInstanceList->RenderTreeRootNodeCount;
}

void ml::DrMdoSeamMpfInstanceList::ReleaseReadBuffer(ml::DrMdoSeamReadMemManager& InReadMemManager)
{
	if (ReadBufferObj)
	{
		InReadMemManager.FreeBufferObj(ReadBufferObj);

		ReadBufferObj = nullptr;
	}
}

const ml::bin::DrMdoMpfRenderTreeNode* ml::DrMdoSeamMpfInstanceList::GetBinRenderTreeNode(uint32 InIndex)
{
	return &BinRenderTreeNodes[InIndex];
}

const ml::bin::DrMdoMpfInstance* ml::DrMdoSeamMpfInstanceList::GetBinInstance(uint32 InIndex)
{
	return &BinInstances[InIndex];
}

uint32 ml::DrMdoSeamMpfInstanceList::GetRenderTreeNodeChildIndex(const ml::bin::DrMdoMpfRenderTreeNode* InBinNode, uint32 InIndex)
{
	return *mm::Mem::Offset<uint16>(BinInstanceList, InBinNode->ChildNodeIndicesOffset, InIndex);
}

const uint32* ml::DrMdoSeamMpfInstanceList::GetRenderTreeNodeInstanceIndices(const ml::bin::DrMdoMpfRenderTreeNode* InBinNode)
{
	return mm::Mem::Offset<uint32>(BinInstanceList, InBinNode->InstanceIndicesOffset);
}

uint32 ml::DrMdoSeamMpfInstanceList::GetRenderTreeRootNodeCount() const
{
	return RenderTreeRootNodeCount;
}
