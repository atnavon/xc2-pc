#include "GfComTransform.h"

#include "fw/ReferenceFrame.h"
#include "fw/TransformManager.h"

GfComTransform::GfComTransform()
{
}

GfComTransform::~GfComTransform()
{
}

void GfComTransform::ChangeLayer(uint8 InPrevLayerIndex, uint8 InNewLayerIndex)
{
	fw::TransformManager::Get().RemoveUpdater(GetLayerIndex(), &TransformUpdater);
	fw::TransformManager::Get().AddUpdater(InNewLayerIndex, &TransformUpdater);
}

void GfComTransform::Cleanup()
{
	if (ChildFrame)
	{
		ChildFrame->UnlinkParent();
		ChildFrame->UnlinkChildren();
	}

	RootFrame->UnlinkParent();
	RootFrame->UnlinkChildren();

	fw::TransformManager::Get().RemoveUpdater(GetLayerIndex(), &TransformUpdater);

	TransformUpdater.Finalize();
}

void GfComTransform::Setup(const GfComTransformParams& InParams)
{
	RootFrame <<= mm::New<fw::ReferenceFrame>(MM_TAG_ALLOC(GfMem_Program), GfMem_Program);
	RootFrame->SetWorldTransform(InParams.Transform);

	if (InParams.bChildFrame)
	{
		ChildFrame <<= mm::New<fw::ReferenceFrame>(MM_TAG_ALLOC(GfMem_Program), GfMem_Program);

		RootFrame->AddChild(ChildFrame);

		ChildFrame->MakeLocalTransform();
		ChildFrame->SyncWorldTransform();
	}

	TransformUpdater.Initialize(GfMem_Program, InParams.bChildFrame ? 2 : 1);
	TransformUpdater.AddFrame(RootFrame);

	if (ChildFrame)
	{
		TransformUpdater.AddFrame(ChildFrame);
	}

	fw::TransformManager::Get().AddUpdater(GetLayerIndex(), &TransformUpdater);
}

void GfComTransform::SetPosition(const mm::Vec3& InPosition)
{
	RootFrame->SetWorldPosition(InPosition);
}

void GfComTransform::SetRotation(const mm::Quat& InRotation)
{
	RootFrame->SetWorldRotation(InRotation);
}

void GfComTransform::AddFrame(fw::ReferenceFrame* InFrame)
{
	TransformUpdater.AddFrame(InFrame);
}

void GfComTransform::RemoveFrame(fw::ReferenceFrame* InFrame)
{
	TransformUpdater.RemoveFrame(InFrame);
}

void GfComTransform::AddAfterFrame(fw::ReferenceFrame* InFrame)
{
	TransformUpdater.AddAfterFrame(InFrame);
}

void GfComTransform::RemoveAfterFrame(fw::ReferenceFrame* InFrame)
{
	TransformUpdater.RemoveAfterFrame(InFrame);
}

void GfComTransform::SyncFrame()
{
	if (RootFrame)
	{
		RootFrame->SyncLocalTransform();
	}

	if (ChildFrame)
	{
		ChildFrame->MakeLocalTransform();
		ChildFrame->SyncWorldTransform();
	}
}

const fw::Transform& GfComTransform::GetTransform() const
{
	return RootFrame->GetWorldTransform();
}

const fw::Transform& GfComTransform::GetSyncedTransform() const
{
	return RootFrame->GetSyncedWorldTransform();
}

const mm::Vec3& GfComTransform::GetPosition() const
{
	return RootFrame->GetWorldPosition();
}

const mm::Quat& GfComTransform::GetRotation() const
{
	return RootFrame->GetWorldRotation();
}

fw::ReferenceFrame* GfComTransform::GetFrame()
{
	if (ChildFrame)
	{
		return ChildFrame;
	}
	else
	{
		return RootFrame;
	}
}

fw::ReferenceFrame* GfComTransform::GetRootFrame()
{
	return RootFrame;
}

fw::ReferenceFrame* GfComTransform::GetChildFrame()
{
	return ChildFrame;
}
