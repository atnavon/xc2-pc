#include "DynamicsUpdater.h"

#include "ReferenceFrame.h"

#include "anm/Pose.h"

#include "skd/Dynamics.h"

fw::DynamicsUpdater::DynamicsUpdater()
{
}

fw::DynamicsUpdater::~DynamicsUpdater()
{
	Unbind();
}

void fw::DynamicsUpdater::IDynamicsUpdater_Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (not bEnable)
	{
		return;
	}

	Callback.TryInvoke();

	if (bReset)
	{
		Dynamics->Reset();

		bReset = false;
	}
	else if (bEnableMovement)
	{
		fw::Transform Transform = Frame->GetSyncedWorldTransform();
		fw::Transform PrevTransform;

		PrevTransform.Position = CachedTransform.Position + ParentMovementTransform.Position;
		PrevTransform.Rotation = mm::Quat::Mul(CachedTransform.Rotation, ParentMovementTransform.Rotation);

		Dynamics->NotifyMovement(InUpdateInfo.ElapsedGameTime, Transform.Position, Transform.Rotation, PrevTransform.Position, PrevTransform.Rotation);

		CachedTransform = Transform;
	}

	Dynamics->Update(InUpdateInfo.ElapsedGameTime * Speed);

	anm::Pose* Pose = Dynamics->GetPose();

	Pose->SyncLS();
	Pose->SyncMS();
}

void fw::DynamicsUpdater::Bind(skd::Dynamics* InDynamics, fw::ReferenceFrame* InFrame, const mm::Delegate<void()>& InCallback)
{
	Unbind();

	Dynamics = InDynamics;
	Dynamics->AddRef();

	Frame = InFrame;
	Callback = InCallback;

	CacheTransform();
}

void fw::DynamicsUpdater::Unbind()
{
	mm::SafeRelease(Dynamics);
	mm::SafeRelease(Frame);

	Callback = nullptr;
}

bool fw::DynamicsUpdater::IsBound() const
{
	return Dynamics and Frame;
}

void fw::DynamicsUpdater::CacheTransform()
{
	if (Frame)
	{
		CachedTransform = Frame->GetSyncedWorldTransform();
	}
}

void fw::DynamicsUpdater::SetParentMovement(const fw::Transform& InTransform)
{
	ParentMovementTransform = InTransform;
}

void fw::DynamicsUpdater::Reset()
{
	bReset = true;
}

void fw::DynamicsUpdater::SetEnable(bool bInEnable)
{
	bEnable = bInEnable;

	Dynamics->Reset();

	if (bEnableMovement)
	{
		CacheTransform();
	}
}

void fw::DynamicsUpdater::SetEnableMovement(bool bInEnable)
{
	if (bEnableMovement == bInEnable)
	{
		return;
	}

	bEnableMovement = bInEnable;

	if (bEnableMovement)
	{
		CacheTransform();
	}
}

void fw::DynamicsUpdater::SetSpeed(float InSpeed)
{
	Speed = InSpeed;
}

skd::Dynamics* fw::DynamicsUpdater::GetDynamics()
{
	return Dynamics;
}
