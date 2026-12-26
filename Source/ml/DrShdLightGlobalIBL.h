#pragma once

#include "ml.h"

#include "DrPixelPostObjCubeMapMultiIBL.h"
#include "DrVertexFetch.h"

#include "mm/InlineVector.h"
#include "mm/List.h"

MM_NAMESPACE(ml)

static constexpr uint32 GIBL_SLOT_COUNT = 32;

struct DrShdLightGlobalIBLSlot
{
	ml::DrShdMultiIBLRequestState RequestStates[ml::MULTI_IBL_REQ_MAX] = {};
	uint8 CurRequestIndex = 0;
	ml::DrLightObjGlobalIBL* LightObj = nullptr;
};

struct DrShdLightGlobalIBLView
{
	mm::List<ml::DrLightObjGlobalIBL*> LightObjs;
	ml::DrShdLightGlobalIBLSlot Slots[ml::GIBL_SLOT_COUNT];
	mm::Mat44 SlotSHMatrices[ml::GIBL_SLOT_COUNT][3];
	mm::InlineVector<ml::DrLightObjGlobalIBL*, 128> SortedLightObjs;
	uint32 SortedLightToSlotIndexMap[128];
	grlib::Buffer2* UniformBlock;
};

class DrShdLightGlobalIBL : public mm::NoCopy
{
public:
	explicit DrShdLightGlobalIBL(ml::DrManager* InDrawManager);
	~DrShdLightGlobalIBL();
	void Update();
	void UpdateView();
	void SetActiveView(uint8 InViewIndex);
	void Render();
	void PrepareIndices();
	void RenderLinkedList();
	void RenderByLinkedList();
	void UpdateUniformBlock();
	void RegisterLight(ml::DrLightObjGlobalIBL* InLightObj, uint8 InViewIndex);
	void UnregisterLight(ml::DrLightObjGlobalIBL* InLightObj, uint8 InViewIndex);
	bool FindBestSlot(const mm::Vec3& InCameraPos, uint32& OutSlotIndex, mm::Mat44* OutSHMatrices, ml::DrLightObjGlobalIBL*& OutLightObj);
	int32 FindSlot(ml::DrLightObjGlobalIBL* InLightObj);
	void ClearSlot(ml::DrShdLightGlobalIBLSlot& InSlot);
	bool IsSlotCancel(const ml::DrShdLightGlobalIBLSlot& InSlot);
	bool IsSlotAnyCompleted(const ml::DrShdLightGlobalIBLSlot& InSlot);
	bool IsRender() const;

private:
	ml::DrManager* DrawManager = nullptr;
	uint8 ActiveViewIndex = 0;
	ml::DrShdLightGlobalIBLView Views[ml::RENDER_VIEW_MAX];
	ml::DrVertexFetch VertexFetch;
};

MM_NAMESPACE_END()
