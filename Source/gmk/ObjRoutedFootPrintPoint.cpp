#include "ObjRoutedFootPrintPoint.h"

#include "Binary.h"
#include "Util.h"

#include "fw/EffectManager.h"

gmk::ObjRoutedFootPrintPoint::ObjRoutedFootPrintPoint()
{
	gmk::Util::InitDistCond(PopDistance, 30.0f, 10.0f);
}

gmk::ObjRoutedFootPrintPoint::~ObjRoutedFootPrintPoint()
{
	gmk::ObjRoutedFootPrintPoint::Dispose();
}

void gmk::ObjRoutedFootPrintPoint::Dispose()
{
	DisposeEffect();

	gmk::Obj::Dispose();
}

void gmk::ObjRoutedFootPrintPoint::SetDisp(bool bInDisp)
{
	bDisp = bInDisp;

	ApplyDisp();
}

void gmk::ObjRoutedFootPrintPoint::ApplyDisp()
{
	if (EffectHandle)
	{
		fw::EffectManager::Get().SetDisp(EffectHandle, bDisp);
	}
}

void gmk::ObjRoutedFootPrintPoint::UpdateEffect(void* InEffectData)
{
	if (not IsValid())
	{
		return;
	}

	bool bInRange = gmk::Util::CheckDistCond(PopDistance, GetBinData().Position);

	if (EffectHandle)
	{
		if (not bInRange)
		{
			DisposeEffect();
		}
	}
	else if (bInRange)
	{
		CreateEffect(InEffectData);
	}
}

void gmk::ObjRoutedFootPrintPoint::CreateEffect(void* InEffectData)
{
	if (not CanCreateGameObj())
	{
		return;
	}

	DisposeEffect();

	const gmk::bin::ObjRoutedFootPrintPoint& BinData = GetBinData();

	mm::Vec3 Position;
	mm::Quat Rotation;

	if (not gmk::Util::GetPositionRotationYSnap(Position, Rotation, mm::Vec3(BinData.Position) + (mm::Vec3::UnitY * 2.0f), 4.0f))
	{
		Position = BinData.Position;
		Rotation = mm::Quat::Identity;
	}

	fw::EffectParams EffectParams;

	EffectParams.Matrix = mm::Mat44::RotationTranslation(mm::Quat::Mul(mm::Quat::Yaw(BinData.RotationY), Rotation), Position);
	EffectParams.bDisp = bDisp;
	EffectParams.Category = fw::EffectCategory_Field;

	mm::Mat44::SetTranslationInline(EffectParams.Matrix, Position);

	EffectHandle = fw::EffectManager::Get().CreateEfb(InEffectData, EffectParams);
}

void gmk::ObjRoutedFootPrintPoint::DisposeEffect()
{
	if (EffectHandle)
	{
		fw::EffectManager::Get().Dead(EffectHandle);

		EffectHandle = fw::EffectHandle();
	}
}
