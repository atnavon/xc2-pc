#include "GfSmallComObjVolumeFade.h"

#include "GfDataObjAcc.h"
#include "GfGameParty.h"
#include "GfGameUtil.h"
#include "GfObjAcc.h"
#include "GfObjUtil.h"
#include "GfObjVolumeFade.h"
#include "GfReqSmallComManager.h"
#include "GfSmallComObjVolumeFadeOff.h"

#include "fw/EffectManager.h"

static uint32 GetVolumeFadeId(GfObjHandle InObjHandle, GfAttribute InAttribute)
{
	if (GfGameUtil::IsKagutsuchiEffect(InObjHandle))
	{
		return GfVolumeFadeId_Kagutsuchi;
	}
	else if (InAttribute != GfAttribute_None)
	{
		return GfVolumeFadeId_Attribute_Start + (InAttribute - GfAttribute_Fire);
	}

	return 0;
}

GfSmallComHandle GfSmallComObjVolumeFade::CreateBattleParts(GfObjHandle InObjHandle, float InDuration, float InRatio, uint32 InMeshIndex)
{
	if (not InObjHandle)
	{
		return GfSmallComHandle();
	}

	GfObjAcc ObjAcc(InObjHandle);
	GfObjType ObjType = ObjAcc.GetType();

	if (ObjType == GfObjType_Enemy)
	{
		if (ObjAcc.IsEnemyBlade())
		{
			return CreateParts(InObjHandle, InMeshIndex, GfObjVolumeFadeType_Battle, InDuration, InRatio);
		}
	}
	else if (ObjType == GfObjType_Blade)
	{
		if (ObjAcc.GetBladeId() == GfBladeId_Hanabuster)
		{
			return CreateParts(InObjHandle, InMeshIndex, GfObjVolumeFadeType_Battle, InDuration, InRatio);
		}
		else
		{
			InMeshIndex = 0;
		}
	}

	return CreatePartsWithSingle(InObjHandle, InMeshIndex, GfObjVolumeFadeType_Battle, InDuration, InRatio);
}

GfSmallComHandle GfSmallComObjVolumeFade::CreateParts(GfObjHandle InObjHandle, uint32 InMeshIndex, GfObjVolumeFadeType InType, float InDuration, float InRatio)
{
	uint32 EffectId = GetVolumeFadeId(InObjHandle, GfDataObjAcc(InObjHandle).GetAttribute());

	if (not EffectId)
	{
		return GfSmallComHandle();
	}

	GfSmallComObjVolumeFade* Command = mm::New<GfSmallComObjVolumeFade>(MM_TAG_ALLOC(GfMem_Program), InObjHandle, InMeshIndex, InType, EffectId, false, false, InDuration, InRatio);

	return GfReqSmallComManager::AddRequestParallel(Command);
}

GfSmallComHandle GfSmallComObjVolumeFade::CreatePartsWithSingle(GfObjHandle InObjHandle, uint32 InMeshIndex, GfObjVolumeFadeType InType, float InDuration, float InRatio)
{
	uint32 EffectId = GetVolumeFadeId(InObjHandle, GfDataObjAcc(InObjHandle).GetAttribute());

	if (not EffectId)
	{
		return GfSmallComHandle();
	}

	GfSmallComObjVolumeFade* Command = mm::New<GfSmallComObjVolumeFade>(MM_TAG_ALLOC(GfMem_Program), InObjHandle, InMeshIndex, InType, EffectId, false, true, InDuration, InRatio);

	return GfReqSmallComManager::AddRequestParallel(Command);
}

float GfSmallComObjVolumeFade::CreateDead(GfObjHandle InObjHandle, GfAttribute InAttribute)
{
	uint32 EffectId = GetVolumeFadeId(InObjHandle, InAttribute);

	if (not EffectId)
	{
		return 0.0f;
	}

	if (not GfObjUtil::GetVolumeFade(InObjHandle))
	{
		return 0.0f;
	}

	GfSmallComObjVolumeFade* Command = mm::New<GfSmallComObjVolumeFade>(MM_TAG_ALLOC(GfMem_Program), InObjHandle, NO_INDEX, GfObjVolumeFadeType_Normal, EffectId, true, false, 1.0f, 1.0f);

	GfReqSmallComManager::AddRequestParallel(Command);

	return Command->Duration;
}

GfSmallComObjVolumeFade::GfSmallComObjVolumeFade(GfObjHandle InObjHandle, uint32 InMeshIndex, GfObjVolumeFadeType InType, uint32 InEffectId, bool bInKeyFrame, bool bInSinglePart, float InDuration, float InRatio)
	: GfSmallCom(GfSmallComType_ObjVolumeFade)
{
	ObjHandle = InObjHandle;
	Duration = InDuration;
	StartRatio = -1.0f;
	EndRatio = InRatio;
	MeshIndex = InMeshIndex;
	FadeType = InType;
	EffectId = InEffectId;
	bSinglePart = bInSinglePart;

	if (bInKeyFrame)
	{
		if (const fw::EffectResVolumeFade* VolumeFadeEffectInfo = fw::EffectManager::Get().GetVolumeFadeEffectInfo(InEffectId))
		{
			uint32 KeyFrameCount = 0;

			for (uint32 i = 0; i < fw::VOLUME_FADE_KEY_FRAME_MAX; ++i)
			{
				if (VolumeFadeEffectInfo->KeyFrameTimes[fw::VOLUME_FADE_KEY_FRAME_MAX - i - 1] != 0.0f)
				{
					KeyFrameCount = fw::VOLUME_FADE_KEY_FRAME_MAX - i;

					break;
				}
			}

			for (uint32 i = 0; i < KeyFrameCount; ++i)
			{
				GfVolumeFadeKeyFrame& KeyFrame = KeyFrames.Add();

				KeyFrame.Time = VolumeFadeEffectInfo->KeyFrameTimes[i] / ml::FRAME_RATE;
				KeyFrame.Ratio = 1.0f - VolumeFadeEffectInfo->KeyFrameRatios[i];
			}
		}

		if (KeyFrames.GetSize() > 1)
		{
			Duration = KeyFrames[KeyFrames.GetSize() - 1].Time;
		}
	}

	if (GfGameUtil::IsKagutsuchiEffect(InObjHandle))
	{
		EffectId = GfVolumeFadeId_Kagutsuchi;
	}
	else if (GfObjUtil::GetType(InObjHandle) == GfObjType_DriverWeapon)
	{
		uint32 PartyIndex = GfGameParty::GetPartyIndex(InObjHandle);
		GfObjHandle BladeObjHandle = GfGameParty::GetHandleBlade(PartyIndex);

		if (GfGameUtil::IsKagutsuchiEffect(BladeObjHandle))
		{
			EffectId = GfVolumeFadeId_Kagutsuchi;
		}
	}
}

bool GfSmallComObjVolumeFade::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (not UpdateFade(InUpdateInfo))
	{
		return false;
	}

	GfSmallComObjVolumeFadeOff::Create(ObjHandle);

	return true;
}

GfObjHandle GfSmallComObjVolumeFade::GetObjHandle() const
{
	return ObjHandle;
}

bool GfSmallComObjVolumeFade::UpdateFade(const fw::UpdateInfo& InUpdateInfo)
{
	if (not GfObjUtil::IsValid(ObjHandle))
	{
		return true;
	}

	if (not GfObjUtil::IsUpdate(ObjHandle))
	{
		return false;
	}

	GfObjVolumeFade* ObjVolumeFade = GfObjUtil::GetVolumeFade(ObjHandle);

	if (not ObjVolumeFade)
	{
		return true;
	}

	GfObjUtil::SetFlag(ObjHandle, GfObjFlag_VolumeFadeControl, true);

	Elapsed = mm::Math::Min(Elapsed + InUpdateInfo.ElapsedGameTime, Duration);

	ObjVolumeFade->SetEffectId(EffectId);

	bool bEnd = false;

	if (KeyFrames.IsEmpty())
	{
		if (StartRatio < 0.0f)
		{
			StartRatio = ObjVolumeFade->GetFadeRatio(FadeType, MeshIndex);
		}

		if (Duration > MM_SMALL_FLOAT and mm::Math::Abs(EndRatio - StartRatio) > MM_SMALL_FLOAT)
		{
			ApplyPartsRatio(ObjVolumeFade, mm::Math::LerpStable(StartRatio, EndRatio, Elapsed / Duration));

			if (Elapsed >= Duration)
			{
				bEnd = true;
			}
		}
		else
		{
			ApplyPartsRatio(ObjVolumeFade, EndRatio);

			bEnd = true;
		}
	}
	else
	{
		float Ratio;

		bEnd = CalcKeyFrameRatio(Ratio, Elapsed);

		ApplyPartsRatio(ObjVolumeFade, Ratio);
	}

	return bEnd;
}

void GfSmallComObjVolumeFade::ApplyPartsRatio(GfObjVolumeFade* InObjVolumeFade, float InRatio)
{
	InObjVolumeFade->SetFadeRatio(FadeType, MeshIndex, InRatio);

	if (bSinglePart and MeshIndex != NO_INDEX)
	{
		for (uint32 i = 0; i < fw::VOLUME_FADE_MESH_MAX; ++i)
		{
			if (i != MeshIndex)
			{
				InObjVolumeFade->SetFadeRatio(FadeType, i, 0.0f);
			}
		}
	}
}

bool GfSmallComObjVolumeFade::CalcKeyFrameRatio(float& OutRatio, float InTime) const
{
	if (KeyFrames.IsEmpty())
	{
		return true;
	}

	const GfVolumeFadeKeyFrame& LastKeyFrame = KeyFrames[KeyFrames.GetSize() - 1];

	if (InTime >= LastKeyFrame.Time or KeyFrames.GetSize() == 1)
	{
		OutRatio = LastKeyFrame.Ratio;

		return true;
	}

	for (uint32 i = 0; i < KeyFrames.GetSize() - 1; ++i)
	{
		const GfVolumeFadeKeyFrame& KeyFrame0 = KeyFrames[i];
		const GfVolumeFadeKeyFrame& KeyFrame1 = KeyFrames[i + 1];

		if (InTime >= KeyFrame0.Time and InTime < KeyFrame1.Time)
		{
			OutRatio = mm::Math::Lerp(KeyFrame0.Ratio, KeyFrame1.Ratio, mm::Math::Alpha(InTime, KeyFrame0.Time, KeyFrame1.Time));

			return false;
		}
	}

	OutRatio = KeyFrames[0].Ratio;

	return false;
}
