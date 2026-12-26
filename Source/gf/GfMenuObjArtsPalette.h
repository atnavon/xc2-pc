#pragma once

#include "gf.h"

#include "GfMenuObj.h"
#include "GfMenuSequence.h"

MM_NAMESPACE(gf)

UI_EVENT(GfMenuObjEvent_ArtsPaletteOpen, 256);
UI_EVENT(GfMenuObjEvent_ArtsPaletteClose, 257);
UI_EVENT1(GfMenuObjEvent_ArtsPalettePush, 266, uint32, Index);
UI_EVENT1(GfMenuObjEvent_ArtsPaletteSetChainAttack, 267, bool, Enable);
UI_EVENT1(GfMenuObjEvent_ArtsPaletteReverse, 268, bool, Enable);
UI_EVENT1(GfMenuObjEvent_ArtsPalettePushReverse, 269, uint32, Index);

enum GfMenuArtsPaletteSlotFlag : uint8
{
	GfMenuArtsPaletteSlotFlag_Ready,
	GfMenuArtsPaletteSlotFlag_Disp,
	GfMenuArtsPaletteSlotFlag_Select,
	GfMenuArtsPaletteSlotFlag_COUNT,
};

MM_ENUM_BITMAP(GfMenuArtsPaletteSlotFlag, GfMenuArtsPaletteSlotFlags);

class GfMenuObjArtsPalette : public GfMenuObj
{
public:
	static void Open();
	static void Close();
	static void Push(uint32 InIndex);
	static void PushReverse(uint32 InIndex);
	static void Reverse(bool bInEnable);
	static void DispInfo(bool bInEnable);
	static void StartChainAttack();
	static void ExitChainAttack();

	explicit GfMenuObjArtsPalette(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjArtsPalette() override;
	virtual void Initialize() override;
	virtual void Update() override;
	ui::ControlHandle ControlPaletteDisp(bool bInHide, float InDuration);

private:
	GfMenuArtsPaletteSlotFlags SlotFlags[GF_DRIVER_ARTS_MAX];
	GfMenuSequence<GfMenuObjArtsPalette, 4> Sequence;
	GfMenuSequence<GfMenuObjArtsPalette, 8>* SlotSequences[GF_DRIVER_ARTS_MAX] = {};
	GfMenuSequence<GfMenuObjArtsPalette, 8> SlotSequence0;
	GfMenuSequence<GfMenuObjArtsPalette, 8> SlotSequence1;
	GfMenuSequence<GfMenuObjArtsPalette, 8> SlotSequence2;

	class MainListener : public GfMenuObjListener<GfMenuObjArtsPalette>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		bool bOpen = false;
		bool bDispInfo = true;
		ui::ControlHandle ControlHandle;
	};

	class ReverseListener : public GfMenuObjListener<GfMenuObjArtsPalette>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		uint32 ItemCount = 0;
	};
};

MM_NAMESPACE_END()
