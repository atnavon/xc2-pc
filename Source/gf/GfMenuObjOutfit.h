#pragma once

#include "gf.h"

#include "GfMenuObj.h"
#include "GfMenuSequence.h"

#include "mm/InlineVector.h"

MM_NAMESPACE(gf)

enum GfMenuOutfitMsgId : uint16
{
	GfMenuOutfitMsgId_Default = 1,
};

class GfMenuObjOutfit : public GfMenuObj
{
public:
	static void SetOutfit(uint32 InCharId, uint32 InItemId);
	static uint32 GetOutfit(uint32 InCharId);
	static bool HasOutfit(uint32 InCharId);
	static void GetOutfitItems(uint32 InCharId, mm::InlineVector<uint32, 32>& OutItemIds);

	explicit GfMenuObjOutfit(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjOutfit() override;
	virtual void Initialize() override;
	virtual void Finalize() override;
	virtual void Update() override;
	void SetGuideText(uint16 InGuideId);
	void SetupItemList();
	void RefreshItemList();
	void RefreshModel();
	void UpdateModel();
	void UpdateModelYaw();
	void UpdateModelDynamics();
	const char* GetModelResource(uint32 InItemId) const;
	bool SeqStart();
	bool SeqWaitLoading();
	bool SeqCreateModel();
	bool SeqOpen();

private:
	uint32 CharId = 0;
	GfMenuModelView* ModelView = nullptr;
	const char* ModelResource = nullptr;
	float ModelYaw = 0.0f;
	uint32 ResetDynamicsFrameCounter = 0;
	GfObjHandle ModelObjHandle;
	GfObjHandle LoadingObjHandle;
	mm::Ref<GfMenuItemList> ItemList;
	mm::Ref<ui::SelectObjList> ItemObjList;
	mm::Ref<ui::ControlCursorSelect> ItemCursor;
	GfMenuSequence<GfMenuObjOutfit, 8> Sequence;

	class MainListener : public GfMenuObjListener<GfMenuObjOutfit>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class ItemListListener : public GfMenuObjListener<GfMenuObjOutfit>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};
};

MM_NAMESPACE_END()
