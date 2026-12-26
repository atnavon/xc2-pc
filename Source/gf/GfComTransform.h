#pragma once

#include "gf.h"

#include "GfComponent.h"

#include "fw/Transform.h"
#include "fw/TransformUpdater.h"

MM_NAMESPACE(gf)

struct GfComTransformParams
{
	fw::Transform Transform;
	bool bChildFrame = false;
};

class GfComTransform : public GfComponent
{
public:
	MM_RTTI_CHILD(GfComTransform, GfComponent);

	GfComTransform();
	virtual ~GfComTransform() override;
	virtual void ChangeLayer(uint8 InPrevLayerIndex, uint8 InNewLayerIndex) override;
	virtual void Cleanup() override;
	void Setup(const GfComTransformParams& InParams);
	void SetPosition(const mm::Vec3& InPosition);
	void SetRotation(const mm::Quat& InRotation);
	void AddFrame(fw::ReferenceFrame* InFrame);
	void RemoveFrame(fw::ReferenceFrame* InFrame);
	void AddAfterFrame(fw::ReferenceFrame* InFrame);
	void RemoveAfterFrame(fw::ReferenceFrame* InFrame);
	void SyncFrame();
	const fw::Transform& GetTransform() const;
	const fw::Transform& GetSyncedTransform() const;
	const mm::Vec3& GetPosition() const;
	const mm::Quat& GetRotation() const;
	fw::ReferenceFrame* GetFrame();
	fw::ReferenceFrame* GetRootFrame();
	fw::ReferenceFrame* GetChildFrame();

private:
	mm::Ref<fw::ReferenceFrame> RootFrame;
	mm::Ref<fw::ReferenceFrame> ChildFrame;
	fw::TransformUpdater TransformUpdater;
};

MM_NAMESPACE_END()
