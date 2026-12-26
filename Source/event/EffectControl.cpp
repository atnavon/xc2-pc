#include "EffectControl.h"

#include "AttachActor.h"
#include "EffectManager.h"

#include "fw/EffectManager.h"

event::EffectControl::EffectControl()
{
}

event::EffectControl::~EffectControl()
{
}

void event::EffectControl::Create(const char* InName, uint32 InViewIndex)
{
	Destroy();

	Name = InName;
	ViewIndex = InViewIndex;
	Speed = 0.0f;
	Skip = 0;
	Priority = 0;
	Position = mm::Vec3::Zero;
	Rotation = mm::Vec3::Zero;
	Scale = mm::Vec3::One;
	Color = mm::Col4::White;
	PendingAddEffectHandle = fw::EffectHandle();
	EffectHandles.Clear();
	CasterActor = nullptr;
	MountActor = nullptr;
	MountName.Clear();
	MountOffset = mm::Vec3::Zero;
	bMountBone = false;
	MountAttachType = event::AttachType_PosRot;
}

void event::EffectControl::Destroy()
{
	if (CasterActor)
	{
		for (fw::EffectHandle EffectHandle : EffectHandles)
		{
			CasterActor->SetEffectCaster(false, EffectHandle);
		}
	}

	if (MountActor)
	{
		for (fw::EffectHandle EffectHandle : EffectHandles)
		{
			MountActor->SetEffectMount(false, EffectHandle, "", mm::Vec3::Zero, false, event::AttachType_PosRot);
		}
	}

	CasterActor = nullptr;
	MountActor = nullptr;

	EffectHandles.Clear();
}

void event::EffectControl::Update()
{
	fw::EffectManager& EffectManager = fw::EffectManager::Get();

	for (auto Iter = EffectHandles.Iter(); Iter; ++Iter)
	{
		fw::EffectHandle EffectHandle = *Iter;

		if (EffectManager.IsAlive(EffectHandle))
		{
			break;
		}

		if (CasterActor)
		{
			CasterActor->SetEffectCaster(false, EffectHandle);
		}

		if (MountActor)
		{
			MountActor->SetEffectMount(false, EffectHandle, "", mm::Vec3::Zero, false, event::AttachType_PosRot);
		}

		Iter.RemoveCurrent();
	}

	if (PendingAddEffectHandle)
	{
		if (CasterActor)
		{
			CasterActor->SetEffectCaster(true, PendingAddEffectHandle);
		}

		if (MountActor)
		{
			MountActor->SetEffectMount(true, PendingAddEffectHandle, MountName, MountOffset, bMountBone, MountAttachType);
		}

		fw::EffectParams Params;

		Params.Matrix = mm::Mat44::YawPitchRollTranslation(Rotation, Position);
		Params.Scale = Scale.X;
		Params.Color = Color;
		Params.Speed = 1.0f;
		Params.Priority = Priority;

		EffectManager.SetViewIndex(PendingAddEffectHandle, ViewIndex);
		EffectManager.SetParams(PendingAddEffectHandle, Params);

		if (Skip != 0)
		{
			EffectManager.Skip(PendingAddEffectHandle, Skip);
		}
	}

	if (not EffectHandles.IsEmpty())
	{
		fw::EffectParams Params;

		Params.Matrix = mm::Mat44::YawPitchRollTranslation(Rotation, Position);
		Params.Scale = Scale.X;
		Params.Color = Color;
		Params.Speed = Speed;
		Params.Priority = Priority;

		for (fw::EffectHandle EffectHandle : EffectHandles)
		{
			EffectManager.SetParams(EffectHandle, Params);
		}
	}

	if (PendingAddEffectHandle)
	{
		EffectHandles.Add(PendingAddEffectHandle);

		PendingAddEffectHandle = fw::EffectHandle();
	}
}

void event::EffectControl::Generate()
{
	fw::EffectManager& EffectManager = fw::EffectManager::Get();
	fw::EffectPack* EffectPack = event::EffectManager::Get().GetEffectPack();

	PendingAddEffectHandle = EffectManager.Create(Name, EffectPack);

	EffectManager.SetCategory(PendingAddEffectHandle, fw::EffectCategory_Event);
}

void event::EffectControl::Kill()
{
	fw::EffectManager& EffectManager = fw::EffectManager::Get();

	if (CasterActor)
	{
		for (fw::EffectHandle EffectHandle : EffectHandles)
		{
			CasterActor->SetEffectCaster(false, EffectHandle);
		}
	}

	if (MountActor)
	{
		for (fw::EffectHandle EffectHandle : EffectHandles)
		{
			MountActor->SetEffectMount(false, EffectHandle, "", mm::Vec3::Zero, false, event::AttachType_PosRot);
		}
	}

	if (PendingAddEffectHandle)
	{
		EffectManager.Remove(PendingAddEffectHandle);

		PendingAddEffectHandle = fw::EffectHandle();
	}

	for (fw::EffectHandle EffectHandle : EffectHandles)
	{
		EffectManager.Remove(EffectHandle);
	}
}

void event::EffectControl::Dead()
{
	fw::EffectManager& EffectManager = fw::EffectManager::Get();

	if (PendingAddEffectHandle)
	{
		EffectManager.Dead(PendingAddEffectHandle);

		PendingAddEffectHandle = fw::EffectHandle();
	}

	for (fw::EffectHandle EffectHandle : EffectHandles)
	{
		EffectManager.Dead(EffectHandle);
	}
}

void event::EffectControl::SetCaster(event::AttachActor* InActor)
{
	if (CasterActor)
	{
		for (fw::EffectHandle EffectHandle : EffectHandles)
		{
			CasterActor->SetEffectCaster(false, EffectHandle);
		}
	}

	if (MountActor)
	{
		for (fw::EffectHandle EffectHandle : EffectHandles)
		{
			MountActor->SetEffectMount(false, EffectHandle, "", mm::Vec3::Zero, false, event::AttachType_PosRot);
		}
	}

	CasterActor = InActor;
	MountActor = nullptr;

	if (CasterActor)
	{
		for (fw::EffectHandle EffectHandle : EffectHandles)
		{
			CasterActor->SetEffectCaster(true, EffectHandle);
		}
	}
}

void event::EffectControl::SetMount(event::AttachActor* InActor, const char* InName, const mm::Vec3& InOffset, event::AttachType InAttachType)
{
	if (CasterActor)
	{
		for (fw::EffectHandle EffectHandle : EffectHandles)
		{
			CasterActor->SetEffectCaster(false, EffectHandle);
		}
	}

	if (MountActor)
	{
		for (fw::EffectHandle EffectHandle : EffectHandles)
		{
			MountActor->SetEffectMount(false, EffectHandle, "", mm::Vec3::Zero, false, event::AttachType_PosRot);
		}
	}

	CasterActor = nullptr;
	MountActor = InActor;
	MountName = InName;
	MountOffset = InOffset;
	MountAttachType = InAttachType;

	if (MountActor)
	{
		bMountBone = MountActor->HasBone(InName);

		for (fw::EffectHandle EffectHandle : EffectHandles)
		{
			MountActor->SetEffectMount(true, EffectHandle, MountName, MountOffset, bMountBone, MountAttachType);
		}
	}
	else
	{
		bMountBone = false;
	}
}

void event::EffectControl::SetPosition(const mm::Vec3& InPosition)
{
	Position = InPosition;
}

void event::EffectControl::SetRotation(const mm::Vec3& InRotation)
{
	Rotation = InRotation;
}

void event::EffectControl::SetScale(const mm::Vec3& InScale)
{
	Scale = InScale;
}

void event::EffectControl::SetColor(const mm::Col4& InColor)
{
	Color = InColor;
}

void event::EffectControl::SetSpeed(float InSpeed)
{
	Speed = InSpeed;
}

void event::EffectControl::SetSkip(uint32 InSkip)
{
	Skip = InSkip;
}

void event::EffectControl::SetPriority(uint32 InPriority)
{
	Priority = InPriority;
}

const char* event::EffectControl::GetName() const
{
	return Name;
}

const mm::Vec3& event::EffectControl::GetPosition() const
{
	return Position;
}

const mm::Vec3& event::EffectControl::GetRotation() const
{
	return Rotation;
}

const mm::Vec3& event::EffectControl::GetScale() const
{
	return Scale;
}

const mm::Col4& event::EffectControl::GetColor() const
{
	return Color;
}

bool event::EffectControl::IsPlay() const
{
	return not EffectHandles.IsEmpty();
}
