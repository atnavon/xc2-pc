#include "VisibleObj.h"

#include "ModelManager.h"
#include "ReferenceFrame.h"

#include "ml/DrMdoQuery.h"
#include "ml/SceneAccOccQuery.h"

fw::VisibleObj* fw::VisibleObj::Create(const fw::VisibleObjParams& InParams)
{
	fw::VisibleObj* VisibleObj = mm::New<fw::VisibleObj>(MM_TAG_ALLOC(fw::Mem_Proc));

	VisibleObj->LayerIndex = InParams.LayerIndex;
	VisibleObj->Query = ml::SceneAccOccQuery::Create(0);

	fw::ModelManager::Get().AddVisibleObj(InParams.LayerIndex, VisibleObj);

	return VisibleObj;
}

fw::VisibleObj::VisibleObj()
	: mm::RefObj(fw::Mem_Proc)
{
}

fw::VisibleObj::~VisibleObj()
{
	fw::ModelManager::Get().RemoveVisibleObj(LayerIndex, this);

	mm::SafeRelease(Query);
}

void fw::VisibleObj::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (not Query)
	{
		return;
	}

	if (not Frame)
	{
		return;
	}

	ml::SceneAccOccQuery QueryAcc(Query);

	QueryAcc.SetParams(Frame->GetWorldPosition() + Offset, 10.0f);
}

void fw::VisibleObj::ChangeLayer(uint8 InLayerIndex)
{
	if (InLayerIndex == LayerIndex)
	{
		return;
	}

	fw::ModelManager::Get().RemoveVisibleObj(LayerIndex, this);

	LayerIndex = InLayerIndex;

	fw::ModelManager::Get().AddVisibleObj(LayerIndex, this);
}

void fw::VisibleObj::SetFrame(fw::ReferenceFrame* InFrame)
{
	Frame = InFrame;
}

bool fw::VisibleObj::IsRender() const
{
	if (not Query)
	{
		return false;
	}

	ml::SceneAccOccQuery QueryAcc(Query);

	return QueryAcc.IsRender();
}
