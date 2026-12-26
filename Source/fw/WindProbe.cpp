#include "WindProbe.h"

#include "ReferenceFrame.h"
#include "WindManager.h"

#include "wnd/Probe.h"
#include "wnd/SphereShape.h"

fw::WindProbe::WindProbe(mm::MemHandle InMemHandle, uint32 InLocalWindHitCapacity, float InRadius, fw::ReferenceFrame* InFrame, bool bInGlobal)
	: mm::RefObj(InMemHandle)
{
	Frame = InFrame;
	Radius = InRadius;
	bGlobal = bInGlobal;

	wnd::SphereShape* Shape = mm::New<wnd::SphereShape>(MM_TAG_ALLOC(InMemHandle), InMemHandle, InRadius > 0.0f ? InRadius : 0.01f);

	wnd::Transform Transform;

	if (Frame)
	{
		Transform.Position = fw::Transform::TransformPos(Frame->GetWorldTransform(), mm::Vec3(0.0f, Radius, 0.0f));
		Transform.Rotation = Frame->GetWorldRotation();
	}
	else
	{
		Transform.Position = mm::Vec3::Zero;
		Transform.Rotation = mm::Quat::Identity;
	}

	wnd::ProbeParams ProbeParams;

	ProbeParams.Shape = Shape;
	ProbeParams.Transform = &Transform;
	ProbeParams.Filter = wnd::ObjectFilter_Dynamic;
	ProbeParams.LocalWindHitCapacity = InLocalWindHitCapacity;

	Probe <<= mm::New<wnd::Probe>(MM_TAG_ALLOC(fw::Mem_Proc), fw::Mem_Proc, ProbeParams, mm::ThreadRand::IntExc(wnd::WIND_CHANNEL_MAX));

	if (fw::WindManager* WindManager = fw::WindManager::GetPtr())
	{
		WindManager->AddProbe(this);
	}

	mm::SafeRelease(Shape);
}

fw::WindProbe::~WindProbe()
{
	if (fw::WindManager* WindManager = fw::WindManager::GetPtr())
	{
		WindManager->RemoveProbe(this);
	}
}

void fw::WindProbe::Update()
{
	if (Probe and Frame)
	{
		wnd::Transform Transform;

		Transform.Position = fw::Transform::TransformPos(Frame->GetWorldTransform(), mm::Vec3(0.0f, Radius, 0.0f));
		Transform.Rotation = Frame->GetWorldRotation();

		Probe->SetTransform(Transform);
	}
}

const mm::Vec3& fw::WindProbe::GetWindForce() const
{
	if (Probe)
	{
		return Probe->GetWindForce();
	}

	return mm::Vec3::Zero;
}

wnd::Probe* fw::WindProbe::GetProbe() const
{
	return Probe;
}

fw::ReferenceFrame* fw::WindProbe::GetFrame() const
{
	return Frame;
}

bool fw::WindProbe::IsGlobal() const
{
	return bGlobal;
}
