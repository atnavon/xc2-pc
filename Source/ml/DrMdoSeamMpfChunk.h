#pragma once

#include "ml.h"

#include "DrMdoCtlSeam.h"
#include "DrMdoSeamResource.h"

#include "mm/IntrusiveList.h"

MM_NAMESPACE(ml)

enum DrMdoSeamMpfChunkFlag : uint8
{
	DrMdoSeamMpfChunkFlag_ReadingLists,
	DrMdoSeamMpfChunkFlag_ReadingPoliLists,
	DrMdoSeamMpfChunkFlag_PendingRelease,
	DrMdoSeamMpfChunkFlag_COUNT,
};

MM_ENUM_BITMAP(DrMdoSeamMpfChunkFlag, DrMdoSeamMpfChunkFlags);

class DrMdoSeamMpfChunk : public ml::DrMdoSeamResource
{
public:
	explicit DrMdoSeamMpfChunk(uint16 InIndex);
	virtual ~DrMdoSeamMpfChunk();
	virtual void FinalizeResource(ml::DrMdoSeamReadMemManager& InReadMemManager) override;
	void Initialize(const ml::bin::DrMdoSeamMpfChunk* InBinChunk, ml::DrMdoCtlMatWork* InMatWork, void* InMatWorkBuffer, ml::DrMdoMpfManager* InMpfManager);
	void Finalize();
	bool Update(const ml::DrCalcViewManager& InViewManager, ml::DrMdoSeamReadManager& InReadManager, bool bInUnload, float InReleaseDistance);
	ml::DrMdoRenderFlags UpdateRender(const ml::DrCalcViewManager& InViewManager, ml::DrMdoSeamReadManager& InReadManager, ml::DrMdoSeamReadMemManager& InReadMemManager, float InDeltaTime, grlib::InstanceBuffer2* InInstanceBuffer);
	void UpdateInstanceLists(ml::DrMdoSeamReadManager& InReadManager, ml::DrMdoSeamReadMemManager& InReadMemManager);
	void UpdatePoliLists(ml::DrMdoSeamReadManager& InReadManager, ml::DrMdoSeamReadMemManager& InReadMemManager);
	bool UpdatePoliListsRead(ml::DrMdoSeamReadManager& InReadManager, const mm::Vec3& InReadPos);
	bool EndReadInstanceList(uint16 InResourceIndex, ml::DrMdoSeamReadBuffer* InReadBuffer);
	bool EndReadPoliList(uint16 InResourceIndex, ml::DrMdoSeamReadBuffer* InReadBuffer);
	void SetReadingLists();
	ml::DrMdoCtlMatWork* GetMatWork();
	uint32 GetObjectCount() const;
	uint32 GetRenderObjectCount() const;
	uint32 GetRenderInstanceCount(uint32 InObjectIndex) const;
	const ml::DrMdoMpfObjectRenderData& GetObjectRenderData(uint32 InObjectIndex) const;

private:
	static constexpr uint32 LOADED_POLI_LIST_MAX = 10;

	MM_INTRUSIVE_LIST_OBJ(ml::DrMdoSeamMpfChunk);
	ml::DrMdoCtlMatWork* MatWork = nullptr;
	ml::DrMdoSeamMpfChunkFlags Flags;
	const ml::bin::DrMdoSeamMpfChunk* BinChunk = nullptr;
	const ml::bin::DrMdoMpfData* BinMpfData = nullptr;
	const ml::bin::DrMdoMpfObject* BinObjects = nullptr;
	ml::DrMdoMpfManager* MpfManager = nullptr;
	uint32 ObjectCount = 0;
	ml::DrMdoMpfRenderData* RenderData = nullptr;
	ml::DrMdoMpfAutoData* AutoData = nullptr;
	ml::DrMdoMpfInstData* InstData = nullptr;
	mm::Bitmap32 InstanceListReadBitmap;
	mm::Bitmap32 PoliListUseBitmap;
	mm::Bitmap32 PoliListReadBitmap;
	ml::DrMdoSeamMpfInstanceList** InstanceLists = nullptr;
	ml::DrMdoSeamMpfInstanceList* InstanceListBuffer = nullptr;
	ml::DrMdoMpfAutoPoliList** PoliLists = nullptr;
	ml::DrMdoMpfAutoPoliList* PoliListsBuffer = nullptr;
	uint16* PoliListIndices = nullptr;
	ml::DrMdoSeamReadBuffer** PoliListReadBufferObjs = nullptr;
	uint16 InstanceListCount = 0;
	uint16 PoliListCount = 0;
	uint16 RenderObjectCount = 0;
	float ReleaseElapsed = 0.0f;
	uint16 ReleaseFrameCounter = 0;
	void* WorkBuffer = nullptr;
	void* MatWorkBuffer = nullptr;
};

MM_NAMESPACE_END()
