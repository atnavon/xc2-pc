#include "GfGimmickCamera.h"

#include "GfCameraUtil.h"
#include "GfGimmickCameraBinary.h"
#include "GfObjAcc.h"
#include "GfObjCommon.h"
#include "GfStaticResourceManager.h"

#include "fw/CameraManager.h"
#include "fw/CommonResource.h"
#include "fw/Framework.h"
#include "fw/Transform.h"

static mm::Vec3 AxisRotateLerp(const mm::Vec3& InStartPos, const mm::Vec3& InEndPos, float InAlpha)
{
	mm::Vec3 Pos = mm::Vec3::Lerp(InStartPos, InEndPos, InAlpha);
	float LengthXZ = mm::Math::Lerp(mm::Vec3::LengthXZ(InStartPos), mm::Vec3::LengthXZ(InEndPos), InAlpha);

	return (mm::Vec3::NormalizeXZ(Pos) * LengthXZ) + mm::Vec3(0.0f, Pos.Y, 0.0f);
}

GfGimmickCamera* GfGimmickCamera::Create(const char* InName)
{
	GfGimmickCamera* Camera = mm::New<GfGimmickCamera>(MM_TAG_ALLOC(fw::Mem_Proc));

	Camera->CoordType = GfGimmickCameraCoordType_World;

	Camera->SetReadFile(InName);

	return Camera;
}

GfGimmickCamera* GfGimmickCamera::Create(const char* InName, GfObjHandle InObjHandle)
{
	GfGimmickCamera* Camera = mm::New<GfGimmickCamera>(MM_TAG_ALLOC(fw::Mem_Proc));

	Camera->CoordType = GfGimmickCameraCoordType_Obj;
	Camera->RefObjHandle = InObjHandle;

	Camera->SetReadFile(InName);

	return Camera;
}

GfGimmickCamera* GfGimmickCamera::Create(const char* InName, const mm::Vec3& InPosition, float InRotation)
{
	GfGimmickCamera* Camera = mm::New<GfGimmickCamera>(MM_TAG_ALLOC(fw::Mem_Proc));

	Camera->CoordType = GfGimmickCameraCoordType_Local;
	Camera->RefPosition = InPosition;
	Camera->RefRotation = InRotation;

	Camera->SetReadFile(InName);

	return Camera;
}

GfGimmickCamera::GfGimmickCamera()
	: fw::Camera(fw::Mem_Proc)
{
	SetClip(0.4f, 80000.0f);

	mm::Mat44 InvViewMatrix = fw::CameraManager::Get().GetLayer(0).GetInvViewMatrix();

	CurPosition = mm::Mat44::GetTranslation(InvViewMatrix);
	CurRotation = mm::Quat::ToRollPitchYaw(mm::Quat::NormalVector(mm::Vec3::UnitZ, -mm::Mat44::GetForward(InvViewMatrix)));
	CurRotation.Z = 0.0f;

	CollisionQueryParams.Flags = fw::ColiQueryFlag_Grand | fw::ColiQueryFlag_GrandChar;
	CollisionQueryParams.Type = fw::ColiQueryType_ResultOne;
	CollisionQueryParams.MaterialFlags = ~fw::ColiMaterialFlag_Obstacle;
}

GfGimmickCamera::~GfGimmickCamera()
{
}

void GfGimmickCamera::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (BinCamera)
	{
		if (bAutoPlay)
		{
			Play();
		}

		BinCamera = nullptr;
	}

	if (bPlay)
	{
		UpdatePlay(InUpdateInfo);
	}

	UpdateLookAt();
}

void GfGimmickCamera::UpdatePlay(const fw::UpdateInfo& InUpdateInfo)
{
	if (bPause)
	{
		return;
	}

	GfGimmickCameraKeyFrame* StartKeyFrame;
	GfGimmickCameraKeyFrame* EndKeyFrame;

	if (KeyFrameTime >= KeyFrames[KeyFrameIndex].Time)
	{
		KeyFrameTime -= KeyFrames[KeyFrameIndex].Time;
		KeyFrameIndex++;

		if (KeyFrameIndex >= KeyFrames.GetSize())
		{
			bPlay = false;
			KeyFrameIndex = 0;
			KeyFrameTime = 0.0f;

			return;
		}

		StartKeyFrame = &KeyFrames[KeyFrameIndex];
		EndKeyFrame = &KeyFrames[mm::Math::Min(KeyFrameIndex + 1, KeyFrames.GetSize() - 1)];

		if (StartKeyFrame->SpeedType == GfGimmickCameraSpeedType_LinearNormalized)
		{
			if (Speed > 0.0f)
			{
				StartKeyFrame->Time = mm::Vec3::Distance(StartKeyFrame->Position, EndKeyFrame->Position) / Speed;
			}
		}
	}
	else
	{
		StartKeyFrame = &KeyFrames[KeyFrameIndex];
		EndKeyFrame = &KeyFrames[mm::Math::Min(KeyFrameIndex + 1, KeyFrames.GetSize() - 1)];
	}

	if (StartKeyFrame->BlendType == GfGimmickCameraBlendType_None)
	{
		CurPosition = StartKeyFrame->Position;
		CurRotation = StartKeyFrame->Rotation;
		CurFov = StartKeyFrame->Fov;
		Speed = 0.0f;
	}
	else if (StartKeyFrame->BlendType == GfGimmickCameraBlendType_Blend)
	{
		mm::Vec3 PrevPosition = CurPosition;
		float Alpha = KeyFrameTime / StartKeyFrame->Time;

		switch (StartKeyFrame->SpeedType)
		{
			case GfGimmickCameraSpeedType_SlowOut:
				Alpha = GfCameraUtil::SlowOut(Alpha);
				break;
			case GfGimmickCameraSpeedType_FastOut:
				Alpha = GfCameraUtil::FastOut(Alpha);
				break;
			case GfGimmickCameraSpeedType_FastInFastOut:
				Alpha = GfCameraUtil::FastInFastOut(Alpha);
				break;
			case GfGimmickCameraSpeedType_SlowInSlowOut:
				Alpha = GfCameraUtil::SlowInSlowOut(Alpha);
				break;
		}

		if (StartKeyFrame->bAxisRotate)
		{
			CurPosition = AxisRotateLerp(StartKeyFrame->Position, EndKeyFrame->Position, Alpha);

			mm::Vec3 StartVector = mm::Quat::Rotate(mm::Quat::RollPitchYaw(StartKeyFrame->Rotation), mm::Vec3::UnitZ);
			mm::Vec3 EndVector = mm::Quat::Rotate(mm::Quat::RollPitchYaw(EndKeyFrame->Rotation), mm::Vec3::UnitZ);
			mm::Vec3 Vector = AxisRotateLerp(StartVector, EndVector, Alpha);

			CurRotation = mm::Quat::ToRollPitchYaw(mm::Quat::NormalVector(mm::Vec3::UnitZ, Vector));
			CurRotation.Z = mm::Math::Lerp(StartKeyFrame->Rotation.Z, EndKeyFrame->Rotation.Z, Alpha);
		}
		else
		{
			CurPosition = mm::Vec3::Lerp(StartKeyFrame->Position, EndKeyFrame->Position, Alpha);
			CurRotation = mm::Vec3::Lerp(StartKeyFrame->Rotation, EndKeyFrame->Rotation, Alpha);
		}

		CurFov = mm::Math::Lerp(StartKeyFrame->Fov, EndKeyFrame->Fov, Alpha);

		Speed = mm::Vec3::Distance(PrevPosition, CurPosition) * mm::Math::RcpSafe(PrevDeltaFrame);
	}

	UpdateCoordType();

	float UpdateSpeed = 1.0f;

	if (bLayerSpeed)
	{
		UpdateSpeed = fw::Framework::Get().GetLayerSpeed(GfObjLayer_Game1);
	}

	KeyFrameTime += (InUpdateInfo.ElapsedGameTime * ml::FRAME_RATE) * UpdateSpeed;
	PrevDeltaFrame = ml::TimeToFrame(InUpdateInfo.ElapsedRealTime);
}

void GfGimmickCamera::UpdateCoordType()
{
	if (CoordType == GfGimmickCameraCoordType_Obj)
	{
		GfObjAcc ObjAcc(RefObjHandle);

		if (ObjAcc)
		{
			const fw::Transform& Transform = ObjAcc.GetWorldTransform();
			float Rotation = mm::Quat::ToYaw(Transform.Rotation);

			CurPosition = mm::Quat::Rotate(mm::Quat::Yaw(Rotation), CurPosition) + Transform.Position;
			CurRotation.Y += Rotation;

			if (bCollision)
			{
				GfCameraUtil::UpdateCollision(CollisionQueryParams, CurPosition, Transform.Position + mm::Vec3(0.0f, 0.5f, 0.0f), CurFov, NearClip);
			}
		}
	}
	else if (CoordType == GfGimmickCameraCoordType_Local)
	{
		CurPosition = mm::Quat::Rotate(mm::Quat::Yaw(RefRotation), CurPosition) + RefPosition;
		CurRotation.Y += RefRotation;
	}
}

void GfGimmickCamera::UpdateLookAt()
{
	mm::Vec3 At = CurPosition + mm::Quat::Rotate(mm::Quat::RollPitchYaw(mm::Vec3(CurRotation.X, CurRotation.Y, 0.0f)), mm::Vec3::UnitZ);

	SetFov(CurFov);
	SetLookAt(CurPosition, At, CurRotation.Z);
}

void GfGimmickCamera::SetReadFile(const char* InName)
{
	fw::CommonResource* Resource = GfStaticResourceManager::Search("/camera/params.gca");

	if (not Resource)
	{
		return;
	}

	const gf::bin::GfGimmickCameraArchive* BinArchive = mm::Cast<gf::bin::GfGimmickCameraArchive>(Resource->GetAssetData());
	uint32 Index = NO_INDEX;

	for (uint32 i = 0; i < BinArchive->Count; ++i)
	{
		const char* Name = mm::Mem::Offset<char>(BinArchive, BinArchive->NamesOffset + BinArchive->CameraInfos[i].NameOffset);

		if (mm::String::Equals(Name, InName))
		{
			Index = i;

			break;
		}
	}

	if (Index == NO_INDEX)
	{
		return;
	}

	BinCamera = mm::Mem::Offset<gf::bin::GfGimmickCamera>(BinArchive, BinArchive->ParamsOffset + BinArchive->CameraInfos[Index].ParamsOffset);

	KeyFrames.Clear();

	for (uint32 i = 0; i < BinCamera->KeyFrameCount; ++i)
	{
		const gf::bin::GfGimmickCameraKeyFrame* BinKeyFrame = &BinCamera->KeyFrames[i];
		GfGimmickCameraKeyFrame KeyFrame;

		KeyFrame.Position = BinKeyFrame->Position;
		KeyFrame.Rotation = BinKeyFrame->Rotation;
		KeyFrame.Fov = BinKeyFrame->Fov;
		KeyFrame.Time = BinKeyFrame->Time;
		KeyFrame.BlendType = GfGimmickCameraBlendType(BinKeyFrame->BlendType);
		KeyFrame.SpeedType = GfGimmickCameraSpeedType(BinKeyFrame->SpeedType);
		KeyFrame.bAxisRotate = BinKeyFrame->AxisRotate;

		AddKeyFrame(KeyFrame);
	}

	CurPosition = KeyFrames[0].Position;
	CurRotation = KeyFrames[0].Rotation;
	CurFov = KeyFrames[0].Fov;

	UpdateCoordType();
	UpdateLookAt();
}

void GfGimmickCamera::ClearKeyFrames()
{
	if (not bPlay)
	{
		KeyFrames.Clear();
	}
}

void GfGimmickCamera::AddKeyFrame(const GfGimmickCameraKeyFrame& InKeyFrame)
{
	if (not bPlay)
	{
		KeyFrames.Add(InKeyFrame);
	}
}

void GfGimmickCamera::Play()
{
	if (not bPlay and not KeyFrames.IsEmpty())
	{
		bPlay = true;
		bPlayStart = true;
		KeyFrameIndex = 0;
		KeyFrameTime = 0.0f;
		CurPosition = KeyFrames[0].Position;
		CurRotation = KeyFrames[0].Rotation;
		CurFov = KeyFrames[0].Fov;
	}
}

void GfGimmickCamera::SetNearClip(float InNear)
{
	NearClip = InNear;
}

void GfGimmickCamera::SetFarClip(float InFar)
{
	FarClip = InFar;
}

void GfGimmickCamera::SetPause(bool bInEnable)
{
	bPause = bInEnable;
}

void GfGimmickCamera::SetAutoPlay(bool bInEnable)
{
	bAutoPlay = bInEnable;
}

void GfGimmickCamera::SetCollision(bool bInEnable)
{
	bCollision = bInEnable;
}

bool GfGimmickCamera::IsLoaded() const
{
	return true;
}

bool GfGimmickCamera::IsPlayStart() const
{
	return bPlayStart;
}

bool GfGimmickCamera::IsPlayEnd() const
{
	return bPlayStart and not bPlay;
}
