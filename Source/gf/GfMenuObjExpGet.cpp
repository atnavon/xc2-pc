#include "GfMenuObjExpGet.h"

#include "GfDataDriver.h"
#include "GfDataMenu.h"
#include "GfDataParty.h"
#include "GfMenuCommon.h"
#include "GfMenuManyObjects.h"
#include "GfMenuObjPartyStatusEx.h"
#include "GfMenuObjUtil.h"
#include "GfMenuPositionAdapter.h"
#include "GfObjAcc.h"
#include "GfObjCommon.h"
#include "UIO_mnu009_expget.h"

#include "mm/InlineQueue.h"

#include "ui/ObjAcc.h"
#include "ui/ObjPluginFit.h"

struct GfMenuManyObjectsExpGetInfo : GfMenuManyObjectsInfo
{
	GfMenuObjExpGetType Type;
	uint32 DuplicateIndex;
};

void GfMenuObjExpGet::Open(const GfMenuObjExpGetOpenParams& InParams)
{
	if (PendingOpenParams.IsFull())
	{
		PendingOpenParams.PopFront();
	}

	PendingOpenParams.PushBack(InParams);
}

void GfMenuObjExpGet::OpenDirect(const GfMenuObjExpGetOpenParams& InParams)
{
	if (InParams.Value == 0)
	{
		return;
	}

	GfObjAcc ObjAcc(InParams.ObjHandle);

	if (not ObjAcc)
	{
		return;
	}

	if (ObjAcc.GetType() != GfObjType_Driver)
	{
		return;
	}

	if (InParams.Type == GfMenuObjExpGetType_Levelup)
	{
		uint32 PartyIndex = GfDataParty::GetDriverPartyIndex(ObjAcc.GetId());

		if (PartyIndex != NO_INDEX)
		{
			GfMenuObjPartyStatusEx::Levelup(PartyIndex);
		}

		return;
	}

	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_ExpGet));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	ui::ObjAcc ExpGetRootLayAcc(MainLayAcc.DuplicateChild(LAY_main_root));

	if (not ExpGetRootLayAcc)
	{
		return;
	}

	if (InParams.Type != GfMenuObjExpGetType_Sp)
	{
		GfMenuObjEvent_ExpGetOpen OpenEvent;

		OpenEvent.Type = InParams.Type;
		OpenEvent.DuplicateIndex = ExpGetRootLayAcc.GetDuplicateIndex();

		SendEvent(MainLayAcc, OpenEvent);
	}

	uint32 OffsetId = GfDataDriver::GetMenuOffsetId(ObjAcc.GetId());

	if (not OffsetId)
	{
		OffsetId = 1;
	}

	GfMenuOffset MenuOffset = GfDataMenu::GetMenuOffset(OffsetId);

	if (mm::OneOf(InParams.Type, GfMenuObjExpGetType_Sp, GfMenuObjExpGetType_Wp))
	{
		MenuOffset.Offset.Y += 0.25f;
	}
	else if (InParams.Type == GfMenuObjExpGetType_Levelup)
	{
		MenuOffset.Offset.Y -= 0.5f;
	}

	GfMenuPositionAdapter::Create(ExpGetRootLayAcc[LAY_group_root], InParams.ObjHandle, &MenuOffset);

	switch (InParams.Type)
	{
		case GfMenuObjExpGetType_Exp:
		{
			GfMenuObjUtil::CreateFitPlugin(ExpGetRootLayAcc[IMG_exp_bg], ExpGetRootLayAcc[LAY_exp_move], ui::ObjFitFlag_None, mm::Vec2i16(30, 0));
			GfMenuObjUtil::CreateNumberPlugin(ExpGetRootLayAcc[TXT_exp_num], InParams.Value);

			ExpGetRootLayAcc[IMG_exp_bonus].SetDisp(InParams.bBonus);

			break;
		}
		case GfMenuObjExpGetType_Sp:
		{
			GfMenuObjUtil::CreateFitPlugin(ExpGetRootLayAcc[IMG_sp_bg], ExpGetRootLayAcc[LAY_sp_move], ui::ObjFitFlag_None, mm::Vec2i16(30, 0));
			GfMenuObjUtil::CreateNumberPlugin(ExpGetRootLayAcc[TXT_sp_num], InParams.Value);

			ExpGetRootLayAcc[IMG_sp_bonus].SetDisp(InParams.bBonus);

			break;
		}
		case GfMenuObjExpGetType_Wp:
		{
			GfMenuObjUtil::CreateFitPlugin(ExpGetRootLayAcc[IMG_wp_bg], ExpGetRootLayAcc[LAY_wp_move], ui::ObjFitFlag_None, mm::Vec2i16(30, 0));
			GfMenuObjUtil::CreateNumberPlugin(ExpGetRootLayAcc[TXT_wp_num], InParams.Value);

			ExpGetRootLayAcc[IMG_wp_bonus].SetDisp(InParams.bBonus);

			break;
		}
		case GfMenuObjExpGetType_Levelup:
		{
			ExpGetRootLayAcc[TXT_lvup_num].SetDisp(false);

			break;
		}
	}

	ExpGetRootLayAcc[LAY_exp].SetDisp(InParams.Type == GfMenuObjExpGetType_Exp);
	ExpGetRootLayAcc[LAY_sp].SetDisp(InParams.Type == GfMenuObjExpGetType_Sp);
	ExpGetRootLayAcc[LAY_wp].SetDisp(InParams.Type == GfMenuObjExpGetType_Wp);
	ExpGetRootLayAcc[LAY_lvup].SetDisp(InParams.Type == GfMenuObjExpGetType_Levelup);
	ExpGetRootLayAcc.SetDisp(false);

	GfMenuManyObjectsExpGetInfo ManyObjectsInfo;

	ManyObjectsInfo.ObjHandle = ExpGetRootLayAcc;
	ManyObjectsInfo.Type = InParams.Type;
	ManyObjectsInfo.DuplicateIndex = ExpGetRootLayAcc.GetDuplicateIndex();

	if (InParams.Type != GfMenuObjExpGetType_Sp)
	{
		GfMenuManyObjects::Add<GfMenuManyObjectsExpGetInfo>(GfMenuManyObjectsType_ExpWp, ManyObjectsInfo, GfMenuObjExpGet::CloseExpWp);
	}
	else
	{
		GfMenuManyObjects::Add<GfMenuManyObjectsExpGetInfo>(GfMenuManyObjectsType_Sp, ManyObjectsInfo, GfMenuObjExpGet::CloseSp);
	}
}

void GfMenuObjExpGet::CloseExpWp(ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_ExpGet));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	ui::ObjAcc ExpGetRootLayAcc(InObjHandle);

	if (not ExpGetRootLayAcc.IsDuplicate())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_ExpGetClose(ExpGetRootLayAcc.GetDuplicateIndex(), false));
}

void GfMenuObjExpGet::CloseSp(ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_ExpGet));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	ui::ObjAcc ExpGetRootLayAcc(InObjHandle);

	if (not ExpGetRootLayAcc.IsDuplicate())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_ExpGetClose(ExpGetRootLayAcc.GetDuplicateIndex(), true));
}

void GfMenuObjExpGet::CloseAll()
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_ExpGet));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	GfMenuManyObjects::CloseAll<GfMenuManyObjectsExpGetInfo>(GfMenuManyObjectsType_ExpWp, GfMenuObjExpGet::CloseExpWp);
	GfMenuManyObjects::CloseAll<GfMenuManyObjectsExpGetInfo>(GfMenuManyObjectsType_Sp, GfMenuObjExpGet::CloseSp);

	PendingOpenParams.Clear();
}

void GfMenuObjExpGet::RemoveObjectExpWp(ui::ObjAcc InObjAcc)
{
	GfMenuManyObjects::Remove<GfMenuManyObjectsExpGetInfo>(GfMenuManyObjectsType_ExpWp, InObjAcc);

	InObjAcc.SetDisp(false);
	InObjAcc.SetTerm();
}

void GfMenuObjExpGet::RemoveObjectSp(ui::ObjAcc InObjAcc)
{
	GfMenuManyObjects::Remove<GfMenuManyObjectsExpGetInfo>(GfMenuManyObjectsType_Sp, InObjAcc);

	InObjAcc.SetDisp(false);
	InObjAcc.SetTerm();
}

void GfMenuObjExpGet::RemoveObject(ui::ObjAcc InMainLayAcc, ui::ObjAcc InObjAcc, GfMenuObjExpGetType InType)
{
	if (InType == GfMenuObjExpGetType_Sp)
	{
		RemoveObjectSp(InObjAcc);
	}
	else
	{
		RemoveObjectExpWp(InObjAcc);

		if (InType == GfMenuObjExpGetType_Wp)
		{
			if (const GfMenuManyObjectsExpGetInfo* ManyObjectsInfo = GfMenuManyObjects::Front<GfMenuManyObjectsExpGetInfo>(GfMenuManyObjectsType_Sp))
			{
				SendEvent(InMainLayAcc, GfMenuObjEvent_ExpGetOpen(ManyObjectsInfo->Type, ManyObjectsInfo->DuplicateIndex));

				GfMenuManyObjects::RemoveIndex<GfMenuManyObjectsExpGetInfo>(GfMenuManyObjectsType_Sp, 0);
			}
		}
	}

	uint32 QueueCount = GfMenuManyObjects::GetCount<GfMenuManyObjectsExpGetInfo>(GfMenuManyObjectsType_ExpWp);
	uint32 WpCount = 0;

	for (uint32 i = 0; i < QueueCount; ++i)
	{
		const GfMenuManyObjectsExpGetInfo& ExpGetInfo = GfMenuManyObjects::GetIndex<GfMenuManyObjectsExpGetInfo>(GfMenuManyObjectsType_ExpWp, i);

		if (ExpGetInfo.Type == GfMenuObjExpGetType_Wp)
		{
			WpCount++;
		}
	}

	if (WpCount == 0)
	{
		GfMenuManyObjects::CloseAll<GfMenuManyObjectsExpGetInfo>(GfMenuManyObjectsType_Sp, GfMenuObjExpGet::CloseSp);
	}
}

GfMenuObjExpGet::GfMenuObjExpGet(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
{
}

GfMenuObjExpGet::~GfMenuObjExpGet()
{
	GfMenuManyObjects::DestroyType<GfMenuManyObjectsExpGetInfo>(GfMenuManyObjectsType_ExpWp);
	GfMenuManyObjects::DestroyType<GfMenuManyObjectsExpGetInfo>(GfMenuManyObjectsType_Sp);
}

void GfMenuObjExpGet::Initialize()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	AttachExternalCall(GfMenuCallContextType_ExpGet, MainLayAcc);
	CreateListener<MainListener>(this, MainLayAcc);

	RootAcc.SetTerm();

	GfMenuManyObjects::CreateType<GfMenuManyObjectsExpGetInfo>(GfMenuManyObjectsType_ExpWp, 64);
	GfMenuManyObjects::CreateType<GfMenuManyObjectsExpGetInfo>(GfMenuManyObjectsType_Sp, 64);

	PendingOpenParams.Clear();

	MainLayAcc[LAY_group_root].SetScaleAnchor(ui::ObjScaleAnchor_Position);

	GfMenuObj::Initialize();
}

void GfMenuObjExpGet::Update()
{
	for (const GfMenuObjExpGetOpenParams& Params : PendingOpenParams)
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
		uint32 Type : 8;
		uint32 DuplicateIndex : 16;
	};
	int32 Value;
};

void GfMenuObjExpGet::MainListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MainLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param)
			{
				ControlParamUnion Param;

				Param.Value = Event.Param;

				if (ui::ObjAcc ExpGetRootLayAcc = ui::ObjAcc(MainLayAcc.SearchDuplicatedChild(LAY_main_root, Param.DuplicateIndex)))
				{
					if (Param.Step == 1)
					{
						ControlParamUnion NextParam;

						NextParam.Step = 2;
						NextParam.Type = Param.Type;
						NextParam.DuplicateIndex = Param.DuplicateIndex;

						GfMenuControlBuilder ControlBuilder;

						if (Param.Type == GfMenuObjExpGetType_Exp)
						{
							ControlBuilder.Duration(2.0f);
						}
						else if (Param.Type == GfMenuObjExpGetType_Levelup)
						{
							ExpGetRootLayAcc[IMG_lvup_anim].StartAnimation("start");

							ControlBuilder.Duration(2.0f);
						}
						else
						{
							ControlBuilder.Duration(0.01f);
						}

						ControlBuilder.EventObj(MainLayAcc);
						ControlBuilder.EventParam(NextParam.Value);

						if (not StartControl(ExpGetRootLayAcc, ControlBuilder))
						{
							RemoveObject(MainLayAcc, ExpGetRootLayAcc, (GfMenuObjExpGetType)Param.Type);
						}
					}
					else if (Param.Step == 2)
					{
						ControlParamUnion NextParam;

						NextParam.Step = 3;
						NextParam.Type = Param.Type;
						NextParam.DuplicateIndex = Param.DuplicateIndex;

						GfMenuControlBuilder ControlBuilder;

						if (Param.Type == GfMenuObjExpGetType_Exp)
						{
							ControlBuilder.FadeOut();
							ControlBuilder.Duration(1.0f);
						}
						else if (Param.Type == GfMenuObjExpGetType_Levelup)
						{
							ControlBuilder.Motion("cmn_zoomin_a", "fadeout");
						}
						else
						{
							ControlBuilder.Duration(0.01f);
						}

						ControlBuilder.EventObj(MainLayAcc);
						ControlBuilder.EventParam(NextParam.Value);

						if (not StartControl(ExpGetRootLayAcc, ControlBuilder))
						{
							RemoveObject(MainLayAcc, ExpGetRootLayAcc, (GfMenuObjExpGetType)Param.Type);
						}
					}
					else if (Param.Step == 3)
					{
						RemoveObject(MainLayAcc, ExpGetRootLayAcc, (GfMenuObjExpGetType)Param.Type);
					}
				}
			}

			break;
		}
		case GfMenuObjEvent_ExpGetOpen::EventType:
		{
			const GfMenuObjEvent_ExpGetOpen& Event = InEvent.As<GfMenuObjEvent_ExpGetOpen>();

			if (ui::ObjAcc ExpGetRootLayAcc = ui::ObjAcc(MainLayAcc.SearchDuplicatedChild(LAY_main_root, Event.DuplicateIndex)))
			{
				ControlParamUnion OpenParam;

				OpenParam.Step = 1;
				OpenParam.Type = Event.Type;
				OpenParam.DuplicateIndex = Event.DuplicateIndex;

				GfMenuControlBuilder ControlBuilder;

				if (Event.Type == GfMenuObjExpGetType_Exp)
				{
					ControlBuilder.FadeIn();
					ControlBuilder.Duration(1.0f);
				}
				else if (Event.Type == GfMenuObjExpGetType_Levelup)
				{
					ControlBuilder.Motion("cmn_zoomin_a", "fadein");
				}
				else
				{
					ControlBuilder.Motion("cmn_fade_btresult", "fadein");
				}

				ControlBuilder.EventObj(MainLayAcc);
				ControlBuilder.EventParam(OpenParam.Value);

				if (not StartControl(ExpGetRootLayAcc, ControlBuilder))
				{
					if (Event.Type == GfMenuObjExpGetType_Sp)
					{
						RemoveObjectSp(ExpGetRootLayAcc);
					}
					else
					{
						RemoveObjectExpWp(ExpGetRootLayAcc);
					}
				}
			}

			break;
		}
		case GfMenuObjEvent_ExpGetClose::EventType:
		{
			const GfMenuObjEvent_ExpGetClose& Event = InEvent.As<GfMenuObjEvent_ExpGetClose>();

			if (ui::ObjAcc ExpGetRootLayAcc = ui::ObjAcc(MainLayAcc.SearchDuplicatedChild(LAY_main_root, Event.DuplicateIndex)))
			{
				if (Event.bSp)
				{
					RemoveObjectSp(ExpGetRootLayAcc);
				}
				else
				{
					RemoveObjectExpWp(ExpGetRootLayAcc);
				}

				if (const GfMenuManyObjectsExpGetInfo* ManyObjectsInfo = GfMenuManyObjects::Front<GfMenuManyObjectsExpGetInfo>(Event.bSp ? GfMenuManyObjectsType_Sp : GfMenuManyObjectsType_ExpWp))
				{
					SendEvent(MainLayAcc, GfMenuObjEvent_ExpGetOpen(ManyObjectsInfo->Type, ManyObjectsInfo->DuplicateIndex));
				}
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
