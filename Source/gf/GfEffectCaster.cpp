#include "GfEffectCaster.h"

#include "GfComEffectCaster.h"

#include "fw/EffectPointPack.h"
#include "fw/ReferenceFrame.h"

GfEffectCaster::GfEffectCaster(fw::EffectPointPack* InPointPack, uint8 InLayerIndex)
	: fw::EffectCaster(InPointPack, InLayerIndex)
{
}

GfEffectCaster::~GfEffectCaster()
{
}

void GfEffectCaster::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (Frame)
	{
		WorldMatrix = Frame->GetSyncedWorldMatrix();

		SetScale(1.0f);
		SetPointMatrix(WorldMatrix, "root", 0);

		if (PointPack)
		{
			for (uint32 i = 0; i < PointPack->GetCount(); ++i)
			{
				if (PointPack->IsDirty(i))
				{
					const char* PointName = PointPack->GetName(i);
					mm::Mat44 PointMatrix = mm::Mat44::Mul(PointPack->GetMatrix(i), WorldMatrix);

					SetPointMatrix(PointMatrix, PointName, i + 1);

					PointPack->SetDirty(i, false);
				}
			}
		}
	}
}

void GfEffectCaster::PostUpdate(const fw::UpdateInfo& InUpdateInfo)
{
	if (Component)
	{
		Component->Update(InUpdateInfo);
		Component->UpdateEventMounts();

		SetMotionTime(Component->GetAnimationTime());
		SetMotionState(Component->GetAnimationState());
	}
}

void GfEffectCaster::SetComponent(GfComEffectCaster* InComponent)
{
	Component = InComponent;
}

const mm::Mat44& GfEffectCaster::GetWorldMatrix() const
{
	return WorldMatrix;
}
