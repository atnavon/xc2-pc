#include "GfMenuObjBuff.h"

#include "GfBdat_MNU_MsgDamageBuff.h"
#include "GfBdat_MSG_menu_ms.h"
#include "GfMenuCallManager.h"
#include "GfMenuFieldPositionAdapter.h"
#include "GfMenuManyObjects.h"
#include "GfMenuObjUtil.h"
#include "UIO_mnu007_buff.h"

#include "mm/InlineQueue.h"

#include "ui/ObjAcc.h"
#include "ui/ObjPluginFit.h"

void GfMenuObjBuff::Open(const GfMenuObjBuffOpenParams& InParams)
{
	if (PendingOpenParams.IsFull())
	{
		PendingOpenParams.PopFront();
	}

	PendingOpenParams.PushBack(InParams);
}

void GfMenuObjBuff::OpenDirect(const GfMenuObjBuffOpenParams& InParams)
{
	if (GfMenuCallManager::Get().GetStringLinker().IsFull())
	{
		return;
	}

	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_Buff));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	ui::ObjAcc BuffRootLayAcc(MainLayAcc.DuplicateChild(LAY_buff_root));

	if (not BuffRootLayAcc)
	{
		return;
	}

	GfMenuObjUtil::CreateFitPlugin(BuffRootLayAcc[IMG_bg], BuffRootLayAcc[LAY_buff_item], ui::ObjFitFlag_None, mm::Vec2i16(24, 8));
	GfMenuFieldPositionAdapter::Create(BuffRootLayAcc[LAY_buff], InParams.Position);

	GfMenuObjEvent_BuffOpen OpenEvent;

	if (InParams.TextSheet)
	{
		OpenEvent.StrHandle = RegisterString(ui::Str(InParams.TextSheet, InParams.TextId));
	}
	else if (InParams.Text)
	{
		OpenEvent.StrHandle = RegisterString(ui::Str(InParams.Text, true));
	}

	OpenEvent.Type = InParams.Type;

	if (InParams.bNullify)
	{
		OpenEvent.ResistType = GfMenuObjBuffResistType_Nullify;
	}
	else if (InParams.bResist)
	{
		OpenEvent.ResistType = GfMenuObjBuffResistType_Resist;
	}
	else
	{
		OpenEvent.ResistType = GfMenuObjBuffResistType_None;
	}

	OpenEvent.DuplicateIndex = BuffRootLayAcc.GetDuplicateIndex();

	SendEvent(MainLayAcc, OpenEvent);

	GfMenuManyObjectsInfo ManyObjectsInfo;

	ManyObjectsInfo.ObjHandle = BuffRootLayAcc;

	GfMenuManyObjects::Add(GfMenuManyObjectsType_Buff, ManyObjectsInfo, GfMenuObjBuff::CloseBuff);
}

void GfMenuObjBuff::OpenUniteCombo(const GfMenuObjBuffOpenUniteParams& InParams)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_Buff));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	ui::ObjAcc UniteRootLayAcc(MainLayAcc.DuplicateChild(LAY_unite_root));

	if (not UniteRootLayAcc)
	{
		return;
	}

	GfMenuObjUtil::CreateFitPlugin(UniteRootLayAcc[IMG_dr_combo_bg], UniteRootLayAcc[TXT_dr_combo_name], ui::ObjFitFlag_None, mm::Vec2i16(24, 8));
	GfMenuObjUtil::CreateFitPlugin(UniteRootLayAcc[IMG_bl_combo_bg], UniteRootLayAcc[TXT_bl_combo_name], ui::ObjFitFlag_None, mm::Vec2i16(24, 8));
	GfMenuFieldPositionAdapter::Create(UniteRootLayAcc[LAY_unite_combo], InParams.Position);

	GfMenuObjEvent_BuffOpenUniteCombo OpenEvent;

	OpenEvent.FightComboType = InParams.FightComboType;
	OpenEvent.ElementalComboId = InParams.ElementalComboId;
	OpenEvent.DuplicateIndex = UniteRootLayAcc.GetDuplicateIndex();

	SendEvent(MainLayAcc, OpenEvent);

	GfMenuManyObjectsInfo ManyObjectsInfo;

	ManyObjectsInfo.ObjHandle = UniteRootLayAcc;

	GfMenuManyObjects::Add(GfMenuManyObjectsType_UniteCombo, ManyObjectsInfo, GfMenuObjBuff::CloseUniteCombo);
}

void GfMenuObjBuff::CloseBuff(ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_Buff));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	ui::ObjAcc BuffRootLayAcc(InObjHandle);

	if (not BuffRootLayAcc.IsDuplicate())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_BuffClose(BuffRootLayAcc.GetDuplicateIndex()));
}

void GfMenuObjBuff::CloseUniteCombo(ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_Buff));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	ui::ObjAcc BuffRootLayAcc(InObjHandle);

	if (not BuffRootLayAcc.IsDuplicate())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_BuffCloseUniteCombo(BuffRootLayAcc.GetDuplicateIndex()));
}

void GfMenuObjBuff::CloseAll()
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_Buff));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	GfMenuManyObjects::CloseAll(GfMenuManyObjectsType_Buff, GfMenuObjBuff::CloseBuff);
	GfMenuManyObjects::CloseAll(GfMenuManyObjectsType_UniteCombo, GfMenuObjBuff::CloseUniteCombo);

	PendingOpenParams.Clear();
}

void GfMenuObjBuff::RemoveObjectBuff(ui::ObjAcc InObjAcc)
{
	GfMenuManyObjects::Remove(GfMenuManyObjectsType_Buff, InObjAcc);

	InObjAcc.SetDisp(false);
	InObjAcc.SetTerm();
}

void GfMenuObjBuff::RemoveObjectUniteCombo(ui::ObjAcc InObjAcc)
{
	GfMenuManyObjects::Remove(GfMenuManyObjectsType_UniteCombo, InObjAcc);

	InObjAcc.SetDisp(false);
	InObjAcc.SetTerm();
}

void GfMenuObjBuff::RemoveObject(ui::ObjAcc InObjAcc, bool bInUniteCombo)
{
	if (bInUniteCombo)
	{
		RemoveObjectUniteCombo(InObjAcc);
	}
	else
	{
		RemoveObjectBuff(InObjAcc);
	}
}

GfMenuObjBuff::GfMenuObjBuff(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
{
}

GfMenuObjBuff::~GfMenuObjBuff()
{
	GfMenuManyObjects::DestroyType(GfMenuManyObjectsType_Buff);
	GfMenuManyObjects::DestroyType(GfMenuManyObjectsType_UniteCombo);
}

void GfMenuObjBuff::Initialize()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	AttachExternalCall(GfMenuCallContextType_Buff, MainLayAcc);
	CreateListener<MainListener>(this, MainLayAcc);

	RootAcc.SetTerm();

	GfMenuManyObjects::CreateType(GfMenuManyObjectsType_Buff, 32);
	GfMenuManyObjects::CreateType(GfMenuManyObjectsType_UniteCombo, 32);

	PendingOpenParams.Clear();

	MainLayAcc[LAY_buff].SetScaleAnchor(ui::ObjScaleAnchor_Position);
	MainLayAcc[LAY_unite_combo].SetScaleAnchor(ui::ObjScaleAnchor_Position);

	GfMenuObj::Initialize();
}

void GfMenuObjBuff::Update()
{
	for (const GfMenuObjBuffOpenParams& Params : PendingOpenParams)
	{
		OpenDirect(Params);
	}

	PendingOpenParams.Clear();
}

union ControlParamUnion
{
	struct
	{
		uint32 Step : 8;
		uint32 Top : 7;
		uint32 UniteCombo : 1;
		uint32 DuplicateIndex : 16;
	};
	int32 Value;
};

void GfMenuObjBuff::MainListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MainLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			MainLayAcc.SetDisp(false);

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param)
			{
				ControlParamUnion Param;

				Param.Value = Event.Param;

				ui::ObjHandle RootLayHandle;

				if (Param.UniteCombo)
				{
					RootLayHandle = MainLayAcc.SearchDuplicatedChild(LAY_unite_root, Param.DuplicateIndex);
				}
				else
				{
					RootLayHandle = MainLayAcc.SearchDuplicatedChild(LAY_buff_root, Param.DuplicateIndex);
				}

				if (ui::ObjAcc RootLayAcc = ui::ObjAcc(RootLayHandle))
				{
					if (Param.Step == 1)
					{
						ControlParamUnion NextParam;

						NextParam.Step = 2;
						NextParam.Top = Param.Top;
						NextParam.UniteCombo = Param.UniteCombo;
						NextParam.DuplicateIndex = Param.DuplicateIndex;

						GfMenuControlBuilder ControlBuilder;

						ControlBuilder.Duration(0.25f);

						if (Param.Top)
						{
							ControlBuilder.PosAddTop(15).FadeOut();
						}
						else
						{
							ControlBuilder.PosAddBottom(15).FadeOut();
						}

						ControlBuilder.EventObj(MainLayAcc);
						ControlBuilder.EventParam(NextParam.Value);

						if (not StartControl(RootLayAcc, ControlBuilder))
						{
							RemoveObject(RootLayAcc, Param.UniteCombo);
						}
					}
					else if (Param.Step == 2)
					{
						RemoveObject(RootLayAcc, Param.UniteCombo);
					}
				}
			}

			break;
		}
		case GfMenuObjEvent_BuffOpen::EventType:
		{
			const GfMenuObjEvent_BuffOpen& Event = InEvent.As<GfMenuObjEvent_BuffOpen>();

			if (ui::ObjAcc BuffRootLayAcc = ui::ObjAcc(MainLayAcc.SearchDuplicatedChild(LAY_buff_root, Event.DuplicateIndex)))
			{
				MainLayAcc.SetDisp(true);
				BuffRootLayAcc.SetDisp(true);

				SetText(BuffRootLayAcc[TXT_name], Event.StrHandle);

				if (Event.ResistType != GfMenuObjBuffResistType_None)
				{
					BuffRootLayAcc[TXT_resist].SetText(ui::Str(menu_ms, MNU_MsgDamageBuff_name(Event.ResistType)));
				}

				BuffRootLayAcc[TXT_resist].SetDisp(Event.ResistType != GfMenuObjBuffResistType_None);

				const char* ColorName;

				switch (Event.Type)
				{
					case GfMenuObjBuffType_Buff:
						ColorName = "dmg_buff";
						break;
					case GfMenuObjBuffType_Debuff:
						ColorName = "dmg_debuff";
						break;
					case GfMenuObjBuffType_Combo:
						ColorName = "dmg_combo";
						break;
					default:
						ColorName = "white";
						break;
				}

				BuffRootLayAcc[IMG_bg].SetColorAdd(ColorName);

				ControlParamUnion OpenParam;

				OpenParam.Step = 1;
				OpenParam.Top = Event.Type == GfMenuObjBuffType_Buff;
				OpenParam.UniteCombo = 0;
				OpenParam.DuplicateIndex = Event.DuplicateIndex;

				GfMenuControlBuilder ControlBuilder;

				ControlBuilder.Duration(1.0f);

				if (OpenParam.Top)
				{
					ControlBuilder.PosAddTop(60);
				}
				else
				{
					ControlBuilder.PosAddBottom(60);
				}

				ControlBuilder.EventObj(MainLayAcc);
				ControlBuilder.EventParam(OpenParam.Value);

				if (not StartControl(BuffRootLayAcc, ControlBuilder))
				{
					RemoveObjectBuff(BuffRootLayAcc);
				}
			}

			break;
		}
		case GfMenuObjEvent_BuffClose::EventType:
		{
			const GfMenuObjEvent_BuffClose& Event = InEvent.As<GfMenuObjEvent_BuffClose>();

			if (ui::ObjAcc BuffRootLayAcc = ui::ObjAcc(MainLayAcc.SearchDuplicatedChild(LAY_buff_root, Event.DuplicateIndex)))
			{
				RemoveObjectBuff(BuffRootLayAcc);
			}

			break;
		}
		case GfMenuObjEvent_BuffOpenUniteCombo::EventType:
		{
			const GfMenuObjEvent_BuffOpenUniteCombo& Event = InEvent.As<GfMenuObjEvent_BuffOpenUniteCombo>();

			if (ui::ObjAcc UniteRootLayAcc = ui::ObjAcc(MainLayAcc.SearchDuplicatedChild(LAY_unite_root, Event.DuplicateIndex)))
			{
				MainLayAcc.SetDisp(true);
				UniteRootLayAcc.SetDisp(true);

				UniteRootLayAcc[TXT_dr_combo_name].SetText(GfMenuObjUtil::GetFightComboName(Event.FightComboType));
				UniteRootLayAcc[TXT_bl_combo_name].SetText(GfMenuObjUtil::GetElementalComboName(Event.ElementalComboId));

				ControlParamUnion OpenParam;

				OpenParam.UniteCombo = 1;
				OpenParam.Step = 1;
				OpenParam.Top = 1;
				OpenParam.DuplicateIndex = Event.DuplicateIndex;

				if (not StartControl(UniteRootLayAcc, GfMenuControlBuilder()
					.Duration(1.0f)
					.PosAddTop(60)
					.EventObj(MainLayAcc)
					.EventParam(OpenParam.Value)))
				{
					RemoveObjectUniteCombo(UniteRootLayAcc);
				}
			}

			break;
		}
		case GfMenuObjEvent_BuffCloseUniteCombo::EventType:
		{
			const GfMenuObjEvent_BuffCloseUniteCombo& Event = InEvent.As<GfMenuObjEvent_BuffCloseUniteCombo>();

			if (ui::ObjAcc UniteRootLayAcc = ui::ObjAcc(MainLayAcc.SearchDuplicatedChild(LAY_unite_root, Event.DuplicateIndex)))
			{
				RemoveObjectUniteCombo(UniteRootLayAcc);
			}

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}
