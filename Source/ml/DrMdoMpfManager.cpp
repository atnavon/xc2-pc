#include "DrMdoMpfManager.h"

#include "DrManager.h"
#include "DrMdoMpfAutoData.h"

#include "grlib/BufferWriter.h"

#include "mm/PackedBufferBuilder.h"

static float WindNoise(float InMin, float InMax, float InNoiseScale)
{
	return mm::Math::Lerp((InMin + InMax) * 0.5f, mm::ThreadRand::Float(InMin, InMax), InNoiseScale);
}

ml::DrMdoMpfManager::DrMdoMpfManager(ml::DrManager* InDrawManager)
{
	DrawManager = InDrawManager;

	uint32 CellBitmapItemCount = 0x40000;
	uint32 PointListSize = 0x2000000;

	mm::PackedBufferBuilder Builder;

	mm::Bitmap32::Reserve(Builder, CellBitmapItemCount);

	Builder.ReserveRaw(PointListSize);
	Builder.Reserve<ml::DrMdoMpfAutoPoint>(ml::MPF_LAYER_MAX * ml::MPF_LAYER_POINT_MAX);
	Builder.Reserve<uint8>(TEMP_MEMORY_SIZE);

	WorkBuffer = Builder.Allocate(MM_TAG_ALLOC(InDrawManager->GetWorkMem()));

	CellBitmap.Initialize(Builder, CellBitmapItemCount);

	PointListBuffer = Builder.AddRaw(PointListSize);
	PointLayerBuffer = Builder.AddMany<ml::DrMdoMpfAutoPoint>(ml::MPF_LAYER_MAX * ml::MPF_LAYER_POINT_MAX);
	TempMemoryBuffer = Builder.AddMany<uint8>(TEMP_MEMORY_SIZE);

	ml::DrMdoMpfAutoPointList* PointList = new (PointListBuffer) ml::DrMdoMpfAutoPointList();

	PointList->Size = PointListSize;

	FreePointLists.Add(PointList);

	for (uint32 i = 0; i < WIND_LAYER_COUNT; ++i)
	{
		InitializeWindLayer(i);
	}

	WindUniformBlock.Initialize(WIND_LAYER_COUNT * sizeof(DirectX::XMFLOAT3X4) * 2, grlib::BufferUsageFlag_Uniform, grlib::BufferAccessFlag_Write);
	WindUniformBlock.SetDebugName("Mpf wind");
}

ml::DrMdoMpfManager::~DrMdoMpfManager()
{
	mm::Free(DrawManager->GetWorkMem(), WorkBuffer);
}

void ml::DrMdoMpfManager::BeginUpdate()
{
	Speed = 1.0f;
	TempMemoryCursor = 0;
}

void ml::DrMdoMpfManager::EndUpdate()
{
	if (bUpdateWind)
	{
		float DeltaTime = Speed * 0.4f * DrawManager->GetSpeed();

		if (DeltaTime != 0.0f)
		{
			float NoiseScale = 1.0f / mm::Math::Sqrt(DrawManager->GetSpeed());

			for (uint32 i = 0; i < WIND_LAYER_COUNT; ++i)
			{
				UpdateWindLayer(i, DeltaTime, NoiseScale);
			}
		}

		UpdateWindUniformBlock();

		bUpdateWind = false;
	}
}

void ml::DrMdoMpfManager::InitializeWindLayer(uint32 InIndex)
{
	ml::DrMdoMpfWindLayer& Layer = WindLayers[InIndex];

	Layer.Direction = mm::Vec3(mm::ThreadRand::Float(-0.5f, 0.5f), 0.0f, mm::ThreadRand::Float(-0.5f, 0.5f));

	if (mm::Vec3::IsNearlyZero(Layer.Direction))
	{
		Layer.Direction = mm::Vec3::UnitZ;
	}
	else
	{
		Layer.Direction = mm::Vec3::Normalize(Layer.Direction);
	}
}

void ml::DrMdoMpfManager::UpdateWindLayer(uint32 InIndex, float InDeltaTime, float InNoiseScale)
{
	ml::DrMdoMpfWindLayer& Layer = WindLayers[InIndex];

	float Frequency = 1.0f;
	float Strength = 1.0f;
	float BaseFrequencyScaled = Frequency * InDeltaTime;
	float FrequencyScaled = Frequency * InDeltaTime;

	if (Frequency == 1.0f and Strength <= 0.3f)
	{
		if (mm::Vec3::LengthSqr(Layer.Velocity2) <= 0.0001f)
		{
			FrequencyScaled *= 0.5f;
		}
	}

	Layer.Direction = mm::Vec3::Normalize(Layer.Direction + mm::Vec3(WindNoise(-0.5f, 0.5f, InNoiseScale), 0.0f, WindNoise(-0.5f, 0.5f, InNoiseScale)) * 0.4f * InDeltaTime);

	mm::Vec3 SwayDiff1 = Layer.ExtSway - Layer.Sway1;
	float SwayScale1 = mm::Vec3::Length(SwayDiff1);
	float SwayOffset1 = (SwayScale1 - 1.0f) * 0.4f;
	float SwayScaleRcp1;

	if (SwayScale1 >= 0.0001f)
	{
		SwayScaleRcp1 = 1.0f / SwayScale1;
	}
	else
	{
		SwayScaleRcp1 = 10000.0f;
	}

	mm::Vec3 VelocityChange1 = SwayDiff1 * -SwayScaleRcp1 * FrequencyScaled * (SwayOffset1 + (SwayScaleRcp1 * (mm::Vec3::Dot(SwayDiff1, Layer.ExtVelocity - Layer.Velocity1) * 0.5f)));

	Layer.ExtVelocity += VelocityChange1;
	Layer.Velocity1 -= VelocityChange1;

	mm::Vec3 SwayDiff2 = Layer.Sway1 - Layer.Sway2;
	float SwayScale2 = mm::Vec3::Length(SwayDiff2);
	float SwayOffset2 = (SwayScale2 - 1.0f) * 0.4f;
	float SwayScaleRcp2;

	if (SwayScale2 >= 0.0001f)
	{
		SwayScaleRcp2 = 1.0f / SwayScale2;
	}
	else
	{
		SwayScaleRcp2 = 10000.0f;
	}

	mm::Vec3 VelocityChange2 = SwayDiff2 * -SwayScaleRcp2 * FrequencyScaled * (SwayOffset2 + (SwayScaleRcp2 * (mm::Vec3::Dot(SwayDiff2, Layer.Velocity1 - Layer.Velocity2) * 0.5f)));

	Layer.Velocity1 += VelocityChange2;
	Layer.Velocity2 -= VelocityChange2;

	mm::Vec3 SwayBack1 = mm::Vec3(0.0f, 1.0f, 0.0f) - Layer.Sway1;
	mm::Vec3 SwayBack2 = mm::Vec3(0.0f, 2.0f, 0.0f) - Layer.Sway2;

	Layer.Velocity1 += mm::Vec3::Normalize(SwayBack1) * FrequencyScaled * mm::Vec3::Length(SwayBack1) * 0.13f;
	Layer.Velocity2 += mm::Vec3::Normalize(SwayBack2) * FrequencyScaled * mm::Vec3::Length(SwayBack2) * 0.13f;

	mm::Vec3 Velocity = Layer.Direction * Strength * WindNoise(0.0f, 1.0f, InNoiseScale) * FrequencyScaled * 0.033333f;

	Layer.Velocity1 += Velocity * mm::Vec3(WindNoise(0.5f, 1.0f, InNoiseScale), WindNoise(0.5f, 1.0f, InNoiseScale), WindNoise(0.5f, 1.0f, InNoiseScale));
	Layer.Velocity2 += Velocity;

	float Damping = (BaseFrequencyScaled * -0.02f) + 1.0f;

	Layer.Velocity1 = mm::Vec3::Clamp(Layer.Velocity1 * Damping, mm::Vec3(-0.3f), mm::Vec3(0.3f));
	Layer.Velocity2 = mm::Vec3::Clamp(Layer.Velocity2 * Damping, mm::Vec3(-0.3f), mm::Vec3(0.3f));

	Layer.Sway1 += Layer.Velocity1 * BaseFrequencyScaled;
	Layer.Sway2 += Layer.Velocity2 * BaseFrequencyScaled;

	Layer.Matrix1 = mm::Mat44::Rotation(mm::Quat::NormalVector(mm::Vec3::UnitY, Layer.Sway2 - Layer.ExtSway));
	Layer.Matrix2 = mm::Mat44::Rotation(mm::Quat::NormalVector(mm::Vec3::UnitY, Layer.Sway1 - Layer.ExtSway));

	Layer.ExtSway = mm::Vec3::Zero;
	Layer.ExtVelocity = mm::Vec3::Zero;
}

void ml::DrMdoMpfManager::UpdateWindUniformBlock()
{
	grlib::BufferWriter Writer(WindUniformBlock.GetBuffer());

	for (uint32 i = 0; i < WIND_LAYER_COUNT; ++i)
	{
		const ml::DrMdoMpfWindLayer& Layer = WindLayers[i];

		Writer.Mat34Transpose(Layer.Matrix1);
		Writer.Mat34Transpose(Layer.Matrix2);
	}

	WindUniformBlock.Flush();
}

void ml::DrMdoMpfManager::SetUpdateWind()
{
	bUpdateWind = true;
}

void ml::DrMdoMpfManager::SetSpeed(float InSpeed)
{
	Speed = InSpeed;
}

grlib::Buffer3* ml::DrMdoMpfManager::GetWindUniformBlock()
{
	return &WindUniformBlock;
}

void* ml::DrMdoMpfManager::GetTempMemoryBlock(uint32 InSize)
{
	void* Address = mm::Mem::Offset(TempMemoryBuffer, TempMemoryCursor);

	TempMemoryCursor += InSize;

	MM_ASSERT(TempMemoryCursor <= TEMP_MEMORY_SIZE);

	return Address;
}

mm::Bitmap32& ml::DrMdoMpfManager::GetCellBitmap()
{
	return CellBitmap;
}

ml::DrMdoMpfAutoPoint* ml::DrMdoMpfManager::GetPointLayerBuffer(uint32 InGroupIndex)
{
	return &PointLayerBuffer[ml::MPF_LAYER_POINT_MAX * InGroupIndex];
}

ml::DrMdoMpfAutoPointList* ml::DrMdoMpfManager::GetPointList(uint32 InPointCount)
{
	uint32 RequiredSize = sizeof(ml::DrMdoMpfAutoPointList) + InPointCount * sizeof(ml::DrMdoMpfAutoPoint);

	for (ml::DrMdoMpfAutoPointList* PointList : FreePointLists)
	{
		if (PointList->Size >= RequiredSize)
		{
			FreePointLists.Remove(PointList);

			uint32 RemainingSize = PointList->Size - RequiredSize;

			if (RemainingSize > (sizeof(ml::DrMdoMpfAutoPointList) + 11 * sizeof(ml::DrMdoMpfAutoPoint)))
			{
				ml::DrMdoMpfAutoPointList* SplitPointList = new (mm::Mem::Offset(PointList, RequiredSize)) ml::DrMdoMpfAutoPointList();

				if (PointList->SplitNext)
				{
					PointList->SplitNext->SplitPrev = SplitPointList;
				}

				SplitPointList->SplitNext = PointList->SplitNext;
				SplitPointList->SplitPrev = PointList;
				SplitPointList->Size = RemainingSize;

				PointList->Size = RequiredSize;
				PointList->SplitNext = SplitPointList;

				FreePointLists.Add(SplitPointList);
			}

			PointList->Flags.Clear();
			PointList->Flags.Set(ml::DrMdoMpfAutoPointListFlag_InUse);
			PointList->Alpha = 0.0f;

			return PointList;
		}
	}

	return nullptr;
}

void ml::DrMdoMpfManager::ReleasePointList(ml::DrMdoMpfAutoPointList* InPointList)
{
	bool bFree;

	if (InPointList->SplitPrev and not InPointList->SplitPrev->Flags.Test(ml::DrMdoMpfAutoPointListFlag_InUse))
	{
		InPointList->SplitPrev->Size += InPointList->Size;
		InPointList->SplitPrev->SplitNext = InPointList->SplitNext;

		if (InPointList->SplitNext)
		{
			InPointList->SplitNext->SplitPrev = InPointList->SplitPrev;
		}

		InPointList = InPointList->SplitPrev;

		bFree = false;
	}
	else
	{
		bFree = true;
	}

	if (InPointList->SplitNext and not InPointList->SplitNext->Flags.Test(ml::DrMdoMpfAutoPointListFlag_InUse))
	{
		InPointList->Size += InPointList->SplitNext->Size;

		if (InPointList->SplitNext->SplitNext)
		{
			InPointList->SplitNext->SplitNext->SplitPrev = InPointList;
		}

		FreePointLists.Remove(InPointList->SplitNext);

		InPointList->SplitNext = InPointList->SplitNext->SplitNext;
	}

	if (bFree)
	{
		InPointList->Flags.Clear();

		FreePointLists.Add(InPointList);
	}
}
