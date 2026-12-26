#include "CameraEvaPlayer.h"

#include "CameraBase.h"
#include "DepthOfFieldManager.h"
#include "EnvManager.h"
#include "RchaCamera.h"

#include "gf/GfBdat_EVT_nearfar.h"

event::CameraEvaPlayer::CameraEvaPlayer()
{
}

event::CameraEvaPlayer::~CameraEvaPlayer()
{
	Stop();
}

static void CalcTargetAndRoll(const mm::Vec3& InPosition, const mm::Mat44& InRotationMatrix, mm::Vec3& OutTarget, float& OutRoll)
{
	OutTarget = InPosition + mm::Mat44::TransformDir(InRotationMatrix, mm::Vec3(0.0f, 0.0f, -10.0f));

	float UpDownAngle = mm::Math::ASin(-InRotationMatrix.F.Y);

	if (UpDownAngle >= MM_HALF_PI)
	{
		OutRoll = mm::Math::ATan2(InRotationMatrix.S.Z, InRotationMatrix.S.X);
	}
	else if (UpDownAngle <= -MM_HALF_PI)
	{
		OutRoll = -mm::Math::ATan2(InRotationMatrix.S.Z, InRotationMatrix.S.X);
	}
	else
	{
		OutRoll = mm::Math::ATan2(InRotationMatrix.S.Y, InRotationMatrix.U.Y);
	}
}

void event::CameraEvaPlayer::Update(float InDeltaFrame)
{
	if (not Animation)
	{
		return;
	}

	float Frame = Animation->HoldFrame(mm::Math::Min(ElapsedFrame, Animation->GetFrameCount() - 1), event::RchaHoldFlag_Position);

	mm::Vec3 Position = Animation->GetPosition(Frame);

	Position += Offset;

	mm::Vec3 Target;
	float Roll;

	CalcTargetAndRoll(Position, Animation->GetRotationMatrix(Frame), Target, Roll);

	float Fov = Animation->GetFov(Frame);

	if (Camera->IsFocal())
	{
		Fov = event::CameraBase::FovToFocal(Fov);
	}

	uint32 NearFarId = Animation->GetNearFarId(Frame);

	bool bDepthOfField = Animation->IsEnableDepthOfField(Frame);
	float DepthOfFieldDistance = Animation->GetDepthOfFieldDistance(Frame);
	float DepthOfFieldRange = Animation->GetDepthOfFieldRange(Frame);
	float DepthOfFieldPixelRatio = Animation->GetDepthOfFieldPixelRatio(Frame);
	float DepthOfFieldAperture = Animation->GetDepthOfFieldAperture(Frame);
	float DepthOfFieldStrength = Animation->GetDepthOfFieldStrength(Frame);
	float DepthOfFieldBlend = Animation->GetDepthOfFieldBlend(Frame);
	int32 DepthOfFieldScaleLevel = Animation->GetDepthOfFieldScaleLevel(Frame);
	bool bDepthOfFieldHighQuality = Animation->IsDepthOfFieldHighQuality(Frame);

	bool bTime = Animation->IsEnableTime(Frame);
	float Time = Animation->GetTime(Frame);

	bool bWeather = Animation->IsEnableWeather(Frame);
	GfWeatherPreset WeatherPreset = (GfWeatherPreset)Animation->GetWeatherIndex(Frame);
	int32 WeatherFadeDuration = Animation->GetWeatherFadeDuration(Frame);

	Camera->SetPosition(Position);
	Camera->SetTarget(Target);
	Camera->SetRoll(Roll);
	Camera->SetFov(Fov);

	if (NearFarId and NearFarId != CurNearFarId)
	{
		Camera->SetNear(EVT_nearfar_near(NearFarId));
		Camera->SetFar(EVT_nearfar_far(NearFarId));
		CurNearFarId = NearFarId;
	}

	if (bDepthOfField)
	{
		event::DepthOfFieldManager::Get().Play(event::DepthOfFieldAxisType_Pos, DepthOfFieldDistance, DepthOfFieldRange, DepthOfFieldPixelRatio, DepthOfFieldAperture, DepthOfFieldStrength, DepthOfFieldBlend, DepthOfFieldScaleLevel, bDepthOfFieldHighQuality);
	}
	else
	{
		event::DepthOfFieldManager::Get().Stop();
	}

	if (bWeather and WeatherPreset != GfWeatherPreset_None)
	{
		event::EnvManager::Get().SetWeatherPreset(WeatherPreset, WeatherFadeDuration);
	}

	if (bTime)
	{
		event::EnvManager::Get().SetClock(Time);
	}

	ElapsedFrame += InDeltaFrame;

	if (ElapsedFrame >= Animation->GetFrameCount())
	{
		Stop();
	}
}

void event::CameraEvaPlayer::Play(event::CameraBase* InCamera, const void* InBinData, const mm::Vec3& InOffset)
{
	Stop();

	ElapsedFrame = 0.0f;
	Offset = InOffset;
	CurNearFarId = 0;
	Camera = InCamera;
	Animation = mm::New<event::RchaCamera>(MM_TAG_ALLOC(event::Mem_System));
	Animation->Initialize(InBinData);
}

void event::CameraEvaPlayer::Stop()
{
	if (Animation)
	{
		Animation->Finalize();

		mm::SafeDelete(event::Mem_System, Animation);
	}

	Camera = nullptr;
}
