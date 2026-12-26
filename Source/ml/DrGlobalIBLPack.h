#pragma once

#include "ml.h"

#include "grlib/Buffer1.h"

#include "mm/IntrusiveList.h"
#include "mm/Vector.h"

MM_NAMESPACE(ml)

enum DrGlobalIBLPackFlag : uint8
{
	DrGlobalIBLPackFlag_Disabled,
	DrGlobalIBLPackFlag_PendingReleaseEven,
	DrGlobalIBLPackFlag_PendingReleaseOdd,
	DrGlobalIBLPackFlag_COUNT,
};

MM_ENUM_BITMAP(DrGlobalIBLPackFlag, DrGlobalIBLPackFlags);

class DrGlobalIBLPack : public mm::NoCopy
{
public:
	explicit DrGlobalIBLPack(const ml::bin::DrMdoGlobalIBLPackData* InBinData, uint8 InViewIndex);
	~DrGlobalIBLPack();
	void Initialize();
	void Finalize();
	void Update();
	void Release();
	void SetEnabled(bool bInEnable);
	bool IsPendingRelease() const;
	grlib::Buffer1* GetMeshDataBuffer();

private:
	MM_INTRUSIVE_LIST_OBJ(ml::DrGlobalIBLPack);
	const ml::bin::DrMdoGlobalIBLPackData* BinData = nullptr;
	uint8 ViewIndex = 0;
	ml::DrGlobalIBLPackFlags Flags;
	ml::DrGlobalIBLPackFlags PrevFlags;
	mm::Vector<ml::DrLightObjGlobalIBL*> LightObjs;
	grlib::Buffer1 MeshDataBuffer;
};

MM_NAMESPACE_END()
