#include "DrMdoAfterImage.h"

#include "DrManager.h"
#include "DrMdoCtlNom.h"
#include "DrMdoManager.h"
#include "DrMdoRimBloomData.h"

ml::DrMdoAfterImage::DrMdoAfterImage(ml::DrMdoCtlNom* InModel, const ml::DrMdoAfterImageParams& InParams)
{
	Model = InModel;
	CaptureInterval = InParams.CaptureInterval;
	Duration = InParams.Duration;
	FadeOutStartTime = InParams.FadeOutStart * InParams.Duration;
	RimBloomColorStart = InParams.RimBloomColorStart;
	RimBloomPowerStart = InParams.RimBloomPowerStart;
	RimBloomBlackRatioStart = InParams.RimBloomBlackRatioStart;
	RimBloomEmissiveStart = InParams.RimBloomEmissiveStart;
	RimBloomColorEnd = InParams.RimBloomColorEnd;
	RimBloomPowerEnd = InParams.RimBloomPowerEnd;
	RimBloomBlackRatioEnd = InParams.RimBloomBlackRatioEnd;
	RimBloomEmissiveEnd = InParams.RimBloomEmissiveEnd;
	CaptureCount = mm::Math::Ceil(Duration / CaptureInterval);

	ml::DrManager& DrawManager = ml::DrManager::Get();

	Captures = mm::NewN<ml::DrMdoAfterImageCapture>(MM_TAG_ALLOC(DrawManager.GetWorkMem()), CaptureCount);

	for (uint32 i = 0; i < CaptureCount; ++i)
	{
		ml::DrMdoAfterImageCapture& Capture = Captures[i];

		Capture.ElapsedTime = -1.0f;
		Capture.Model = mm::BaseCast<ml::DrMdoCtlNom>(DrawManager.GetModelManager().CreateModel(InModel->GetBinData(), InModel->GetStreamingFilePath(), InModel->GetViewIndex()));
		Capture.Model->SetAlpha(0.0f);
		Capture.Model->SetDisp(false);
		Capture.Model->SetName(mm::Str128::Format("%s after image", InModel->GetName()));
	}
}

ml::DrMdoAfterImage::~DrMdoAfterImage()
{
	Finalize();
}

void ml::DrMdoAfterImage::Finalize()
{
	if (not CaptureCount)
	{
		return;
	}

	for (uint32 i = 0; i < CaptureCount; ++i)
	{
		Captures[i].Model->Release();
	}

	mm::SafeDeleteN(ml::DrManager::Get().GetWorkMem(), Captures, CaptureCount);

	CaptureCount = 0;
}

void ml::DrMdoAfterImage::Update(float InDeltaTime)
{
	if (not CaptureCount)
	{
		return;
	}

	for (uint32 i = 0; i < CaptureCount; ++i)
	{
		ml::DrMdoAfterImageCapture& Capture = Captures[i];

		if (Capture.ElapsedTime < 0.0f)
		{
			continue;
		}

		Capture.ElapsedTime += InDeltaTime;

		if (Capture.ElapsedTime >= Duration)
		{
			Capture.ElapsedTime = -1.0f;
			Capture.Model->SetAlpha(0.0f);
			Capture.Model->SetDisp(false);
		}
		else
		{
			float Alpha = Model->GetAlpha();

			if (Capture.ElapsedTime > FadeOutStartTime)
			{
				Alpha *= mm::Math::InvAlpha(Capture.ElapsedTime, FadeOutStartTime, Duration);
			}

			Capture.Model->SetAlpha(Alpha);
			Capture.Model->SetDisp(Model->IsDisp());

			if (ml::DrMdoRimBloomData* RimBloomData = Capture.Model->GetRimBloomData())
			{
				float RimBloomAlpha = Capture.ElapsedTime / Duration;

				RimBloomData->SetColor(mm::Col3::LerpStable(RimBloomColorStart, RimBloomColorEnd, RimBloomAlpha), false);
				RimBloomData->SetEmissive(mm::Math::LerpStable(RimBloomEmissiveStart, RimBloomEmissiveEnd, RimBloomAlpha), false);
				RimBloomData->SetPower(mm::Math::LerpStable(RimBloomPowerStart, RimBloomPowerEnd, RimBloomAlpha), false);
				RimBloomData->SetBlackRatio(mm::Math::LerpStable(RimBloomBlackRatioStart, RimBloomBlackRatioEnd, RimBloomAlpha), false);
			}
		}
	}

	ElapsedTime += InDeltaTime;

	if (ElapsedTime >= CaptureInterval)
	{
		ElapsedTime = 0.0f;
		Capture();
	}
}

void ml::DrMdoAfterImage::Capture()
{
	ml::DrMdoAfterImageCapture& Capture = Captures[CaptureIndex];

	Capture.Model->Clone(Model);
	Capture.ElapsedTime = 0.0f;
	Capture.Model->SetDisp(false);

	CaptureIndex = (CaptureIndex + 1) % CaptureCount;

	if (ml::DrMdoRimBloomData* RimBloomData = Capture.Model->GetRimBloomData())
	{
		RimBloomData->SetColor(RimBloomColorStart, false);
		RimBloomData->SetEmissive(RimBloomEmissiveStart, false);
		RimBloomData->SetPower(RimBloomPowerStart, false);
		RimBloomData->SetBlackRatio(RimBloomBlackRatioStart, false);
	}
}

void ml::DrMdoAfterImage::Release()
{
	Flags.Set(ml::DrMdoAfterImageFlag_PendingReleaseEven + ml::DrDblNext);
}

bool ml::DrMdoAfterImage::IsRelease() const
{
	return Flags.Test(ml::DrMdoAfterImageFlag_PendingReleaseEven + ml::DrDblPauseNow);
}
