#include "CharaEffectPlayer.h"

#include "fw/EffectManager.h"
#include "fw/ModelObj.h"

#include "gf/GfComEffectCaster.h"
#include "gf/GfComModel.h"
#include "gf/GfComProperty.h"
#include "gf/GfMessage.h"
#include "gf/GfObj.h"
#include "gf/GfObjUtil.h"

#include "ml/DrMdoVolumeFadeData.h"
#include "ml/SceneAccModel.h"
#include "ml/SceneAccVolumeFade.h"

event::CharaEffectPlayer::CharaEffectPlayer()
{
}

event::CharaEffectPlayer::~CharaEffectPlayer()
{
}

void event::CharaEffectPlayer::Setup(GfObjHandle InGameObjHandle)
{
	GameObjHandle = InGameObjHandle;
}

void event::CharaEffectPlayer::Cleanup()
{
	if (GameObjHandle)
	{
		if (Flags.Test(event::CharaEffectPlayerFlag_AfterImage))
		{
			StopAfterImage();
		}

		if (Flags.Test(event::CharaEffectPlayerFlag_RimBloom))
		{
			StopRimBloom();
		}

		if (Flags.Test(event::CharaEffectPlayerFlag_VolumeFade1))
		{
			StopVolumeFade(1);
		}

		if (Flags.Test(event::CharaEffectPlayerFlag_VolumeFade0))
		{
			StopVolumeFade(0);
		}
	}

	GameObjHandle = GfObjHandle();
	Flags.Clear();
}

void event::CharaEffectPlayer::Update(float InDeltaTime)
{
	if (GfObjUtil::GetObj(GameObjHandle))
	{
		for (uint32 i = 0; i < VOLUME_FADE_LAYER_COUNT; ++i)
		{
			if (Flags.Test(event::CharaEffectPlayerFlag_VolumeFadeAnim0 + i))
			{
				UpdateVolumeFadeAnim(i, InDeltaTime);
			}
		}
	}
}

void event::CharaEffectPlayer::PlayVolumeFade(uint32 InLayerIndex, uint32 InId, const mm::Vec3& InScale, const mm::Vec3& InCenter, uint32 InMeshIndex, float InDistance, float InDirectivity, float InRatio)
{
	if (not GameObjHandle)
	{
		return;
	}

	if (Flags.Test(event::CharaEffectPlayerFlag_VolumeFade0 + InLayerIndex))
	{
		if (InId == VolumeFadeId[InLayerIndex]
			and InScale == VolumeFadeScale[InLayerIndex]
			and InCenter == VolumeFadeCenter[InLayerIndex]
			and InMeshIndex == VolumeFadeMeshIndex[InLayerIndex]
			and InDistance == VolumeFadeDistance[InLayerIndex]
			and InDirectivity == VolumeFadeDirectivity[InLayerIndex]
			and InRatio == VolumeFadeRatio[InLayerIndex])
		{
			return;
		}
	}

	ml::DrMdoVolumeFadeParams Params;

	if (not fw::EffectManager::Get().GetVolumeFadeParams(InId, Params))
	{
		return;
	}

	InDirectivity = mm::Math::Sat(InDirectivity);

	Params.Scale = InScale;
	Params.Center = InCenter;
	Params.Distance = InDistance;
	Params.Directivity = InDirectivity;

	if (GfComModel* ModelComponent = GfObjUtil::GetObj(GameObjHandle)->GetModelComponent())
	{
		ml::SceneAccVolumeFade VolumeFadeAcc(ModelComponent->GetModelObj()->GetSceneObj());

		if (InMeshIndex != NO_INDEX and InMeshIndex >= VolumeFadeAcc.GetMeshCount())
		{
			InMeshIndex = VolumeFadeAcc.GetMeshCount() - 1;
		}

		InRatio = mm::Math::Sat(InRatio);

		VolumeFadeAcc.SetParams(InMeshIndex, Params);
		VolumeFadeAcc.SetRatio(InMeshIndex, InRatio);
	}

	VolumeFadeId[InLayerIndex] = InId;
	VolumeFadeScale[InLayerIndex] = InScale;
	VolumeFadeCenter[InLayerIndex] = InCenter;
	VolumeFadeMeshIndex[InLayerIndex] = InMeshIndex;
	VolumeFadeDistance[InLayerIndex] = InDistance;
	VolumeFadeDirectivity[InLayerIndex] = InDirectivity;
	VolumeFadeRatio[InLayerIndex] = InRatio;

	Flags.Set(event::CharaEffectPlayerFlag_VolumeFade0 + InLayerIndex);
}

void event::CharaEffectPlayer::StopVolumeFade(uint32 InLayerIndex)
{
	if (not GameObjHandle)
	{
		return;
	}

	if (Flags.Test(event::CharaEffectPlayerFlag_VolumeFade0 + InLayerIndex))
	{
		if (GfObj* Obj = GfObjUtil::GetObj(GameObjHandle))
		{
			if (GfComModel* ModelComponent = Obj->GetModelComponent())
			{
				ml::SceneAccVolumeFade VolumeFadeAcc(ModelComponent->GetModelObj()->GetSceneObj());

				VolumeFadeAcc.SetRatio(VolumeFadeMeshIndex[InLayerIndex], 0.0f);
			}
		}

		Flags.Clear(event::CharaEffectPlayerFlag_VolumeFade0 + InLayerIndex);
	}

	VolumeFadeRatioAnim[InLayerIndex].Clear();

	Flags.Clear(event::CharaEffectPlayerFlag_VolumeFadeAnim0 + InLayerIndex);
}

void event::CharaEffectPlayer::PlayVolumeFadeAnim(uint32 InLayerIndex, float InRatio, float InDuration)
{
	if (not GameObjHandle)
	{
		return;
	}

	if (Flags.Test(event::CharaEffectPlayerFlag_VolumeFade0 + InLayerIndex))
	{
		VolumeFadeRatioAnim[InLayerIndex].Clear();
		VolumeFadeRatioAnim[InLayerIndex].Append(0.0f, VolumeFadeRatio[InLayerIndex], event::Curve_Linear);
		VolumeFadeRatioAnim[InLayerIndex].Append(InDuration, InRatio, event::Curve_Linear);

		Flags.Set(event::CharaEffectPlayerFlag_VolumeFadeAnim0 + InLayerIndex);
	}
}

void event::CharaEffectPlayer::UpdateVolumeFadeAnim(uint32 InLayerIndex, float InDeltaTime)
{
	VolumeFadeRatioAnim[InLayerIndex].Update(InDeltaTime);
	VolumeFadeRatio[InLayerIndex] = VolumeFadeRatioAnim[InLayerIndex].GetValue();

	if (VolumeFadeRatioAnim[InLayerIndex].IsEnd())
	{
		Flags.Clear(event::CharaEffectPlayerFlag_VolumeFadeAnim0 + InLayerIndex);
	}

	ml::DrMdoVolumeFadeParams Params;

	if (not fw::EffectManager::Get().GetVolumeFadeParams(VolumeFadeId[InLayerIndex], Params))
	{
		return;
	}

	Params.Scale = VolumeFadeScale[InLayerIndex];
	Params.Center = VolumeFadeCenter[InLayerIndex];
	Params.Distance = VolumeFadeDistance[InLayerIndex];
	Params.Directivity = VolumeFadeDirectivity[InLayerIndex];

	if (GfComModel* ModelComponent = GfObjUtil::GetObj(GameObjHandle)->GetModelComponent())
	{
		ml::SceneAccVolumeFade VolumeFadeAcc(ModelComponent->GetModelObj()->GetSceneObj());

		VolumeFadeAcc.SetParams(VolumeFadeMeshIndex[InLayerIndex], Params);
		VolumeFadeAcc.SetRatio(VolumeFadeMeshIndex[InLayerIndex], VolumeFadeRatio[InLayerIndex]);
	}
}

void event::CharaEffectPlayer::PlayRimBloom(uint32 InId)
{
	if (not GameObjHandle)
	{
		return;
	}

	if (Flags.Test(event::CharaEffectPlayerFlag_RimBloom))
	{
		if (RimBloomId == InId)
		{
			return;
		}
	}

	StopRimBloom();

	if (GfObj* Obj = GfObjUtil::GetObj(GameObjHandle))
	{
		GfComProperty* PropertyComponent = Obj->GetPropertyComponent();
		GfComEffectCaster* EffectCasterComponent = Obj->GetEffectCasterComponent();

		if (PropertyComponent and EffectCasterComponent)
		{
			GfMsgFxRimBloom RimBloomMsg;

			RimBloomMsg.Id = InId;
			RimBloomMsg.bOverride = true;
			RimBloomMsg.bStarted = false;

			EffectCasterComponent->ReceiveMessage(Obj, RimBloomMsg);
		}
	}

	RimBloomId = InId;

	Flags.Set(event::CharaEffectPlayerFlag_RimBloom);
}

void event::CharaEffectPlayer::StopRimBloom()
{
	if (not GameObjHandle)
	{
		return;
	}

	if (not Flags.Test(event::CharaEffectPlayerFlag_RimBloom))
	{
		return;
	}

	if (GfObj* Obj = GfObjUtil::GetObj(GameObjHandle))
	{
		GfComProperty* PropertyComponent = Obj->GetPropertyComponent();
		GfComEffectCaster* EffectCasterComponent = Obj->GetEffectCasterComponent();

		if (PropertyComponent and EffectCasterComponent)
		{
			GfMsgFxRimBloomEnd RimBloomEndMsg;

			EffectCasterComponent->ReceiveMessage(Obj, RimBloomEndMsg);
		}
	}

	RimBloomId = 0;

	Flags.Clear(event::CharaEffectPlayerFlag_RimBloom);
}

void event::CharaEffectPlayer::PlayAfterImage(uint32 InStartId, uint32 InEndId, float InCaptureFrame, float InExistFrame, float InFadeOutFrame)
{
	if (Flags.Test(event::CharaEffectPlayerFlag_AfterImage))
	{
		if (AfterImageStartId == InStartId
			and AfterImageEndId == InEndId
			and AfterImageCaptureFrame == InCaptureFrame
			and AfterImageExistFrame == InExistFrame
			and AfterImageFadeOutFrame == InFadeOutFrame)
		{
			return;
		}
	}

	if (not GameObjHandle)
	{
		return;
	}

	StopAfterImage();

	ml::DrMdoAfterImageParams Params;

	fw::EffectManager::Get().GetAfterImageParams(InStartId, InEndId, Params);

	Params.CaptureInterval = InCaptureFrame;
	Params.Duration = InExistFrame;
	Params.FadeOutStart = InFadeOutFrame;

	if (GfObj* Obj = GfObjUtil::GetObj(GameObjHandle))
	{
		if (GfComModel* ModelComponent = Obj->GetModelComponent())
		{
			ml::SceneAccModel ModelAcc(ModelComponent->GetModelObj()->GetSceneObj());

			ModelAcc.CreateAfterImage(Params);
		}
	}

	AfterImageStartId = InStartId;
	AfterImageEndId = InEndId;
	AfterImageCaptureFrame = InCaptureFrame;
	AfterImageExistFrame = InExistFrame;
	AfterImageFadeOutFrame = InFadeOutFrame;

	Flags.Set(event::CharaEffectPlayerFlag_AfterImage);
}

void event::CharaEffectPlayer::StopAfterImage()
{
	if (not GameObjHandle)
	{
		return;
	}

	if (not Flags.Test(event::CharaEffectPlayerFlag_AfterImage))
	{
		return;
	}

	if (GfObj* Obj = GfObjUtil::GetObj(GameObjHandle))
	{
		if (GfComModel* ModelComponent = Obj->GetModelComponent())
		{
			ml::SceneAccModel ModelAcc(ModelComponent->GetModelObj()->GetSceneObj());

			ModelAcc.RemoveAfterImage();
		}
	}

	Flags.Clear(event::CharaEffectPlayerFlag_AfterImage);
}
