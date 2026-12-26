#include "GfComModel.h"

#include "GfAssetManager.h"
#include "GfAssetResource.h"
#include "GfComTransform.h"
#include "GfManager.h"
#include "GfObj.h"
#include "GfObjUtil.h"

#include "anm/ExtraTrackBuffer.h"
#include "anm/Factory.h"
#include "anm/Pose.h"
#include "anm/Skeleton.h"
#include "anm/Transform.h"

#include "fw/AnimationManager.h"
#include "fw/ModelObj.h"
#include "fw/ReferenceFrame.h"

#include "ml/SceneAccEtcParams.h"

GfComModel::GfComModel()
{
}

GfComModel::~GfComModel()
{
}

void GfComModel::ChangeLayer(uint8 InPrevLayerIndex, uint8 InNewLayerIndex)
{
	if (InPrevLayerIndex == InNewLayerIndex)
	{
		return;
	}

	if (not ModelObj)
	{
		return;
	}

	if (fw::AnimationManager* AnimationManager = fw::AnimationManager::GetPtr())
	{
		if (ModelObj and Skeleton)
		{
			AnimationManager->RemovePoseModifier(GetLayerIndex(), &PoseModifier);
			AnimationManager->AddPoseModifier(InNewLayerIndex, &PoseModifier);

			if (VolumeFadeModifier.IsBound())
			{
				AnimationManager->RemoveAfterModifier(GetLayerIndex(), &VolumeFadeModifier);
				AnimationManager->AddAfterModifier(InNewLayerIndex, &VolumeFadeModifier);
			}
		}
	}

	ModelObj->ChangeLayer(InNewLayerIndex);
}

void GfComModel::Cleanup()
{
	for (GfComModelFrameInfo& BoneFrameInfo : BoneFrameInfos)
	{
		PoseModifier.UnbindBoneFrame(BoneFrameInfo.Frame);

		if (GfComTransform* TransformComponent = GetObj()->GetTransformComponent())
		{
			TransformComponent->GetFrame()->RemoveChild(BoneFrameInfo.Frame);
		}

		BoneFrameInfo.Frame->UnlinkParent();
		BoneFrameInfo.Frame->UnlinkChildren();
	}

	BoneFrameInfos.Finalize();

	if (PoseModifier.IsBound())
	{
		PoseModifier.Unbind();

		fw::AnimationManager::Get().RemovePoseModifier(GetLayerIndex(), &PoseModifier);
	}

	if (VolumeFadeModifier.IsBound())
	{
		VolumeFadeModifier.Unbind();

		fw::AnimationManager::Get().RemoveAfterModifier(GetLayerIndex(), &VolumeFadeModifier);
	}

	mm::SafeRelease(ExtraTrackBuffer);
	mm::SafeRelease(Pose);
	mm::SafeRelease(Skeleton);
	mm::SafeRelease(Frame);
	mm::SafeRelease(ModelObj);

	AssetHandle = GfAssetHandle();
}

void GfComModel::Setup(const GfComModelParams& InParams)
{
	if (not InParams.AssetHandle)
	{
		return;
	}

	AssetHandle = InParams.AssetHandle;
	Scale = InParams.Scale;

	if (GfAssetResource* ModelResource = GfAssetManager::GetResource(InParams.AssetHandle, InParams.ModelFileIndex))
	{
		fw::ModelObjParams Params;

		Params.Path = ModelResource->GetAssetPath();
		Params.Data = ModelResource->GetAssetData();
		Params.Scene = GfManager::GetScene();
		Params.LayerIndex = GetLayerIndex();
		Params.ViewIndex = InParams.ViewIndex;
		Params.bDefaultScale = InParams.bDefaultScale;
		Params.Scale = InParams.Scale;

		ModelObj = fw::ModelObj::Create(Params);

		if (GfComTransform* TransformComponent = GetObj()->GetTransformComponent())
		{
			Frame = TransformComponent->GetFrame();
			ModelObj->SetFrame(Frame);
		}

		if (InParams.bNoVolumeFadeControl)
		{
			ml::SceneAccEtcParams EtcParamsAcc(ModelObj->GetSceneObj());

			EtcParamsAcc.SetVolumeFadeControl(false);
		}
	}

	if (ModelObj and InParams.Skeleton)
	{
		Skeleton = InParams.Skeleton;
		Skeleton->AddRef();

		Pose = anm::Factory::CreatePose(Skeleton, GfMem_Program);
		Pose->SetReferencePose();
		Pose->SyncLS();
		Pose->SyncMS();

		ExtraTrackBuffer = anm::Factory::CreateExtraTrackBuffer(Skeleton, "EX_extraControl", GfMem_Program);

		PoseModifier.Bind(Pose, ModelObj, ExtraTrackBuffer, GfMem_Program);

		fw::AnimationManager::Get().AddPoseModifier(GetLayerIndex(), &PoseModifier);

		if (not InParams.bNoVolumeFadeControl)
		{
			VolumeFadeModifier.Bind(ModelObj);
			VolumeFadeModifier.SetCallback(mm::Delegate<bool()>(this, &GfComModel::CheckVolumeFadeControl));

			fw::AnimationManager::Get().AddAfterModifier(GetLayerIndex(), &VolumeFadeModifier);
		}
	}

	if (InParams.BoneFrameCapacity)
	{
		BoneFrameInfos.Initialize(GfMem_Program, InParams.BoneFrameCapacity);
		MountFrameInfos.Initialize(GfMem_Program, InParams.BoneFrameCapacity);
	}
}

bool GfComModel::CheckVolumeFadeControl()
{
	return GfObjUtil::TestFlag(GetObjHandle(), GfObjFlag_VolumeFadeControl);
}

void GfComModel::SetVolumeFadeRatio(uint32 InMeshIndex, float InRatio)
{
	VolumeFadeModifier.SetFadeRatio(InMeshIndex, InRatio);
}

void GfComModel::SetScale(float InScale)
{
	Scale = InScale;

	if (ModelObj)
	{
		ModelObj->SetScale(InScale);
	}
}

bool GfComModel::CalcBoneReferenceRotation(uint16 InBoneIndex, mm::Quat& OutRotation) const
{
	if (not Skeleton)
	{
		return false;
	}

	if (InBoneIndex >= Skeleton->GetBoneCount())
	{
		return false;
	}

	mm::Quat Rotation = Skeleton->GetBoneTransforms()[InBoneIndex].Rotation;
	uint16 ParentBoneIndex = Skeleton->GetParentBoneIndices()[InBoneIndex];

	while (ParentBoneIndex != NO_INDEX)
	{
		Rotation = mm::Quat::Mul(Rotation, Skeleton->GetBoneTransforms()[ParentBoneIndex].Rotation);
		ParentBoneIndex = Skeleton->GetParentBoneIndices()[ParentBoneIndex];
	}

	OutRotation = Rotation;

	return true;
}

fw::ReferenceFrame* GfComModel::CreateBoneFrame(uint16 InBoneIndex)
{
	fw::ReferenceFrame* BoneFrame = mm::New<fw::ReferenceFrame>(MM_TAG_ALLOC(GfMem_Program), GfMem_Program);

	PoseModifier.BindBoneFrame(InBoneIndex, BoneFrame);

	GfComTransform* TransformComponent = GetObj()->GetTransformComponent();

	TransformComponent->GetFrame()->AddChild(BoneFrame);
	TransformComponent->AddFrame(BoneFrame);

	return BoneFrame;
}

fw::ReferenceFrame* GfComModel::CreateMountFrame(uint16 InMountIndex)
{
	fw::ReferenceFrame* MountFrame = mm::New<fw::ReferenceFrame>(MM_TAG_ALLOC(GfMem_Program), GfMem_Program);

	GfComTransform* TransformComponent = GetObj()->GetTransformComponent();

	TransformComponent->AddAfterFrame(MountFrame);

	if (Skeleton)
	{
		const anm::Transform& MountTransform = Skeleton->GetMountTransforms()[InMountIndex];

		MountFrame->SetLocalTransform(fw::Transform(MountTransform.Position, MountTransform.Rotation));
	}

	return MountFrame;
}

void GfComModel::DestroyBoneFrame(fw::ReferenceFrame* InFrame)
{
	GfComTransform* TransformComponent = GetObj()->GetTransformComponent();

	TransformComponent->RemoveFrame(InFrame);

	PoseModifier.UnbindBoneFrame(InFrame);

	TransformComponent->GetFrame()->RemoveChild(InFrame);
}

void GfComModel::DestroyMountFrame(fw::ReferenceFrame* InFrame)
{
	GfComTransform* TransformComponent = GetObj()->GetTransformComponent();

	TransformComponent->RemoveAfterFrame(InFrame);
}

fw::ReferenceFrame* GfComModel::CreateBoneFrame(const char* InBoneName)
{
	if (not Skeleton)
	{
		return nullptr;
	}

	if (not InBoneName)
	{
		return nullptr;
	}

	uint16 BoneIndex = Skeleton->GetBoneIndex(InBoneName);

	if (BoneIndex != NO_INDEX)
	{
		if (GfComModelFrameInfo* BoneFrameInfo = FindBoneFrameInfo(BoneIndex))
		{
			BoneFrameInfo->RefCount++;

			return BoneFrameInfo->Frame;
		}

		fw::ReferenceFrame* BoneFrame = CreateBoneFrame(BoneIndex);

		GfComModelFrameInfo& FrameInfo = BoneFrameInfos.Add();

		FrameInfo.Frame <<= BoneFrame;
		FrameInfo.Index = BoneIndex;
		FrameInfo.RefCount = 1;

		return BoneFrame;
	}
	else
	{
		uint16 MountIndex = Skeleton->GetMountIndex(InBoneName);

		if (MountIndex != NO_INDEX)
		{
			uint16 MountBoneIndex = Skeleton->GetMountBoneIndices()[MountIndex];
			fw::ReferenceFrame* BoneFrame = nullptr;

			if (MountBoneIndex != NO_INDEX)
			{
				if (GfComModelFrameInfo* BoneFrameInfo = FindBoneFrameInfo(MountBoneIndex))
				{
					BoneFrame = BoneFrameInfo->Frame;

					BoneFrameInfo->RefCount++;
				}

				if (not BoneFrame)
				{
					BoneFrame = CreateBoneFrame(MountBoneIndex);

					GfComModelFrameInfo& BoneFrameInfo = BoneFrameInfos.Add();

					BoneFrameInfo.Frame <<= BoneFrame;
					BoneFrameInfo.Index = MountBoneIndex;
					BoneFrameInfo.RefCount = 1;
				}
			}

			fw::ReferenceFrame* MountFrame = nullptr;

			if (GfComModelFrameInfo* MountFrameInfo = FindMountFrameInfo(MountIndex))
			{
				MountFrame = MountFrameInfo->Frame;

				MountFrameInfo->RefCount++;
			}

			if (not MountFrame)
			{
				MountFrame = CreateMountFrame(MountIndex);

				GfComModelFrameInfo& MountFrameInfo = MountFrameInfos.Add();

				MountFrameInfo.Frame <<= MountFrame;
				MountFrameInfo.Index = MountIndex;
				MountFrameInfo.RefCount = 1;
			}

			if (BoneFrame)
			{
				BoneFrame->AddChild(MountFrame);
			}

			return MountFrame;
		}
	}

	return nullptr;
}

void GfComModel::DestroyBoneFrame(const char* InBoneName)
{
	if (not Skeleton)
	{
		return;
	}

	if (not InBoneName)
	{
		return;
	}

	uint16 BoneIndex = Skeleton->GetBoneIndex(InBoneName);

	if (BoneIndex != NO_INDEX)
	{
		if (GfComModelFrameInfo* BoneFrameInfo = FindBoneFrameInfo(BoneIndex))
		{
			BoneFrameInfo->RefCount--;

			if (BoneFrameInfo->RefCount == 0)
			{
				DestroyBoneFrame(BoneFrameInfo->Frame);

				BoneFrameInfos.RemoveWhere([BoneFrameInfo](const GfComModelFrameInfo& IterBoneFrameInfo)
				{
					return &IterBoneFrameInfo == BoneFrameInfo;
				});
			}
		}
	}
	else
	{
		uint16 MountIndex = Skeleton->GetMountIndex(InBoneName);

		if (MountIndex != NO_INDEX)
		{
			if (GfComModelFrameInfo* MountFrameInfo = FindMountFrameInfo(MountIndex))
			{
				uint16 MountBoneIndex = Skeleton->GetMountBoneIndices()[MountIndex];

				if (MountBoneIndex != NO_INDEX)
				{
					if (GfComModelFrameInfo* BoneFrameInfo = FindBoneFrameInfo(MountBoneIndex))
					{
						BoneFrameInfo->Frame->RemoveChild(MountFrameInfo->Frame);

						BoneFrameInfo->RefCount--;

						if (BoneFrameInfo->RefCount == 0)
						{
							DestroyBoneFrame(BoneFrameInfo->Frame);

							BoneFrameInfos.RemoveWhere([BoneFrameInfo](const GfComModelFrameInfo& IterBoneFrameInfo)
							{
								return &IterBoneFrameInfo == BoneFrameInfo;
							});
						}
					}
				}

				MountFrameInfo->RefCount--;

				if (MountFrameInfo->RefCount == 0)
				{
					DestroyMountFrame(MountFrameInfo->Frame);

					MountFrameInfos.RemoveWhere([MountFrameInfo](const GfComModelFrameInfo& IterBoneFrameInfo)
					{
						return &IterBoneFrameInfo == MountFrameInfo;
					});
				}
			}
		}
	}
}

fw::ReferenceFrame* GfComModel::GetBoneFrame(const char* InBoneName)
{
	if (not Skeleton)
	{
		return nullptr;
	}

	if (not InBoneName)
	{
		return nullptr;
	}

	uint16 BoneIndex = Skeleton->GetBoneIndex(InBoneName);

	if (BoneIndex != NO_INDEX)
	{
		if (const GfComModelFrameInfo* BoneFrameInfo = FindBoneFrameInfo(BoneIndex))
		{
			return BoneFrameInfo->Frame;
		}
	}
	else
	{
		uint16 MountIndex = Skeleton->GetMountIndex(InBoneName);

		if (MountIndex != NO_INDEX)
		{
			if (const GfComModelFrameInfo* MountFrameInfo = FindMountFrameInfo(MountIndex))
			{
				return MountFrameInfo->Frame;
			}
		}
	}

	return nullptr;
}

bool GfComModel::AddBoneFrame(const char* InBoneName, fw::ReferenceFrame* InFrame)
{
	fw::ReferenceFrame* BoneFrame = CreateBoneFrame(InBoneName);

	if (not BoneFrame)
	{
		return false;
	}

	BoneFrame->AddChild(InFrame);

	return true;
}

bool GfComModel::RemoveBoneFrame(const char* InBoneName, fw::ReferenceFrame* InFrame)
{
	fw::ReferenceFrame* BoneFrame = GetBoneFrame(InBoneName);

	if (not BoneFrame)
	{
		return false;
	}

	BoneFrame->RemoveChild(InFrame);

	DestroyBoneFrame(InBoneName);

	return true;
}

GfComModelFrameInfo* GfComModel::FindBoneFrameInfo(uint16 InBoneIndex)
{
	for (GfComModelFrameInfo& BoneFrameInfo : BoneFrameInfos)
	{
		if (BoneFrameInfo.Index == InBoneIndex)
		{
			return &BoneFrameInfo;
		}
	}

	return nullptr;
}

GfComModelFrameInfo* GfComModel::FindMountFrameInfo(uint16 InMountIndex)
{
	for (GfComModelFrameInfo& MountFrameInfo : MountFrameInfos)
	{
		if (MountFrameInfo.Index == InMountIndex)
		{
			return &MountFrameInfo;
		}
	}

	return nullptr;
}

fw::ModelObj* GfComModel::GetModelObj() const
{
	return ModelObj;
}

fw::ReferenceFrame* GfComModel::GetFrame() const
{
	return Frame;
}

anm::Skeleton* GfComModel::GetSkeleton() const
{
	return Skeleton;
}

anm::Pose* GfComModel::GetPose() const
{
	return Pose;
}

anm::ExtraTrackBuffer* GfComModel::GetExtraTrackBuffer() const
{
	return ExtraTrackBuffer;
}

float GfComModel::GetScale() const
{
	return Scale;
}

bool GfComModel::IsRender() const
{
	if (ModelObj)
	{
		return ModelObj->IsRender();
	}

	return false;
}
