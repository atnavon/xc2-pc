#pragma once

#include "fw.h"

#include "Transform.h"

#include "mm/IntrusiveList.h"
#include "mm/RefObj.h"

MM_NAMESPACE(fw)

enum ReferenceFrameFlag : uint8
{
	ReferenceFrameFlag_LocalTransformSync,
	ReferenceFrameFlag_WorldTransformSync,
	ReferenceFrameFlag_WorldMatrixSync,
	ReferenceFrameFlag_COUNT,
};

MM_ENUM_BITMAP(ReferenceFrameFlag, ReferenceFrameFlags);

class ReferenceFrame : public mm::RefObj
{
public:
	explicit ReferenceFrame(mm::MemHandle InMemHandle);
	virtual ~ReferenceFrame() override;
	fw::Transform& MakeLocalTransform();
	fw::Transform& MakeWorldTransform();
	void SetLocalTransform(const fw::Transform& InTransform);
	void SetLocalPosition(const mm::Vec3& InPosition);
	void SetLocalRotation(const mm::Quat& InRotation);
	void SetWorldTransform(const fw::Transform& InTransform);
	void SetWorldPosition(const mm::Vec3& InPosition);
	void SetWorldRotation(const mm::Quat& InRotation);
	void SetScale(const mm::Vec3& InScale);
	void AddChild(fw::ReferenceFrame* InFrame);
	void RemoveChild(fw::ReferenceFrame* InFrame);
	void UnlinkParent();
	void UnlinkChildren();
	void SyncLocalTransform();
	void SyncWorldTransform();
	void SyncWorldMatrix();
	const fw::Transform& GetSyncedLocalTransform();
	const fw::Transform& GetLocalTransform() const;
	const fw::Transform& GetSyncedWorldTransform();
	const fw::Transform& GetWorldTransform() const;
	const mm::Vec3& GetSyncedLocalPosition();
	const mm::Vec3& GetLocalPosition() const;
	const mm::Vec3& GetSyncedWorldPosition();
	const mm::Vec3& GetWorldPosition() const;
	const mm::Quat& GetSyncedLocalRotation();
	const mm::Quat& GetLocalRotation() const;
	const mm::Quat& GetSyncedWorldRotation();
	const mm::Quat& GetWorldRotation() const;
	const mm::Mat44& GetSyncedWorldMatrix();
	const mm::Mat44& GetWorldMatrix() const;
	const mm::Vec3& GetScale() const;
	fw::ReferenceFrame* GetParent() const;

private:
	MM_INTRUSIVE_LIST_OBJ(fw::ReferenceFrame);
	fw::ReferenceFrameFlags Flags;
	fw::ReferenceFrame* Parent = nullptr;
	mm::IntrusiveList<fw::ReferenceFrame> Children;
	fw::Transform LocalTransform;
	fw::Transform WorldTransform;
	mm::Vec3 Scale = mm::Vec3::One;
	mm::Mat44 WorldMatrix = mm::Mat44::Identity;
};

MM_NAMESPACE_END()
