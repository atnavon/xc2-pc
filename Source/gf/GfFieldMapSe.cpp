#include "GfFieldMapSe.h"

#include "GfBdat_FLD_actorSE.h"
#include "GfFieldSound.h"
#include "GfGameScene.h"
#include "GfMapManager.h"
#include "GfSoundManager.h"

#include "bdat/Sheet.h"

#include "fw/ModelObj.h"

#include "ml/SceneAccSeamEtcParts.h"

void GfFieldMapSe::Clear()
{
	DestroyMapSe();
}

void GfFieldMapSe::Update(const fw::UpdateInfo& InUpdateInfo)
{
	fw::ModelObj* ModelObj = GfMapManager::GetModelObj();

	if (not ModelObj)
	{
		return;
	}

	ml::SceneObjModel* SceneObj = ModelObj->GetSceneObj();

	if (not SceneObj)
	{
		return;
	}

	ml::SceneAccSeamEtcParts PartsAcc(SceneObj);

	for (GfFieldMapSePart* Part : This->Parts)
	{
		UpdatePartFindActivate(*Part, PartsAcc);
	}

	for (GfFieldMapSePart* Part : This->Parts)
	{
		UpdatePartActivate(*Part, PartsAcc);
	}
}

void GfFieldMapSe::Event_GameMapModel(GfObjHandle InObjHandle, bool bInCreate)
{
	if (bInCreate)
	{
		CreateMapSe();
	}
	else
	{
		DestroyMapSe();
	}
}

void GfFieldMapSe::CreateMapSe()
{
	DestroyMapSe();

	fw::ModelObj* ModelObj = GfMapManager::GetModelObj();

	if (not ModelObj)
	{
		return;
	}

	ml::SceneObjModel* SceneObj = ModelObj->GetSceneObj();

	if (not SceneObj)
	{
		return;
	}

	ml::SceneAccSeamEtcParts PartsAcc(SceneObj);

	This->PartCount = PartsAcc.GetPartCount();

	for (uint32 i = 0; i < This->PartCount; ++i)
	{
		ml::SceneAccSeamEtcPart PartAcc = PartsAcc.GetPart(i);

		for (uint32 j = FLD_actorSE->GetFirstRowId(); j <= FLD_actorSE->GetLastRowId(); ++j)
		{
			if (mm::String::Equals(PartAcc.GetName(), FLD_actorSE_LOD(j)))
			{
				GfFieldMapSePart* Part = mm::New<GfFieldMapSePart>(MM_TAG_ALLOC(GfMem_Program));

				Part->PartIndex = i;
				Part->InstanceCount = PartAcc.GetInstanceCount();
				Part->ActorId = j;

				This->Parts.Add(Part);
			}
		}
	}
}

void GfFieldMapSe::DestroyMapSe()
{
	for (GfFieldMapSePart* Part : This->Parts)
	{
		for (GfFieldMapSeObj* SeObj : Part->SeObjects)
		{
			DestroySeObj(SeObj);
		}

		mm::Delete(GfMem_Program, Part);
	}

	This->Parts.Clear();
	This->PartCount = 0;
}

void GfFieldMapSe::UpdatePartFindActivate(GfFieldMapSePart& InPart, ml::SceneAccSeamEtcParts& InPartsAcc)
{
	uint32 UpdateMax = 0;

	for (uint32 i = 0; i < InPart.InstanceCount; ++i)
	{
		uint32 InstanceIndex = InPart.InstanceIndexRoundRobin;

		if (not InPart.SeObjects.FindWhere([InstanceIndex](const GfFieldMapSeObj* IterSeObj)
		{
			return IterSeObj->InstanceIndex == InstanceIndex;
		}))
		{
			GfFieldMapSeCond SeCond = GetSeCond(InPart.PartIndex, InstanceIndex, InPartsAcc);
			float VolumeMaxDist = FLD_actorSE_min_volume_Dist(InPart.ActorId);

			if (SeCond.DistanceSqr < mm::Math::Sqr(VolumeMaxDist))
			{
				InPart.CondQueue.PushBack(SeCond);
			}

			UpdateMax++;
		}

		InPart.InstanceIndexRoundRobin = mm::Math::WrapExc(InstanceIndex + 1, 0, InPart.InstanceCount);

		if (UpdateMax > 5)
		{
			break;
		}
	}
}

void GfFieldMapSe::UpdatePartActivate(GfFieldMapSePart& InPart, ml::SceneAccSeamEtcParts& InPartsAcc)
{
	for (GfFieldMapSeObj* SeObj : InPart.SeObjects)
	{
		SeObj->Cond = GetSeCond(SeObj->PartIndex, SeObj->InstanceIndex, InPartsAcc);
	}

	InPart.SeObjects.Sort([](const GfFieldMapSeObj* SeObj1, const GfFieldMapSeObj* SeObj2)
	{
		return SeObj1->Cond.DistanceSqr < SeObj2->Cond.DistanceSqr;
	});

	while (not InPart.CondQueue.IsEmpty())
	{
		GfFieldMapSeCond Cond = InPart.CondQueue.PopBack();

		if (InPart.SeObjects.IsFull())
		{
			GfFieldMapSeObj* FarthestSeObj = *InPart.SeObjects.Back();

			if (Cond.DistanceSqr > FarthestSeObj->Cond.DistanceSqr)
			{
				continue;
			}

			DestroySeObj(FarthestSeObj);

			InPart.SeObjects.Remove(InPart.SeObjects.Back());
		}

		InPart.SeObjects.Add(CreateSeObj(Cond, InPart, InPartsAcc));
	}

	for (GfFieldMapSeObj* SeObj : InPart.SeObjects)
	{
		if (GfSoundManager::IsPlaying(SeObj->SoundHandle))
		{
			SeObj->Volume = GetVolume(SeObj);

			if (SeObj->Volume > 0.0f)
			{
				GfSoundManager::SetVolume(SeObj->SoundHandle, SeObj->Volume, 0.0f);
			}
		}
		else
		{
			SeObj->SoundHandle = GfSoundHandle();
		}
	}

	for (auto Iter = InPart.SeObjects.Iter(); Iter; ++Iter)
	{
		GfFieldMapSeObj* SeObj = *Iter;

		if (not SeObj->SoundHandle or SeObj->Volume <= 0.0f)
		{
			DestroySeObj(SeObj);

			Iter.RemoveCurrent();
		}
	}
}

GfFieldMapSeObj* GfFieldMapSe::CreateSeObj(const GfFieldMapSeCond& InCond, GfFieldMapSePart& InPart, ml::SceneAccSeamEtcParts& InPartsAcc)
{
	ml::SceneAccSeamEtcPart PartAcc = InPartsAcc.GetPart(InPart.PartIndex);
	GfFieldMapSeObj* SeObj = This->SeObjPool.Allocate();

	SeObj->PartIndex = InPart.PartIndex;
	SeObj->InstanceIndex = InCond.InstanceIndex;
	SeObj->Cond = InCond;
	SeObj->ActorId = InPart.ActorId;
	SeObj->Volume = GetVolume(SeObj);

	GfSoundSeParams SeParams;

	SeParams.SoundId = FLD_actorSE_seName(InPart.ActorId);
	SeParams.Type = GfSoundSeType_Field;

	if (FLD_actorSE_se_type(InPart.ActorId))
	{
		if (GfFieldSound::GetMapPack())
		{
			SeParams.Type = GfSoundSeType_Map;
		}
	}

	SeParams.bPosition = true;
	SeParams.Position = mm::Mat44::GetTranslation(PartAcc.GetMatrix(InCond.InstanceIndex));
	SeParams.Position.X += FLD_actorSE_offsetX(InPart.ActorId);
	SeParams.Position.Y += FLD_actorSE_offsetY(InPart.ActorId);
	SeParams.Position.Z += FLD_actorSE_offsetZ(InPart.ActorId);
	SeParams.Volume = SeObj->Volume;
	SeParams.Category = fw::SoundCategory_Field;

	SeObj->SoundHandle = GfSoundManager::PlaySe(SeParams);

	return SeObj;
}

void GfFieldMapSe::DestroySeObj(GfFieldMapSeObj* InSeObj)
{
	GfSoundManager::Stop(InSeObj->SoundHandle, 1.0f);

	This->SeObjPool.Free(InSeObj);
}

GfFieldMapSeCond GfFieldMapSe::GetSeCond(uint32 InPartIndex, uint32 InInstanceIndex, ml::SceneAccSeamEtcParts& InPartsAcc)
{
	ml::SceneAccSeamEtcPart InPartAcc = InPartsAcc.GetPart(InPartIndex);
	GfFieldMapSeCond Cond;

	Cond.DistanceSqr = 1000000.0f;

	if (InPartAcc.IsDisp(InInstanceIndex))
	{
		Cond.DistanceSqr = mm::Vec3::DistanceSqr(mm::Mat44::GetTranslation(InPartAcc.GetMatrix(InInstanceIndex)), GfGameScene::GetListeningPoint());
	}

	Cond.InstanceIndex = InInstanceIndex;

	return Cond;
}

float GfFieldMapSe::GetVolume(GfFieldMapSeObj* InSeObj)
{
	float VolumeMaxDist = FLD_actorSE_max_volume_Dist(InSeObj->ActorId);
	float VolumeMinDist = FLD_actorSE_min_volume_Dist(InSeObj->ActorId);
	float VolumeMax = FLD_actorSE_volumeMAX(InSeObj->ActorId) / 100.0f;
	float VolumeMin = FLD_actorSE_volumeMIN(InSeObj->ActorId) / 100.0f;
	float Distance = mm::Math::Sqrt(InSeObj->Cond.DistanceSqr);

	if (Distance <= VolumeMaxDist)
	{
		return VolumeMax;
	}

	if (Distance >= VolumeMinDist)
	{
		return VolumeMin;
	}

	return mm::Math::Sat(mm::Math::Lerp(VolumeMin, VolumeMax, 1.0f - ((Distance - VolumeMaxDist) / (VolumeMinDist - VolumeMaxDist))));
}

GfFieldMapSe::GfFieldMapSe()
{
}

GfFieldMapSe::~GfFieldMapSe()
{
}
