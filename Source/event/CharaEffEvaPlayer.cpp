#include "CharaEffEvaPlayer.h"

#include "CharaEffectPlayer.h"
#include "RchaCharaEff.h"
#include "SkipManager.h"

#include "gf/GfEventModel.h"
#include "gf/GfObjUtil.h"

event::CharaEffEvaPlayer::CharaEffEvaPlayer()
{
}

event::CharaEffEvaPlayer::~CharaEffEvaPlayer()
{
	Stop();
}

void event::CharaEffEvaPlayer::Update(float InDeltaFrame)
{
	if (not GameModel or not GfObjUtil::GetObj(GameModel->GetObjHandle()) or not Animation or not EffectPlayer)
	{
		return;
	}

	if (event::SkipManager::Get().IsSkip())
	{
		InDeltaFrame = 1.0f;
	}

	do
	{
		float Frame = mm::Math::Min(ElapsedFrame, Animation->GetFrameCount() - 1);

		uint32 VolumeFade = Animation->GetVolumeFade(Frame);
		uint32 VolumeFadeId = Animation->GetVolumeFadeId(Frame);
		mm::Vec3 VolumeFadeScale = Animation->GetVolumeFadeScale(Frame);
		mm::Vec3 VolumeFadeCenter = Animation->GetVolumeFadeCenter(Frame);
		float VolumeFadeDistance = Animation->GetVolumeFadeDistance(Frame);
		float VolumeFadeDirectivity = Animation->GetVolumeFadeDirectivity(Frame);
		uint32 VolumeFadeMeshIndex = Animation->GetVolumeFadeMeshIndex(Frame);
		float VolumeFadeRatio = Animation->GetVolumeFadeRatio(Frame);

		if (VolumeFade)
		{
			EffectPlayer->PlayVolumeFade(0, VolumeFadeId, VolumeFadeScale, VolumeFadeCenter, VolumeFadeMeshIndex, VolumeFadeDistance, VolumeFadeDirectivity, VolumeFadeRatio);
		}
		else
		{
			EffectPlayer->StopVolumeFade(0);
		}

		uint32 RimBloom = Animation->GetRimBloom(Frame);
		uint32 RimBloomId = Animation->GetRimBloomId(Frame);

		switch (RimBloom)
		{
			case 1:
				EffectPlayer->PlayRimBloom(RimBloomId);
				break;
			case 2:
				EffectPlayer->StopRimBloom();
				break;
		}

		uint32 AfterImage = Animation->GetAfterImage(Frame);
		uint32 AfterImageStartId = Animation->GetAfterImageStartId(Frame);
		uint32 AfterImageEndId = Animation->GetAfterImageEndId(Frame);
		float AfterImageCaptureFrame = Animation->GetAfterImageCaptureFrame(Frame);
		float AfterImageExistFrame = Animation->GetAfterImageExistFrame(Frame);
		float AfterImageFadeOutFrame = Animation->GetAfterImageFadeOutFrame(Frame);

		switch (AfterImage)
		{
			case 1:
				EffectPlayer->PlayAfterImage(AfterImageStartId, AfterImageEndId, AfterImageCaptureFrame, AfterImageExistFrame, AfterImageFadeOutFrame);
				break;
			case 2:
				EffectPlayer->StopAfterImage();
				break;
		}

		ElapsedFrame = mm::Math::Min(ElapsedFrame + mm::Math::Min(InDeltaFrame, 1.0f), Animation->GetFrameCount() - 1);

		InDeltaFrame = mm::Math::Max(InDeltaFrame - 1.0f, 0.0f);
	}
	while (InDeltaFrame > 0.0f);
}

void event::CharaEffEvaPlayer::Play(GfEventModel* InGameModel, event::CharaEffectPlayer* InEffectPlayer, const void* InBinData)
{
	Stop();

	ElapsedFrame = 0.0f;
	GameModel = InGameModel;
	EffectPlayer = InEffectPlayer;
	Animation = mm::New<event::RchaCharaEff>(MM_TAG_ALLOC(event::Mem_System));
	Animation->Initialize(InBinData);
}

void event::CharaEffEvaPlayer::Stop()
{
	if (Animation)
	{
		Animation->Finalize();

		mm::SafeDelete(event::Mem_System, Animation);
	}

	GameModel = nullptr;
	EffectPlayer = nullptr;
}
