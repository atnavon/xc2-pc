#include "SceneAccNode.h"

#include "DrMdoCtlObj.h"
#include "SceneObjModel.h"

ml::SceneAccNode::SceneAccNode(ml::SceneObjModel* InSceneObjModel)
{
	MM_ASSERT(InSceneObjModel);
	Model = InSceneObjModel->GetModel();
	MM_ASSERT(Model);
}

uint32 ml::SceneAccNode::GetNodeCount() const
{
	return Model->GetNodeCount();
}

const mm::Mat44& ml::SceneAccNode::GetNodeMatrix(uint32 InNodeIndex)
{
	return Model->GetNodeMatrix(InNodeIndex);
}

mm::Mat44* ml::SceneAccNode::GetNodeMatrixPtr(uint32 InNodeIndex)
{
	return Model->GetNodeMatrixPtr(InNodeIndex);
}

const char* ml::SceneAccNode::GetNodeBoneName(uint32 InNodeIndex)
{
	return Model->GetNodeBoneName(InNodeIndex);
}

uint32 ml::SceneAccNode::GetNodeIndex(const char* InBoneName)
{
	return Model->GetNodeIndex(InBoneName);
}
