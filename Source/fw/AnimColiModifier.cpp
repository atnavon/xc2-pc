#include "AnimColiModifier.h"

#include "ColiObj.h"
#include "ModelObj.h"

#include "idcoli/ObjChar.h"

#include "ml/SceneAccNode.h"

fw::AnimColiModifier::AnimColiModifier()
{
}

fw::AnimColiModifier::~AnimColiModifier()
{
	Unbind();
}

void fw::AnimColiModifier::IAnimAfterModifier_Apply()
{
	if (not ModelObj or not ColiObj)
	{
		return;
	}

	ml::SceneAccNode NodeAcc(ModelObj->GetSceneObj());
	idcoli::ObjChar* IDObjChar = ColiObj->GetIDObjChar();

	for (uint32 i = 0; i < NodeIndices.GetSize(); ++i)
	{
		uint16 NodeIndex = NodeIndices[i];

		if (NodeIndex != NO_INDEX)
		{
			IDObjChar->SetBoneMatrix(i, NodeAcc.GetNodeMatrix(NodeIndex));
		}
	}
}

void fw::AnimColiModifier::Bind(fw::ModelObj* InModelObj, fw::ColiObj* InColiObj, mm::MemHandle InMemHandle)
{
	Unbind();

	if (InModelObj)
	{
		ModelObj = InModelObj;
		ModelObj->AddRef();
	}

	if (InColiObj)
	{
		ColiObj = InColiObj;
		ColiObj->AddRef();
	}

	if (not ModelObj or not ColiObj)
	{
		return;
	}

	ml::SceneAccNode NodeAcc(ModelObj->GetSceneObj());
	idcoli::ObjChar* IDObjChar = ColiObj->GetIDObjChar();
	uint32 BoneCount = IDObjChar->GetBoneCount();

	NodeIndices.Initialize(InMemHandle);
	NodeIndices.Resize(BoneCount);

	for (uint32 i = 0; i < BoneCount; ++i)
	{
		NodeIndices[i] = NodeAcc.GetNodeIndex(IDObjChar->GetBoneName(i));
	}
}

void fw::AnimColiModifier::Unbind()
{
	mm::SafeRelease(ModelObj);
	mm::SafeRelease(ColiObj);

	NodeIndices.Clear();
}

bool fw::AnimColiModifier::IsBound() const
{
	return ModelObj and ColiObj;
}
