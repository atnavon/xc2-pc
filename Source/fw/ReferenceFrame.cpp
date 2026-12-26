#include "ReferenceFrame.h"

fw::ReferenceFrame::ReferenceFrame(mm::MemHandle InMemHandle)
	: mm::RefObj(InMemHandle)
{
	Flags.Set(fw::ReferenceFrameFlag_LocalTransformSync);
	Flags.Set(fw::ReferenceFrameFlag_WorldTransformSync);
	Flags.Set(fw::ReferenceFrameFlag_WorldMatrixSync);
}

fw::ReferenceFrame::~ReferenceFrame()
{
	MM_ASSERT(Children.IsEmpty());
}

fw::Transform& fw::ReferenceFrame::MakeLocalTransform()
{
	Flags.Clear(fw::ReferenceFrameFlag_WorldTransformSync);
	Flags.Clear(fw::ReferenceFrameFlag_WorldMatrixSync);
	Flags.Set(fw::ReferenceFrameFlag_LocalTransformSync);

	for (fw::ReferenceFrame* ChildFrame : Children)
	{
		ChildFrame->MakeLocalTransform();
	}

	return LocalTransform;
}

fw::Transform& fw::ReferenceFrame::MakeWorldTransform()
{
	Flags.Clear(fw::ReferenceFrameFlag_LocalTransformSync);
	Flags.Clear(fw::ReferenceFrameFlag_WorldMatrixSync);
	Flags.Set(fw::ReferenceFrameFlag_WorldTransformSync);

	for (fw::ReferenceFrame* ChildFrame : Children)
	{
		ChildFrame->MakeLocalTransform();
	}

	return WorldTransform;
}

void fw::ReferenceFrame::SetLocalTransform(const fw::Transform& InTransform)
{
	LocalTransform = InTransform;

	MakeLocalTransform();
}

void fw::ReferenceFrame::SetLocalPosition(const mm::Vec3& InPosition)
{
	LocalTransform.Position = InPosition;

	MakeLocalTransform();
}

void fw::ReferenceFrame::SetLocalRotation(const mm::Quat& InRotation)
{
	LocalTransform.Rotation = InRotation;

	MakeLocalTransform();
}

void fw::ReferenceFrame::SetWorldTransform(const fw::Transform& InTransform)
{
	WorldTransform = InTransform;

	MakeWorldTransform();
}

void fw::ReferenceFrame::SetWorldPosition(const mm::Vec3& InPosition)
{
	WorldTransform.Position = InPosition;

	MakeWorldTransform();
}

void fw::ReferenceFrame::SetWorldRotation(const mm::Quat& InRotation)
{
	WorldTransform.Rotation = InRotation;

	MakeWorldTransform();
}

void fw::ReferenceFrame::SetScale(const mm::Vec3& InScale)
{
	Scale = InScale;
}

void fw::ReferenceFrame::AddChild(fw::ReferenceFrame* InFrame)
{
	Children.Add(InFrame);

	InFrame->Parent = this;
}

void fw::ReferenceFrame::RemoveChild(fw::ReferenceFrame* InFrame)
{
	Children.Remove(InFrame);

	InFrame->Parent = nullptr;
}

void fw::ReferenceFrame::UnlinkParent()
{
	if (Parent)
	{
		Parent->Children.Remove(this);
		Parent = nullptr;
	}
}

void fw::ReferenceFrame::UnlinkChildren()
{
	const fw::Transform& SyncedWorldTransform = GetSyncedWorldTransform();

	for (fw::ReferenceFrame* ChildFrame : Children)
	{
		ChildFrame->SetLocalTransform(fw::Transform(SyncedWorldTransform.Position + ChildFrame->LocalTransform.Position, mm::Quat::Mul(SyncedWorldTransform.Rotation, ChildFrame->LocalTransform.Rotation)));
		ChildFrame->Parent = nullptr;
	}

	Children.Clear();
}

void fw::ReferenceFrame::SyncLocalTransform()
{
	if (Flags.Test(fw::ReferenceFrameFlag_LocalTransformSync))
	{
		return;
	}

	if (Parent)
	{
		LocalTransform = fw::Transform::Mul(fw::Transform::Invert(Parent->GetSyncedWorldTransform()), WorldTransform);
	}
	else
	{
		LocalTransform = WorldTransform;
	}

	Flags.Set(fw::ReferenceFrameFlag_LocalTransformSync);
}

void fw::ReferenceFrame::SyncWorldTransform()
{
	if (Flags.Test(fw::ReferenceFrameFlag_WorldTransformSync))
	{
		return;
	}

	if (Parent)
	{
		WorldTransform = fw::Transform::Mul(Parent->GetSyncedWorldTransform(), LocalTransform);
	}
	else
	{
		WorldTransform = LocalTransform;
	}

	Flags.Clear(fw::ReferenceFrameFlag_WorldMatrixSync);
	Flags.Set(fw::ReferenceFrameFlag_WorldTransformSync);
}

void fw::ReferenceFrame::SyncWorldMatrix()
{
	if (Flags.Test(fw::ReferenceFrameFlag_WorldMatrixSync))
	{
		return;
	}

	SyncWorldTransform();

	WorldMatrix = mm::Mat44::RotationTranslation(WorldTransform.Rotation, WorldTransform.Position);

	Flags.Set(fw::ReferenceFrameFlag_WorldMatrixSync);
}

const fw::Transform& fw::ReferenceFrame::GetSyncedLocalTransform()
{
	SyncLocalTransform();

	return LocalTransform;
}

const fw::Transform& fw::ReferenceFrame::GetLocalTransform() const
{
	return LocalTransform;
}

const fw::Transform& fw::ReferenceFrame::GetSyncedWorldTransform()
{
	SyncWorldTransform();

	return WorldTransform;
}

const fw::Transform& fw::ReferenceFrame::GetWorldTransform() const
{
	return WorldTransform;
}

const mm::Vec3& fw::ReferenceFrame::GetSyncedLocalPosition()
{
	return GetSyncedLocalTransform().Position;
}

const mm::Vec3& fw::ReferenceFrame::GetLocalPosition() const
{
	return GetLocalTransform().Position;
}

const mm::Vec3& fw::ReferenceFrame::GetSyncedWorldPosition()
{
	return GetSyncedWorldTransform().Position;
}

const mm::Vec3& fw::ReferenceFrame::GetWorldPosition() const
{
	return GetWorldTransform().Position;
}

const mm::Quat& fw::ReferenceFrame::GetSyncedLocalRotation()
{
	return GetSyncedLocalTransform().Rotation;
}

const mm::Quat& fw::ReferenceFrame::GetLocalRotation() const
{
	return GetLocalTransform().Rotation;
}

const mm::Quat& fw::ReferenceFrame::GetSyncedWorldRotation()
{
	return GetSyncedWorldTransform().Rotation;
}

const mm::Quat& fw::ReferenceFrame::GetWorldRotation() const
{
	return GetWorldTransform().Rotation;
}

const mm::Mat44& fw::ReferenceFrame::GetSyncedWorldMatrix()
{
	SyncWorldMatrix();

	return WorldMatrix;
}

const mm::Mat44& fw::ReferenceFrame::GetWorldMatrix() const
{
	return WorldMatrix;
}

const mm::Vec3& fw::ReferenceFrame::GetScale() const
{
	return Scale;
}

fw::ReferenceFrame* fw::ReferenceFrame::GetParent() const
{
	return Parent;
}
