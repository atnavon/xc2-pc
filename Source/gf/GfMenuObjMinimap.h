#pragma once

#include "gf.h"

#include "GfMenuObj.h"

MM_NAMESPACE(gf)

enum GfMenuMinimapMode : uint32
{
	GfMenuMinimapMode_Normal,
	GfMenuMinimapMode_Center,
	GfMenuMinimapMode_CenterScaled,
	GfMenuMinimapMode_Disabled,
};

using GfMenuMinimapIconTable = mm::InlineVector<ui::ObjHandle, 256>;

UI_EVENT(GfMenuObjEvent_MinimapChangeMap, 256);

class GfMenuObjMinimap : public GfMenuObj
{
public:
	static void Open();
	static void Close();
	static void ChangeMap();
	static void Enable();
	static void Disable();

	explicit GfMenuObjMinimap(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjMinimap() override;
	virtual void Initialize() override;
	virtual void Update() override;
	void CreateIconTable(ui::ObjAcc InMainAcc, GfMenuMinimapIconTable& InIconTable);
	void CreateIconTable2(ui::ObjAcc InMainAcc, GfMenuMinimapIconTable& InIconTable);
	void DestroyIconTable(GfMenuMinimapIconTable& InIconTable);
	void EnableIcon(const GfMenuMinimapIconTable& InIconTable, uint32 InIndex, uint32 InImageIndex, const mm::Vec2i16& InPosition);
	void DisableIcon(const GfMenuMinimapIconTable& InIconTable, uint32 InIndex);
	bool RefreshMapPosition();

private:
	GfMenuMinimapIconTable IconTable;
	GfMenuMinimapIconTable IconTable2;
	mm::Recti16 MapRect;
	mm::Recti16 DummyRect;
	GfMenuMinimapMode Mode = GfMenuMinimapMode_Normal;
	float Scale = 1.0f;

	class MainListener : public GfMenuObjListener<GfMenuObjMinimap>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		ui::ControlHandle ControlHandle;
		bool bOpen = false;
	};

	class MapListener : public GfMenuObjListener<GfMenuObjMinimap>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};
};

MM_NAMESPACE_END()
