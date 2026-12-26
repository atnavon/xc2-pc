#include "SceneObjModel.h"

#include "DrManager.h"
#include "DrMdoCtlObj.h"
#include "DrMdoManager.h"
#include "Scene.h"
#include "SceneObjPool.h"
#include "SceneRenderer.h"

#include "mm/Path.h"

ml::SceneObjModel* ml::SceneObjModel::Create(ml::Scene* InScene, const void* InData, const char* InPath, uint8 InViewIndex)
{
	if (not InScene->GetObjPool().CanInsert(ml::SceneObjType_Model))
	{
		return nullptr;
	}

	ml::SceneObjModel* Model = mm::New<ml::SceneObjModel>(MM_TAG_ALLOC(InScene->GetMemHandle()), InScene, InData, InPath, InViewIndex);

	InScene->GetObjPool().Insert(Model);

	return Model;
}

ml::SceneObjModel::SceneObjModel(ml::Scene* InScene, const void* InData, const char* InPath, uint8 InViewIndex)
	: ml::SceneObj(InScene, ml::SceneObjType_Model)
{
	DrawManager = InScene->GetRenderer()->GetDrawManager();

	if (InPath)
	{
		StreamingFilePath = InPath;

		mm::Path::RemoveExtension(StreamingFilePath);

		StreamingFilePath.Append(".wismt");
	}

	ml::SceneObjModelRenderInfo& RenderInfo = RenderInfos.Next();

	RenderInfo.Transform.Clear();

	RenderInfos.SetCopyOnSwap(true);

	Flags.Set(ml::SceneObjModelFlag_Disp);
	Flags.Set(ml::SceneObjModelFlag_PendingDisp);
	Flags.Set(ml::SceneObjModelFlag_Clip);
	Flags.Set(ml::SceneObjModelFlag_Unpaused);

	Model = ml::DrManager::Get().GetModelManager().CreateModel(InData, StreamingFilePath, InViewIndex);

	if (InPath)
	{
		Model->SetName(mm::Path::GetFileNameWithoutExtension<128>(InPath));
	}

	if (Model->GetType() == ml::DrMdoCtlType_Seam)
	{
		Flags.Set(ml::SceneObjModelFlag_Map);
	}
}

ml::SceneObjModel::~SceneObjModel()
{
	if (Model)
	{
		Model->SetDisp(false);
		Model->Release();
	}
}

void ml::SceneObjModel::Update()
{
	ml::SceneObjModelRenderInfo& RenderInfo = RenderInfos.Current();

	if (IsDisp())
	{
		Model->SetDisp(true);
		Model->SetClip(IsClip());

		if (Flags.Test(ml::SceneObjModelFlag_Unpaused))
		{
			Model->SetSpeed(Speed);
		}
		else
		{
			Model->SetSpeed(0.0f);
		}
	}
	else
	{
		Model->SetDisp(false);
	}

	mm::Mat44 WorldMatrix = mm::Mat44::Scale(RenderInfo.Transform.GetMatrix(), RenderInfo.Transform.GetScale());

	Model->SetWorldMatrix(WorldMatrix);
}

void ml::SceneObjModel::Tail()
{
	Flags.Set(ml::SceneObjModelFlag_Disp, Flags.Test(ml::SceneObjModelFlag_PendingDisp));
}

void ml::SceneObjModel::SetMatrix(const mm::Mat44& InMatrix)
{
	ml::SceneObjModelRenderInfo& RenderInfo = RenderInfos.Next();

	RenderInfo.Transform.SetMatrix(InMatrix);
	RenderInfo.Transform.Update();
}

void ml::SceneObjModel::SetPosition(const mm::Vec3& InPosition)
{
	ml::SceneObjModelRenderInfo& RenderInfo = RenderInfos.Next();

	RenderInfo.Transform.SetTranslation(InPosition);
	RenderInfo.Transform.Update();
}

void ml::SceneObjModel::AddPosition(const mm::Vec3& InPosition)
{
	ml::SceneObjModelRenderInfo& RenderInfo = RenderInfos.Next();

	RenderInfo.Transform.AddTranslation(InPosition);
	RenderInfo.Transform.Update();
}

void ml::SceneObjModel::SetRotation(const mm::Vec3& InRotation)
{
	ml::SceneObjModelRenderInfo& RenderInfo = RenderInfos.Next();

	RenderInfo.Transform.SetRotation(InRotation);
	RenderInfo.Transform.Update();
}

void ml::SceneObjModel::AddRotation(const mm::Vec3& InRotation)
{
	ml::SceneObjModelRenderInfo& RenderInfo = RenderInfos.Next();

	RenderInfo.Transform.AddRotation(InRotation);
	RenderInfo.Transform.Update();
}

void ml::SceneObjModel::SetRotation(const mm::Quat& InRotation)
{
	ml::SceneObjModelRenderInfo& RenderInfo = RenderInfos.Next();

	RenderInfo.Transform.SetQuat(InRotation);
	RenderInfo.Transform.Update();
}

void ml::SceneObjModel::AddRotation(const mm::Quat& InRotation)
{
	ml::SceneObjModelRenderInfo& RenderInfo = RenderInfos.Next();

	RenderInfo.Transform.AddQuat(InRotation);
	RenderInfo.Transform.Update();
}

void ml::SceneObjModel::SetScale(const mm::Vec3& InScale)
{
	ml::SceneObjModelRenderInfo& RenderInfo = RenderInfos.Next();

	RenderInfo.Transform.SetScale(InScale);
	RenderInfo.Transform.Update();
}

void ml::SceneObjModel::AddScale(const mm::Vec3& InScale)
{
	ml::SceneObjModelRenderInfo& RenderInfo = RenderInfos.Next();

	RenderInfo.Transform.AddScale(InScale);
	RenderInfo.Transform.Update();
}

void ml::SceneObjModel::SetSpeed(float InSpeed)
{
	Speed = InSpeed;
}

void ml::SceneObjModel::SetDisp(bool bInEnable)
{
	Flags.Set(ml::SceneObjModelFlag_PendingDisp, bInEnable);
}

void ml::SceneObjModel::SetClip(bool bInEnable)
{
	Flags.Set(ml::SceneObjModelFlag_Clip, bInEnable);
}

void ml::SceneObjModel::SetAlpha(float InAlpha)
{
	Model->SetAlpha(InAlpha);
}

void ml::SceneObjModel::SetForceHighResTextures(bool bInEnable)
{
	Model->SetForceHighResTextures(bInEnable);
}

ml::DrMdoCtlObj* ml::SceneObjModel::GetModel()
{
	return Model;
}

const ml::SceneObjModelRenderInfo& ml::SceneObjModel::GetRenderInfo(bool bInNext) const
{
	if (bInNext)
	{
		return RenderInfos.Next();
	}
	else
	{
		return RenderInfos.Current();
	}
}

float ml::SceneObjModel::GetRadius() const
{
	return Model->GetBoundsRadius();
}

float ml::SceneObjModel::GetAlpha() const
{
	return Model->GetAlpha();
}

bool ml::SceneObjModel::IsDisp() const
{
	return Flags.Test(ml::SceneObjModelFlag_Disp);
}

bool ml::SceneObjModel::IsClip() const
{
	return Flags.Test(ml::SceneObjModelFlag_Clip);
}

bool ml::SceneObjModel::IsMap() const
{
	return Flags.Test(ml::SceneObjModelFlag_Map);
}

bool ml::SceneObjModel::IsRender() const
{
	return Model->IsGpuRender();
}
