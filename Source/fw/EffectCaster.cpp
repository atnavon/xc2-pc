#include "EffectCaster.h"

#include "EffectManager.h"
#include "EffectPointPack.h"

fw::EffectCaster::EffectCaster(fw::EffectPointPack* InPointPack, uint8 InLayerIndex)
{
	LayerIndex = InLayerIndex;

	if (InPointPack)
	{
		PointPack = InPointPack;
		PointPack->AddRef();
		PointCount = InPointPack->GetCount() + 1;
	}
	else
	{
		PointCount = 1;
	}

	Points_Dbl[0].Initialize(fw::Mem_Proc, PointCount);
	Points_Dbl[1].Initialize(fw::Mem_Proc, PointCount);

	Points_Dbl[0].Resize(PointCount);
	Points_Dbl[1].Resize(PointCount);

	fw::EffectManager::Get().AddCaster(this);
}

fw::EffectCaster::~EffectCaster()
{
	mm::Release(PointPack);

	fw::EffectManager::Get().RemoveCaster(this);
}

bool fw::EffectCaster::ICasterCallback_GetMatrix(mm::Mat44& OutMatrix)
{
	uint32 NameHash = mm::String::Hash("root");

	for (const fw::EffectCasterPoint& Point : Points_Dbl[ptlib::DblNext])
	{
		if (Point.NameHash == NameHash and Point.Name.Equals("root"))
		{
			OutMatrix = Point.Matrix;

			return true;
		}
	}

	return false;
}

bool fw::EffectCaster::ICasterCallback_GetPointMatrix(const char* InPointName, mm::Mat44& OutMatrix)
{
	uint32 NameHash = mm::String::Hash(InPointName);

	for (const fw::EffectCasterPoint& Point : Points_Dbl[ptlib::DblNext])
	{
		if (Point.NameHash == NameHash and Point.Name.Equals(InPointName))
		{
			OutMatrix = Point.Matrix;

			return true;
		}
	}

	ICasterCallback_GetMatrix(OutMatrix);

	return false;
}

float fw::EffectCaster::ICasterCallback_GetScale()
{
	return Scale_Dbl[ptlib::DblNow];
}

float fw::EffectCaster::ICasterCallback_GetMotionTime()
{
	return MotionTime_Dbl[ptlib::DblNow];
}

const char* fw::EffectCaster::ICasterCallback_GetMotionState()
{
	return MotionState_Dbl[ptlib::DblNow];
}

const void* fw::EffectCaster::ICasterCallback_GetSwtData()
{
	return BinSwtData;
}

void fw::EffectCaster::Tail()
{
	Scale_Dbl[ptlib::DblNow] = Scale_Dbl[ptlib::DblNext];
	MotionTime_Dbl[ptlib::DblNow] = MotionTime_Dbl[ptlib::DblNext];
	MotionState_Dbl[ptlib::DblNow] = MotionState_Dbl[ptlib::DblNext];
}

void fw::EffectCaster::Release()
{
	mm::SafeRelease(PointPack);

	bRelease = true;
}

void fw::EffectCaster::ChangeLayer(uint8 InPrevLayerIndex, uint8 InNewLayerIndex)
{
	if (LayerIndex == InNewLayerIndex)
	{
		return;
	}

	LayerIndex = InNewLayerIndex;

	fw::EffectManager::Get().ChangeLayerCaster(this, InPrevLayerIndex, InNewLayerIndex);
}

void fw::EffectCaster::SetFrame(fw::ReferenceFrame* InFrame)
{
	Frame = InFrame;
}

void fw::EffectCaster::SetScale(float InScale)
{
	Scale_Dbl[ptlib::DblNext] = InScale;
}

void fw::EffectCaster::SetPointMatrix(const mm::Mat44& InMatrix, const char* InName, uint32 InIndex)
{
	fw::EffectCasterPoint& Point = Points_Dbl[ptlib::DblNext][InIndex];

	Point.Matrix = InMatrix;
	Point.Name = InName;
	Point.NameHash = mm::String::Hash(InName);
}

void fw::EffectCaster::SetMotionTime(float InTime)
{
	MotionTime_Dbl[ptlib::DblNext] = InTime;
}

void fw::EffectCaster::SetMotionState(const char* InName)
{
	MotionState_Dbl[ptlib::DblNext] = InName;
}

void fw::EffectCaster::SetSwtData(const void* InBinData, uint32 InSize)
{
	BinSwtData = InBinData;
	SwtDataSize = InSize;
}

uint32 fw::EffectCaster::GetLayerIndex() const
{
	return LayerIndex;
}

fw::EffectPointPack* fw::EffectCaster::GetPointPack() const
{
	return PointPack;
}

bool fw::EffectCaster::IsRelease() const
{
	return bRelease;
}
