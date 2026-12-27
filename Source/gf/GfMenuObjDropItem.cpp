#include "GfMenuObjDropItem.h"

#include "GfDataItem.h"
#include "GfGameManager.h"
#include "GfMenuCallManager.h"
#include "GfMenuFieldPositionAdapter.h"
#include "GfMenuItemAdapter.h"
#include "GfMenuManyObjects.h"
#include "GfMenuObjUtil.h"
#include "UIO_mnu003_dropitem.h"

#include "ui/ObjAcc.h"
#include "ui/ObjPluginFit.h"

void GfMenuObjDropItem::Open(const GfMenuObjDropItemOpenParams& InParams)
{
	if (GfMenuCallManager::Get().GetStringLinker().IsFull())
	{
		return;
	}

	if (InParams.Type == GfMenuObjDropItemType_EtherCube and not GfGameManager::IsBattleChallengeInstalled())
	{
		return;
	}

	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_DropItem));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	ui::ObjAcc ItemRootLayAcc(MainLayAcc.DuplicateChild(LAY_item_root));

	if (not ItemRootLayAcc)
	{
		return;
	}

	ItemRootLayAcc.SetDisp(false);
	ItemRootLayAcc[LAY_item].SetDisp(false);

	ui::Name TxtObjName;
	ui::Name ImgObjName;
	mm::Vec2i16 FitBorder = mm::Vec2i16::Zero;

	switch (InParams.Type)
	{
		case GfMenuObjDropItemType_Gold:
			TxtObjName = TXT_item_gold;
			ImgObjName = IMG_item_gold_bg;
			FitBorder.X = 40;
			break;
		case GfMenuObjDropItemType_Heal:
			TxtObjName = TXT_item_heal;
			ImgObjName = IMG_item_heal_bg;
			FitBorder.X = 16;
			break;
		case GfMenuObjDropItemType_Get:
			TxtObjName = TXT_item_get;
			ImgObjName = IMG_item_get_bg;
			FitBorder.X = 32;
			break;
		case GfMenuObjDropItemType_Sell:
			TxtObjName = TXT_item_sell_name;
			ImgObjName = IMG_item_sell_bg;
			FitBorder.X = 16;
			break;
	}

	if (TxtObjName and ImgObjName)
	{
		GfMenuObjUtil::CreateFitPlugin(ItemRootLayAcc[ImgObjName], ItemRootLayAcc[TxtObjName], ui::ObjFitFlag_None, FitBorder, mm::Vec2i16::Zero, mm::Vec2i16(-20, 0));
	}

	GfMenuFieldPositionAdapter::Create(ItemRootLayAcc[LAY_item], InParams.Position);

	GfMenuObjEvent_DropItemOpen OpenEvent;

	OpenEvent.DropType = InParams.Type;
	OpenEvent.Value = InParams.Value;

	switch (InParams.Type)
	{
		case GfMenuObjDropItemType_Get:
		case GfMenuObjDropItemType_Sell:
		{
			OpenEvent.StrHandle = RegisterString(InParams.Name);

			break;
		}
	}

	OpenEvent.DuplicateIndex = ItemRootLayAcc.GetDuplicateIndex();

	SendEvent(MainLayAcc, OpenEvent);

	GfMenuManyObjectsInfo ManyObjectsInfo;

	ManyObjectsInfo.ObjHandle = ItemRootLayAcc;

	GfMenuManyObjects::Add(GfMenuManyObjectsType_DropItem, ManyObjectsInfo, GfMenuObjDropItem::Close);
}

void GfMenuObjDropItem::Close(ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_DropItem));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	ui::ObjAcc ItemRootLayAcc(InObjHandle);

	if (not ItemRootLayAcc.IsDuplicate())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_DropItemClose(ItemRootLayAcc.GetDuplicateIndex()));
}

void GfMenuObjDropItem::CloseAll()
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_DropItem));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	GfMenuManyObjects::CloseAll(GfMenuManyObjectsType_DropItem, GfMenuObjDropItem::Close);
}

void GfMenuObjDropItem::RemoveObject(ui::ObjAcc InObjAcc)
{
	GfMenuManyObjects::Remove(GfMenuManyObjectsType_DropItem, InObjAcc);

	InObjAcc.SetDisp(false);
	InObjAcc.SetTerm();
}

GfMenuObjDropItem::GfMenuObjDropItem(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
{
}

GfMenuObjDropItem::~GfMenuObjDropItem()
{
	GfMenuManyObjects::DestroyType(GfMenuManyObjectsType_DropItem);
}

void GfMenuObjDropItem::Initialize()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	AttachExternalCall(GfMenuCallContextType_DropItem, MainLayAcc);
	CreateListener<MainListener>(this, MainLayAcc);

	RootAcc.SetTerm();

	MainLayAcc[LAY_item].SetScaleAnchor(ui::ObjScaleAnchor_Position);

	GfMenuObj::Initialize();

	GfMenuManyObjects::CreateType(GfMenuManyObjectsType_DropItem, 64);
}

void GfMenuObjDropItem::MainListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MainLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param)
			{
				if (ui::ObjAcc ItemRootLayAcc = ui::ObjAcc(MainLayAcc.SearchDuplicatedChild(LAY_item_root, Event.Param - 1)))
				{
					RemoveObject(ItemRootLayAcc);
				}
			}

			break;
		}
		case GfMenuObjEvent_DropItemOpen::EventType:
		{
			const GfMenuObjEvent_DropItemOpen& Event = InEvent.As<GfMenuObjEvent_DropItemOpen>();

			if (ui::ObjAcc ItemRootLayAcc = ui::ObjAcc(MainLayAcc.SearchDuplicatedChild(LAY_item_root, Event.DuplicateIndex)))
			{
				ItemRootLayAcc.SetDisp(true);
				ItemRootLayAcc[LAY_item].SetDisp(true);
				ItemRootLayAcc[LAY_item_gold].SetDisp(Event.DropType == GfMenuObjDropItemType_Gold);
				ItemRootLayAcc[LAY_item_heal].SetDisp(Event.DropType == GfMenuObjDropItemType_Heal);
				ItemRootLayAcc[LAY_item_get].SetDisp(Event.DropType == GfMenuObjDropItemType_Get);
				ItemRootLayAcc[LAY_item_sell].SetDisp(Event.DropType == GfMenuObjDropItemType_Sell);
				ItemRootLayAcc[LAY_item_ether].SetDisp(Event.DropType == GfMenuObjDropItemType_EtherCube);

				switch (Event.DropType)
				{
					case GfMenuObjDropItemType_Gold:
					{
						GfMenuObjUtil::CreateNumberPlugin(ItemRootLayAcc[TXT_item_gold], Event.Value);

						break;
					}
					case GfMenuObjDropItemType_Heal:
					{
						GfMenuObjUtil::CreateNumberPlugin(ItemRootLayAcc[TXT_item_heal], Event.Value);

						break;
					}
					case GfMenuObjDropItemType_Get:
					{
						SetText(ItemRootLayAcc[TXT_item_get], Event.StrHandle);

						GfMenuItemInfo ItemInfo;

						ItemInfo.Type = GfDataItem::GetItemType(Event.Value);
						ItemInfo.Id = Event.Value;

						GfMenuItemAdapter::Create(ItemRootLayAcc[IMG_item_get_icon], GfMenuItemAdapterMode_Img_IconAll, ItemInfo, false);

						break;
					}
					case GfMenuObjDropItemType_Sell:
					{
						SetText(ItemRootLayAcc[TXT_item_sell_name], Event.StrHandle);

						GfMenuObjUtil::CreateNumberPlugin(ItemRootLayAcc[TXT_item_sell_price], Event.Value);

						break;
					}
					case GfMenuObjDropItemType_EtherCube:
					{
						GfMenuObjUtil::CreateNumberPlugin(ItemRootLayAcc[TXT_item_ether_num], Event.Value);
						GfMenuObjUtil::CreateNumberPlugin(ItemRootLayAcc[TXT_item_ether_num_shadow], Event.Value);

						break;
					}
				}

				if (not StartControl(ItemRootLayAcc, GfMenuControlBuilder()
					.Motion("getitem", "fadein")
					.EventObj(MainLayAcc)
					.EventParam(Event.DuplicateIndex + 1)))
				{
					RemoveObject(ItemRootLayAcc);
				}
			}

			break;
		}
		case GfMenuObjEvent_DropItemClose::EventType:
		{
			const GfMenuObjEvent_DropItemClose& Event = InEvent.As<GfMenuObjEvent_DropItemClose>();

			if (ui::ObjAcc ItemRootLayAcc = ui::ObjAcc(MainLayAcc.SearchDuplicatedChild(LAY_item_root, Event.DuplicateIndex)))
			{
				RemoveObject(ItemRootLayAcc);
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
