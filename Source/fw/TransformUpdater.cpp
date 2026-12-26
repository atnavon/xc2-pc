#include "TransformUpdater.h"

#include "ReferenceFrame.h"

fw::TransformUpdater::TransformUpdater()
{
}

fw::TransformUpdater::~TransformUpdater()
{
}

void fw::TransformUpdater::Initialize(mm::MemHandle InMemHandle, uint32 InCapacity)
{
	Frames.Initialize(InMemHandle, InCapacity);
	AfterFrames.Initialize(InMemHandle, InCapacity);
}

void fw::TransformUpdater::Finalize()
{
	Frames.Finalize();
	AfterFrames.Finalize();
}

void fw::TransformUpdater::AddFrame(fw::ReferenceFrame* InFrame)
{
	Frames.Add(InFrame);
}

void fw::TransformUpdater::RemoveFrame(fw::ReferenceFrame* InFrame)
{
	Frames.Remove(InFrame);
}

void fw::TransformUpdater::AddAfterFrame(fw::ReferenceFrame* InFrame)
{
	AfterFrames.Add(InFrame);
}

void fw::TransformUpdater::RemoveAfterFrame(fw::ReferenceFrame* InFrame)
{
	AfterFrames.Remove(InFrame);
}

void fw::TransformUpdater::ResolveWorldTransform()
{
	for (fw::ReferenceFrame* Frame : Frames)
	{
		if (Frame->GetParent())
		{
			Frame->MakeLocalTransform();
		}

		Frame->SyncWorldMatrix();
	}

	for (fw::ReferenceFrame* Frame : AfterFrames)
	{
		if (Frame->GetParent())
		{
			Frame->MakeLocalTransform();
		}

		Frame->SyncWorldMatrix();
	}
}
