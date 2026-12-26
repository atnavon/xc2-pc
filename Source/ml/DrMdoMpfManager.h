#pragma once

#include "ml.h"

#include "grlib/Buffer3.h"

#include "mm/Bitmap.h"
#include "mm/IntrusiveList.h"

MM_NAMESPACE(ml)

struct DrMdoMpfWindLayer
{
	mm::Vec3 ExtSway = mm::Vec3::Zero;
	mm::Vec3 Sway1 = mm::Vec3(0.0f, 1.0f, 0.0f);
	mm::Vec3 Sway2 = mm::Vec3(0.0f, 2.0f, 0.0f);
	mm::Vec3 ExtVelocity = mm::Vec3();
	mm::Vec3 Velocity1 = mm::Vec3::Zero;
	mm::Vec3 Velocity2 = mm::Vec3::Zero;
	mm::Vec3 Direction = mm::Vec3::Zero;
	mm::Mat44 Matrix1 = mm::Mat44::Identity;
	mm::Mat44 Matrix2 = mm::Mat44::Identity;
};

class DrMdoMpfManager : public mm::NoCopy
{
public:
	explicit DrMdoMpfManager(ml::DrManager* InDrawManager);
	~DrMdoMpfManager();
	void BeginUpdate();
	void EndUpdate();
	void InitializeWindLayer(uint32 InIndex);
	void UpdateWindLayer(uint32 InIndex, float InDeltaTime, float InNoiseScale);
	void UpdateWindUniformBlock();
	void SetUpdateWind();
	void SetSpeed(float InSpeed);
	grlib::Buffer3* GetWindUniformBlock();
	void* GetTempMemoryBlock(uint32 InSize);
	mm::Bitmap32& GetCellBitmap();
	ml::DrMdoMpfAutoPoint* GetPointLayerBuffer(uint32 InGroupIndex);
	ml::DrMdoMpfAutoPointList* GetPointList(uint32 InPointCount);
	void ReleasePointList(ml::DrMdoMpfAutoPointList* InPointList);

	template <typename TType>
	TType* GetTempMemory()
	{
		return mm::Cast<TType>(GetTempMemoryBlock(sizeof(TType)));
	}

private:
	static constexpr uint32 WIND_LAYER_COUNT = 64;
	static constexpr uint32 TEMP_MEMORY_SIZE = 0x100000;

	ml::DrManager* DrawManager = nullptr;
	void* TempMemoryBuffer = nullptr;
	uint32 TempMemoryCursor = 0;
	mm::Bitmap32 CellBitmap;
	ml::DrMdoMpfAutoPoint* PointLayerBuffer = nullptr;
	float Speed = 1.0f;
	bool bUpdateWind = false;
	ml::DrMdoMpfWindLayer WindLayers[WIND_LAYER_COUNT];
	grlib::Buffer3 WindUniformBlock;
	mm::IntrusiveList<ml::DrMdoMpfAutoPointList> FreePointLists;
	void* PointListBuffer = nullptr;
	void* WorkBuffer = nullptr;
};

MM_NAMESPACE_END()
