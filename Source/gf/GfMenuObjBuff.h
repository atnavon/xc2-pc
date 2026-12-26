#pragma once

#include "gf.h"

#include "GfMenuObj.h"

#include "mm/InlineQueue.h"

MM_NAMESPACE(gf)

enum GfMenuObjBuffType : uint8
{
	GfMenuObjBuffType_Buff,
	GfMenuObjBuffType_Debuff,
	GfMenuObjBuffType_Combo,
};

enum GfMenuObjBuffResistType : uint8
{
	GfMenuObjBuffResistType_None,
	GfMenuObjBuffResistType_Resist,
	GfMenuObjBuffResistType_Nullify,
};

UI_EVENT4(GfMenuObjEvent_BuffOpen, 33, GfMenuObjBuffType, Type, GfMenuObjBuffResistType, ResistType, GfMenuStrHandle, StrHandle, uint32, DuplicateIndex);
UI_EVENT1(GfMenuObjEvent_BuffClose, 34, uint32, DuplicateIndex);
UI_EVENT3(GfMenuObjEvent_BuffOpenUniteCombo, 256, btl::FightComboType, FightComboType, uint8, ElementalComboId, uint32, DuplicateIndex);
UI_EVENT1(GfMenuObjEvent_BuffCloseUniteCombo, 257, uint32, DuplicateIndex);

struct GfMenuObjBuffOpenParams
{
	GfMenuObjBuffType Type = GfMenuObjBuffType_Buff;
	bool bResist = false;
	bool bNullify = false;
	const bdat::Sheet* TextSheet = nullptr;
	uint32 TextId = 0;
	const char* Text = nullptr;
	mm::Vec3 Position = mm::Vec3::Zero;
};

struct GfMenuObjBuffOpenUniteParams
{
	btl::FightComboType FightComboType = btl::FightComboType_None;
	uint32 ElementalComboId = 0;
	mm::Vec3 Position = mm::Vec3::Zero;
};

class GfMenuObjBuff : public GfMenuObj
{
public:
	static void Open(const GfMenuObjBuffOpenParams& InParams);
	static void OpenDirect(const GfMenuObjBuffOpenParams& InParams);
	static void OpenUniteCombo(const GfMenuObjBuffOpenUniteParams& InParams);
	static void CloseBuff(ui::ObjHandle InObjHandle);
	static void CloseUniteCombo(ui::ObjHandle InObjHandle);
	static void CloseAll();
	static void RemoveObjectBuff(ui::ObjAcc InObjAcc);
	static void RemoveObjectUniteCombo(ui::ObjAcc InObjAcc);
	static void RemoveObject(ui::ObjAcc InObjAcc, bool bInUniteCombo);

	explicit GfMenuObjBuff(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjBuff() override;
	virtual void Initialize() override;
	virtual void Update() override;

private:
	class MainListener : public GfMenuObjListener<GfMenuObjBuff>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	static inline mm::InlineQueue<GfMenuObjBuffOpenParams, 32> PendingOpenParams;
};

MM_NAMESPACE_END()
