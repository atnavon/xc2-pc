#include "GfMenuObjHanaCustom.h"

#include "GfBdat_MNU_HanaMode.h"
#include "GfBdat_MNU_HanaSet.h"
#include "GfBdat_MSG_menu_ms.h"
#include "GfDataBlade.h"
#include "GfDataHana.h"
#include "GfGameUtilHana.h"
#include "GfMenuFullscreen.h"
#include "GfMenuHanaAdapter.h"
#include "GfMenuHanaPartsAdapter.h"
#include "GfMenuHanaUtil.h"
#include "GfMenuIdList.h"
#include "GfMenuItemAdapter.h"
#include "GfMenuItemList.h"
#include "GfMenuItemUtil.h"
#include "GfMenuObjCharSelect.h"
#include "GfMenuObjCommonText.h"
#include "GfMenuObjMainMenu.h"
#include "GfMenuObjOperationInfo.h"
#include "GfMenuObjSort.h"
#include "GfMenuObjUtil.h"
#include "GfMenuReference.h"
#include "GfMenuReferenceItem.h"
#include "GfMenuReferenceNumber.h"
#include "GfSaveData.h"
#include "UIO_mnu091_hana_main2.h"

#include "bdat/Sheet.h"

#include "ui/ControlCursorColor.h"
#include "ui/ObjImage.h"
#include "ui/SelectObjList.h"
#include "ui/Util.h"

GfMenuObjHanaCustom::GfMenuObjHanaCustom(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
{
}

GfMenuObjHanaCustom::~GfMenuObjHanaCustom()
{
}

void GfMenuObjHanaCustom::Initialize()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	CreateListener<MainListener>(this, MainLayAcc);
	AttachExternalCall(GfMenuCallContextType_HanaCustom, MainLayAcc);
	CreateListener<PartsListListener>(this, RootAcc[LAY_parts_window]);
	CreateListener<ItemListListener>(this, RootAcc[LAY_sub_window]);
	CreateListener<PlanListener>(this, RootAcc[LAY_hana_main]);
	CreateListener<EquipListListener>(this, RootAcc[LAY_equip_list]);

	ItemList <<= GfMenuItemList::Create(MM_TAG_CALL());
	ItemObjList <<= ui::SelectObjList::Create(MM_TAG_CALL(), GfMem_Program);
	PartsIdList <<= GfMenuIdList::Create(MM_TAG_CALL());

	ui::ListInfoParams PartsIdListParams;

	PartsIdListParams.PageRowSize = 12;
	PartsIdListParams.PageColumnSize = 1;
	PartsIdListParams.bPageScroll = true;

	PartsIdList->Initialize(GfMem_Program, PartsIdListParams);

	PartsObjList <<= ui::SelectObjList::Create(MM_TAG_CALL(), GfMem_Program);
	CallContext <<= GfMenuCallContext::Create(MM_TAG_CALL());
	SelectedItemRef <<= GfMenuReferenceItem::Create(MM_TAG_CALL());

	ui::ListInfoParams SlotListParams;

	SlotListParams.PageRowSize = 3;
	SlotListParams.PageColumnSize = 1;
	SlotListParams.bPageScroll = true;

	for (uint32 i = 0; i < SlotLists.GetSize(); ++i)
	{
		SlotLists[i] <<= GfMenuIdList::Create(MM_TAG_CALL());
		SlotLists[i]->Initialize(GfMem_Program, SlotListParams);
	}

	SelectedPartsRef <<= GfMenuReferenceNumber::Create(MM_TAG_CALL());
	SelectedPartsRef->SetValue(0);

	DisableInput(RootAcc[LAY_parts_window]);
	DisableInput(RootAcc[LAY_sub_window]);

	GfMenuObj::Initialize();
}

void GfMenuObjHanaCustom::SetupMain(ui::ObjAcc InMainLayAcc)
{
	GfMenuHanaAdapter::CreateFromReferenceIndex(InMainLayAcc[TXT_hplist_etnum], GfMenuHanaAdapterMode_Num_Crystal, 0, true);
}

void GfMenuObjHanaCustom::SetupPartsList(ui::ObjAcc InPartsLayAcc)
{
	static constexpr const char* SlotNames[] =
	{
		"parts_category_one_S18_L1C12",
		"parts_category_two_S18_L1C12",
		"parts_category_three_S18_L1C12",
	};

	PartsObjList->Clear();
	PartsObjList->PickupObj(InPartsLayAcc, LAY_hplist_tag$);

	for (uint32 i = 0; i < MNU_HanaMode->GetRowCount(); ++i)
	{
		uint32 PartsId = MNU_HanaMode_BASE_SET(MNU_HanaMode->GetFirstRowId() + i);

		if (not PartsId)
		{
			continue;
		}

		uint32 SlotCount = GetSlotCount(PartsId);
		ui::ObjAcc NameTxtAcc = InPartsLayAcc[TXT_partsname$(i)];

		GfMenuHanaPartsAdapter::Create(NameTxtAcc, GfMenuHanaPartsAdapterMode_Text_Name, PartsId, false);

		NameTxtAcc.SetPositionCenter(mm::Recti16::GetCenter(InPartsLayAcc.GetLayoutRect(SlotNames[SlotCount - 1])));

		for (uint32 j = 0; j < 3; ++j)
		{
			ui::ObjAcc IconAcc = InPartsLayAcc[IMG_partsicon$((i + 1) * 100 + j)];
			ui::ObjAcc BaseAcc = InPartsLayAcc[IMG_partsbase$((i + 1) * 100 + j)];
			uint32 SlotPartsId = j < SlotCount ? (PartsId + j) : 0;

			if (GfMenuHanaAdapter* Adapter = GfMenuHanaAdapter::CreateFromReferenceIndex(IconAcc, GfMenuHanaAdapterMode_Img_Equip, 0, false))
			{
				Adapter->SetPartsId(SlotPartsId);
			}

			if (GfMenuHanaAdapter* Adapter = GfMenuHanaAdapter::CreateFromReferenceIndex(IconAcc, GfMenuHanaAdapterMode_Col_Equip, 0, true))
			{
				Adapter->SetPartsId(SlotPartsId);
			}

			if (GfMenuHanaAdapter* Adapter = GfMenuHanaAdapter::CreateFromReferenceIndex(BaseAcc, GfMenuHanaAdapterMode_Img_PartsExpand, 0, true))
			{
				Adapter->SetPartsId(SlotPartsId);
			}
		}
	}

	GfMenuHanaPartsAdapter::CreateFromList(InPartsLayAcc[IMG_hp_partsinfo_icon], GfMenuHanaPartsAdapterMode_Img_Icon, PartsIdList, NO_INDEX, false);
	GfMenuHanaPartsAdapter::CreateFromList(InPartsLayAcc[TXT_hp_partsinfo_cate_name], GfMenuHanaPartsAdapterMode_Text_Name, PartsIdList, NO_INDEX, false);
	GfMenuItemAdapter::CreateFromReference(InPartsLayAcc[TXT_hp_partsinfo_name], GfMenuItemAdapterMode_Text_Name, SelectedItemRef, false);
	GfMenuItemAdapter::CreateFromReference(InPartsLayAcc[TXT_parts_ennum$02], GfMenuItemAdapterMode_Num_HanaUseEnergy, SelectedItemRef, false);
	GfMenuItemAdapter::CreateFromReference(InPartsLayAcc[TXT_sparts_etxt$02], GfMenuItemAdapterMode_Text_Caption, SelectedItemRef, false);
	GfMenuItemAdapter::CreateFromReference(InPartsLayAcc[TXT_ptrl_name$02], GfMenuItemAdapterMode_Text_HanaRoleText, SelectedItemRef, false);
	GfMenuItemAdapter::CreateFromReference(InPartsLayAcc[TXT_ptsp_num$02], GfMenuItemAdapterMode_Num_HanaRoleRevise, SelectedItemRef, false);
	GfMenuItemAdapter::CreateFromReference(InPartsLayAcc[TXT_ptpdf_num$02], GfMenuItemAdapterMode_Num_HanaRolePhysicalArmor, SelectedItemRef, false);
	GfMenuItemAdapter::CreateFromReference(InPartsLayAcc[TXT_ptedf_num$02], GfMenuItemAdapterMode_Num_HanaRoleEtherArmor, SelectedItemRef, false);
	GfMenuHanaAdapter::CreateFromReferenceIndex(InPartsLayAcc[TXT_parts_ennum$03], GfMenuHanaAdapterMode_Num_MaxPower, 0, true);

	if (GfMenuItemAdapter* Adapter = GfMenuItemAdapter::CreateFromReference(InPartsLayAcc[TXT_ptsp_id_hpmax$02], GfMenuItemAdapterMode_Disp_HanaRoleRevise, SelectedItemRef, false))
	{
		Adapter->SetIndex(0);
	}

	if (GfMenuItemAdapter* Adapter = GfMenuItemAdapter::CreateFromReference(InPartsLayAcc[TXT_ptsp_id_str$02], GfMenuItemAdapterMode_Disp_HanaRoleRevise, SelectedItemRef, false))
	{
		Adapter->SetIndex(1);
	}

	if (GfMenuItemAdapter* Adapter = GfMenuItemAdapter::CreateFromReference(InPartsLayAcc[TXT_ptsp_id_ether$02], GfMenuItemAdapterMode_Disp_HanaRoleRevise, SelectedItemRef, false))
	{
		Adapter->SetIndex(2);
	}

	if (GfMenuItemAdapter* Adapter = GfMenuItemAdapter::CreateFromReference(InPartsLayAcc[TXT_ptsp_id_dex$02], GfMenuItemAdapterMode_Disp_HanaRoleRevise, SelectedItemRef, false))
	{
		Adapter->SetIndex(3);
	}

	if (GfMenuItemAdapter* Adapter = GfMenuItemAdapter::CreateFromReference(InPartsLayAcc[TXT_ptsp_id_agi$02], GfMenuItemAdapterMode_Disp_HanaRoleRevise, SelectedItemRef, false))
	{
		Adapter->SetIndex(4);
	}

	if (GfMenuItemAdapter* Adapter = GfMenuItemAdapter::CreateFromReference(InPartsLayAcc[TXT_ptsp_id_luck$02], GfMenuItemAdapterMode_Disp_HanaRoleRevise, SelectedItemRef, false))
	{
		Adapter->SetIndex(5);
	}
}

void GfMenuObjHanaCustom::SetupItemList(ui::ObjAcc InItemListLayAcc)
{
	for (uint32 i = 0; i < ItemObjList->GetSize(); ++i)
	{
		GfMenuItemAdapter::CreateFromList(InItemListLayAcc[TXT_sbpartsname$(i)], GfMenuItemAdapterMode_Text_Name, ItemList, i, false);
		GfMenuItemAdapter::CreateFromList(InItemListLayAcc[IMG_sbpartsicon$(i)], GfMenuItemAdapterMode_Img_IconAll, ItemList, i, false);
	}
}

void GfMenuObjHanaCustom::SetupItemInfo(ui::ObjAcc InItemInfoLayAcc)
{
	GfMenuItemAdapter::CreateFromList(InItemInfoLayAcc[TXT_parts_ennum$01], GfMenuItemAdapterMode_Num_HanaUseEnergy, ItemList, NO_INDEX, false);
	GfMenuItemAdapter::CreateFromList(InItemInfoLayAcc[TXT_sparts_etxt$01], GfMenuItemAdapterMode_Text_Caption, ItemList, NO_INDEX, false);
	GfMenuItemAdapter::CreateFromList(InItemInfoLayAcc[TXT_ptpdf_num$01], GfMenuItemAdapterMode_Num_HanaRolePhysicalArmor, ItemList, NO_INDEX, false);
	GfMenuItemAdapter::CreateFromList(InItemInfoLayAcc[TXT_ptedf_num$01], GfMenuItemAdapterMode_Num_HanaRoleEtherArmor, ItemList, NO_INDEX, false);
	GfMenuItemAdapter::CreateFromList(InItemInfoLayAcc[TXT_ptsp_num$01], GfMenuItemAdapterMode_Num_HanaRoleRevise, ItemList, NO_INDEX, false);
	GfMenuItemAdapter::CreateFromList(InItemInfoLayAcc[TXT_ptrl_name$01], GfMenuItemAdapterMode_Text_HanaRoleText, ItemList, NO_INDEX, false);

	if (GfMenuItemAdapter* Adapter = GfMenuItemAdapter::CreateFromList(InItemInfoLayAcc[TXT_ptsp_id_hpmax$01], GfMenuItemAdapterMode_Disp_HanaRoleRevise, ItemList, NO_INDEX, false))
	{
		Adapter->SetIndex(0);
	}

	if (GfMenuItemAdapter* Adapter = GfMenuItemAdapter::CreateFromList(InItemInfoLayAcc[TXT_ptsp_id_str$01], GfMenuItemAdapterMode_Disp_HanaRoleRevise, ItemList, NO_INDEX, false))
	{
		Adapter->SetIndex(1);
	}

	if (GfMenuItemAdapter* Adapter = GfMenuItemAdapter::CreateFromList(InItemInfoLayAcc[TXT_ptsp_id_ether$01], GfMenuItemAdapterMode_Disp_HanaRoleRevise, ItemList, NO_INDEX, false))
	{
		Adapter->SetIndex(2);
	}

	if (GfMenuItemAdapter* Adapter = GfMenuItemAdapter::CreateFromList(InItemInfoLayAcc[TXT_ptsp_id_dex$01], GfMenuItemAdapterMode_Disp_HanaRoleRevise, ItemList, NO_INDEX, false))
	{
		Adapter->SetIndex(3);
	}

	if (GfMenuItemAdapter* Adapter = GfMenuItemAdapter::CreateFromList(InItemInfoLayAcc[TXT_ptsp_id_agi$01], GfMenuItemAdapterMode_Disp_HanaRoleRevise, ItemList, NO_INDEX, false))
	{
		Adapter->SetIndex(4);
	}

	if (GfMenuItemAdapter* Adapter = GfMenuItemAdapter::CreateFromList(InItemInfoLayAcc[TXT_ptsp_id_luck$01], GfMenuItemAdapterMode_Disp_HanaRoleRevise, ItemList, NO_INDEX, false))
	{
		Adapter->SetIndex(5);
	}
}

void GfMenuObjHanaCustom::SetupItemInfo2(ui::ObjAcc InItemInfoLayAcc, uint32 InBladeId)
{
	if (GfMenuHanaPartsAdapter* Adapter = GfMenuHanaPartsAdapter::CreateFromReference(InItemInfoLayAcc[TXT_ndetl_num], GfMenuHanaPartsAdapterMode_Num_NeedCrystal, SelectedPartsRef, true))
	{
		Adapter->BladeId = InBladeId;
	}
}

void GfMenuObjHanaCustom::SetupPlan(ui::ObjAcc InPlanLayAcc)
{
	GfMenuHanaAdapter::CreateFromReferenceIndex(InPlanLayAcc[TXT_hn_enu_num], GfMenuHanaAdapterMode_Num_EquipPower, 0, true);
	GfMenuHanaAdapter::CreateFromReferenceIndex(InPlanLayAcc[TXT_hn_enu_max], GfMenuHanaAdapterMode_Num_MaxPower, 0, true);

	if (GfMenuHanaAdapter* Adapter = GfMenuHanaAdapter::CreateFromReferenceIndex(InPlanLayAcc[IMG_hn_gauge], GfMenuHanaAdapterMode_Num_EquipPower, 0, true))
	{
		Adapter->SetNumberInterpolateMode(0.2f);
	}

	InPlanLayAcc[IMG_hn_gauge].SetGaugeMode(ui::ImageGaugeMode_Up);

	GfMenuHanaAdapter::CreateFromReferenceIndex(InPlanLayAcc[TXT_hn_rol], GfMenuHanaAdapterMode_Text_Role, 0, true);
	GfMenuHanaAdapter::CreateFromReferenceIndex(InPlanLayAcc[IMG_hn_elml], GfMenuHanaAdapterMode_Img_Attribute, 0, true);
	GfMenuHanaAdapter::CreateFromReferenceIndex(InPlanLayAcc[IMG_hana], GfMenuHanaAdapterMode_Img_Bustup, 0, false);
}

void GfMenuObjHanaCustom::RefreshPartsList(ui::ObjAcc InPartsLayAcc)
{
	for (uint32 i = 0; i < MNU_HanaMode->GetRowCount(); ++i)
	{
		uint32 PartsId = MNU_HanaMode_BASE_SET(MNU_HanaMode->GetFirstRowId() + i);

		if (PartsId)
		{
			uint32 SlotCount = GetSlotCount(PartsId);
			uint32 EquipCount = GetEquipSlot(PartsId);
			mm::Str32 AnimationName = EquipCount ? mm::Str32::Format("icon_%d_set", SlotCount) : mm::Str32::Format("icon_%d", SlotCount);

			InPartsLayAcc[IMG_parts_base$(i)].StartAnimation(AnimationName, false);
		}
	}
}

void GfMenuObjHanaCustom::RefreshEquipList(ui::ObjAcc InEquipLayAcc, uint32 InBladeId)
{
	for (uint32 i = 0; i < 14; ++i)
	{
		InEquipLayAcc[IMG_equip_list_icon$(i)].SetDisp(false);
		InEquipLayAcc[TXT_equip_list_cate_name$(i)].SetDisp(false);
		InEquipLayAcc[TXT_equip_list_name$(i)].SetDisp(false);
	}

	const GfHanaEquipData& EquipData = GfDataHana::GetHanaEquipData(InBladeId);
	uint32 DisplayIndex = 0;

	if (RefreshEquipListSub(InEquipLayAcc, GfMenuHanaPartsId_Role, EquipData.RoleItemId, DisplayIndex))
	{
		DisplayIndex++;
	}

	if (RefreshEquipListSub(InEquipLayAcc, GfMenuHanaPartsId_Attribute, EquipData.AttributeItemId, DisplayIndex))
	{
		DisplayIndex++;
	}

	for (uint32 i = 0; i < GF_HANA_SUPPORT_ARTS_MAX; ++i)
	{
		if (RefreshEquipListSub(InEquipLayAcc, GfMenuHanaPartsId_SupportArt1 + i, EquipData.SupportArts[i].ItemId, DisplayIndex))
		{
			DisplayIndex++;
		}
	}

	for (uint32 i = 0; i < GF_HANA_SKILL_MAX; ++i)
	{
		if (RefreshEquipListSub(InEquipLayAcc, GfMenuHanaPartsId_Skill1 + i, EquipData.SkillItemIds[i], DisplayIndex))
		{
			DisplayIndex++;
		}
	}

	for (uint32 i = 0; i < GF_HANA_ARTS_ENHANCE_MAX; ++i)
	{
		if (RefreshEquipListSub(InEquipLayAcc, GfMenuHanaPartsId_ArtsEnhance1 + i, EquipData.ArtsEnhance[i].ItemId, DisplayIndex))
		{
			DisplayIndex++;
		}
	}

	for (uint32 i = 0; i < GF_HANA_SKILL_EX_MAX; ++i)
	{
		if (RefreshEquipListSub(InEquipLayAcc, GfMenuHanaPartsId_SkillEx1 + i, EquipData.SkillExItemIds[i], DisplayIndex))
		{
			DisplayIndex++;
		}
	}
}

bool GfMenuObjHanaCustom::RefreshEquipListSub(ui::ObjAcc InEquipLayAcc, uint32 InPartsId, uint32 InItemId, uint32 InDisplayIndex)
{
	if (not InItemId)
	{
		return false;
	}

	static constexpr GfItemType ItemTypes[] =
	{
		GfItemType_None,
		GfItemType_HanaRole,
		GfItemType_HanaAttribute,
		GfItemType_HanaSupportArt,
		GfItemType_HanaSupportArt,
		GfItemType_HanaSupportArt,
		GfItemType_HanaSkill,
		GfItemType_HanaSkill,
		GfItemType_HanaSkill,
		GfItemType_HanaArtsEnhance,
		GfItemType_HanaArtsEnhance,
		GfItemType_HanaArtsEnhance,
		GfItemType_HanaSkill,
		GfItemType_HanaSkill,
		GfItemType_HanaSkill,
	};

	ui::ObjAcc IconAcc = InEquipLayAcc[IMG_equip_list_icon$(InDisplayIndex)];

	IconAcc.SetDisp(true);
	IconAcc.SetImageIndex(MNU_HanaSet_icon(InPartsId));

	ui::ObjAcc CategoryTxtAcc = InEquipLayAcc[TXT_equip_list_cate_name$(InDisplayIndex)];

	CategoryTxtAcc.SetDisp(true);
	CategoryTxtAcc.SetText(ui::Str(menu_ms, MNU_HanaSet_name(InPartsId)));

	ui::ObjAcc NameTxtAcc = InEquipLayAcc[TXT_equip_list_name$(InDisplayIndex)];

	NameTxtAcc.SetDisp(true);
	NameTxtAcc.SetText(GfMenuItemUtil::GetItemName(ItemTypes[InPartsId], InItemId));

	return true;
}

void GfMenuObjHanaCustom::RefreshItemInfo(ui::ObjAcc InItemInfoLayAcc, uint32 InPartsId, uint32 InDisplayIndex)
{
	InItemInfoLayAcc[LAY_ptinfo02$(InDisplayIndex)].SetDisp(InPartsId and not mm::OneOf(InPartsId, GfMenuHanaPartsId_Role, GfMenuHanaPartsId_Power));
	InItemInfoLayAcc[LAY_ptinfo03$(InDisplayIndex)].SetDisp(InPartsId == GfMenuHanaPartsId_Role);
}

void GfMenuObjHanaCustom::RefreshItemList(uint32 InPartsId)
{
	uint32 BladeId = GfMenuReference::GetBlade(0);

	for (uint32 i = 0; i < ItemObjList->GetSize(); ++i)
	{
		const GfMenuItemInfo& ItemInfo = ItemList->GetContents(i, true);
		ui::ObjAcc ItemLayAcc(ItemObjList->GetObj(i));
		GfHanaResult Result;

		ItemLayAcc[TXT_sbpartsname$(i)].SetColor(GfMenuHanaUtil::IsEquipParts(BladeId, InPartsId, ItemInfo.Id, Result) ? "txt_normal2" : "txt_disable");

		uint32 EquipBladeId = GfMenuItemUtil::SearchEquipHanaParts(InPartsId, ItemInfo.Id, ItemInfo.Handle);
		ui::ObjAcc EquipTxtAcc = ItemLayAcc[TXT_sbpartsuse$(i)];

		EquipTxtAcc.SetDisp(EquipBladeId != 0);

		if (EquipBladeId)
		{
			EquipTxtAcc.SetText(GfDataBlade::GetName(EquipBladeId));
			EquipTxtAcc.SetColor(EquipBladeId == BladeId ? "txt_normal" : "txt_disable");
		}
	}
}

void GfMenuObjHanaCustom::UpdatePartsList(ui::ObjAcc InPartsLayAcc)
{
	uint32 BladeId = GfMenuReference::GetBlade(0);

	PartsIdList->Clear();

	if (not GfDataHana::IsValid(BladeId))
	{
		return;
	}

	for (auto& SlotList : SlotLists)
	{
		SlotList->Clear();
	}

	for (uint32 i = 0; i < MNU_HanaMode->GetRowCount(); ++i)
	{
		uint32 RowId = MNU_HanaMode->GetFirstRowId() + i;
		uint32 PartsId = 0;

		switch (BladeId)
		{
			case GfBladeId_HanaJS:
				PartsId = MNU_HanaMode_JS_SET(RowId);
				break;
			case GfBladeId_HanaJK:
				PartsId = MNU_HanaMode_JK_SET(RowId);
				break;
			case GfBladeId_HanaJD:
				PartsId = MNU_HanaMode_JD_SET(RowId);
				break;
		}

		switch (PartsId)
		{
			case GfMenuHanaPartsId_Role:
			case GfMenuHanaPartsId_Attribute:
			case GfMenuHanaPartsId_SupportArt1:
			case GfMenuHanaPartsId_Skill1:
			case GfMenuHanaPartsId_ArtsEnhance1:
			case GfMenuHanaPartsId_SkillEx1:
			case GfMenuHanaPartsId_Power:
			{
				SlotLists[PartsIdList->GetSize()]->AddId(PartsId);
				PartsIdList->AddId(PartsId);

				break;
			}
			case GfMenuHanaPartsId_SupportArt2:
			case GfMenuHanaPartsId_SupportArt3:
			{
				SlotLists[SearchIdList(GfMenuHanaPartsId_SupportArt1)]->AddId(PartsId);

				break;
			}
			case GfMenuHanaPartsId_Skill2:
			case GfMenuHanaPartsId_Skill3:
			{
				SlotLists[SearchIdList(GfMenuHanaPartsId_Skill1)]->AddId(PartsId);

				break;
			}
			case GfMenuHanaPartsId_ArtsEnhance2:
			case GfMenuHanaPartsId_ArtsEnhance3:
			{
				SlotLists[SearchIdList(GfMenuHanaPartsId_ArtsEnhance1)]->AddId(PartsId);

				break;
			}
			case GfMenuHanaPartsId_SkillEx2:
			case GfMenuHanaPartsId_SkillEx3:
			{
				SlotLists[SearchIdList(GfMenuHanaPartsId_SkillEx1)]->AddId(PartsId);

				break;
			}
		}
	}
}

void GfMenuObjHanaCustom::UpdateItemList(GfItemType InType)
{
	ItemList->Clear();

	GfMenuItemListBoxParams ItemListParams;

	ItemListParams.PageRowSize = 9;
	ItemListParams.PageColumnSize = 1;
	ItemListParams.bPageScroll = true;
	ItemListParams.Type = InType;
	ItemListParams.bEmptyStack = true;

	ItemList->SetupFromBox(ItemListParams);
}

void GfMenuObjHanaCustom::GetEquipItem(uint32 InBladeId, uint32 InPartsId, GfMenuItemInfo& OutItemInfo)
{
	GfHanaEquipData EquipData;

	GfGameUtilHana::GetEquip(EquipData, InBladeId);

	switch (InPartsId)
	{
		case GfMenuHanaPartsId_Role:
			OutItemInfo.Type = GfItemType_HanaRole;
			OutItemInfo.Id = EquipData.RoleItemId;
			break;
		case GfMenuHanaPartsId_Attribute:
			OutItemInfo.Type = GfItemType_HanaAttribute;
			OutItemInfo.Id = EquipData.AttributeItemId;
			break;
		case GfMenuHanaPartsId_SupportArt1:
		case GfMenuHanaPartsId_SupportArt2:
		case GfMenuHanaPartsId_SupportArt3:
			OutItemInfo.Type = GfItemType_HanaSupportArt;
			OutItemInfo.Id = EquipData.SupportArts[InPartsId - GfMenuHanaPartsId_SupportArt1].ItemId;
			break;
		case GfMenuHanaPartsId_Skill1:
		case GfMenuHanaPartsId_Skill2:
		case GfMenuHanaPartsId_Skill3:
			OutItemInfo.Type = GfItemType_HanaSkill;
			OutItemInfo.Id = EquipData.SkillItemIds[InPartsId - GfMenuHanaPartsId_Skill1];
			break;
		case GfMenuHanaPartsId_ArtsEnhance1:
		case GfMenuHanaPartsId_ArtsEnhance2:
		case GfMenuHanaPartsId_ArtsEnhance3:
			OutItemInfo.Type = GfItemType_HanaArtsEnhance;
			OutItemInfo.Id = EquipData.ArtsEnhance[InPartsId - GfMenuHanaPartsId_ArtsEnhance1].ItemId;
			break;
		case GfMenuHanaPartsId_SkillEx1:
		case GfMenuHanaPartsId_SkillEx2:
		case GfMenuHanaPartsId_SkillEx3:
			OutItemInfo.Type = GfItemType_HanaSkill;
			OutItemInfo.Id = EquipData.SkillExItemIds[InPartsId - GfMenuHanaPartsId_SkillEx1];
			break;
		default:
			OutItemInfo.Type = GfItemType_None;
			OutItemInfo.Id = 0;
			break;
	}
}

bool GfMenuObjHanaCustom::IsExpand(uint32 InBladeId, uint32 InPartsId)
{
	if (InPartsId == GfMenuHanaPartsId_Power)
	{
		return true;
	}
	else if (IsExpandParts(InPartsId))
	{
		GfHanaResult Result;

		if (IsExpandCircuit(InBladeId, InPartsId, Result))
		{
			return true;
		}

		if (mm::OneOf(Result, GfHanaResult_NotEnoughCrystals, GfHanaResult_RankLimit, GfHanaResult_CircuitClosed))
		{
			return true;
		}
	}

	return false;
}

bool GfMenuObjHanaCustom::IsExpandParts(uint32 InPartsId)
{
	return mm::Math::IsWithin(InPartsId, GfMenuHanaPartsId_ArtsEnhance1, GfMenuHanaPartsId_SkillEx3);
}

bool GfMenuObjHanaCustom::IsExpandCircuit(uint32 InBladeId, uint32 InPartsId, GfHanaResult& OutResult)
{
	switch (InPartsId)
	{
		case GfMenuHanaPartsId_ArtsEnhance1:
		case GfMenuHanaPartsId_ArtsEnhance2:
		case GfMenuHanaPartsId_ArtsEnhance3:
		{
			uint32 Index = InPartsId - GfMenuHanaPartsId_ArtsEnhance1;

			OutResult = GfGameUtilHana::IsOpenArtsEnhanceCircuit(InBladeId, Index);

			if (OutResult != GfHanaResult_CircuitClosed)
			{
				return false;
			}

			if (GfGameUtilHana::GetCrystalForOpenArtsEnhanceCircuit(InBladeId, Index) > GfDataHana::GetCrystal())
			{
				OutResult = GfHanaResult_NotEnoughCrystals;

				return false;
			}

			return true;
		}
		case GfMenuHanaPartsId_SkillEx1:
		case GfMenuHanaPartsId_SkillEx2:
		case GfMenuHanaPartsId_SkillEx3:
		{
			uint32 Index = InPartsId - GfMenuHanaPartsId_SkillEx1;

			OutResult = GfGameUtilHana::IsOpenSkillCircuit(InBladeId, Index);

			if (OutResult != GfHanaResult_CircuitClosed)
			{
				return false;
			}

			if (GfGameUtilHana::GetCrystalForOpenSkillCircuit(InBladeId, Index) > GfDataHana::GetCrystal())
			{
				OutResult = GfHanaResult_NotEnoughCrystals;

				return false;
			}

			return true;
		}
		case GfMenuHanaPartsId_Power:
		{
			uint32 Rank = GfGameUtilHana::GetPowerRank(InBladeId);

			if (Rank >= GF_HANA_POWER_RANK_MAX)
			{
				OutResult = GfHanaResult_RankLimit;

				return false;
			}

			OutResult = GfGameUtilHana::IsExecPowerRankup(InBladeId, Rank + 1);

			return OutResult == GfHanaResult_OK;
		}
		default:
		{
			return false;
		}
	}
}

void GfMenuObjHanaCustom::RemoveParts(uint32 InBladeId, uint32 InPartsId)
{
	switch (InPartsId)
	{
		case GfMenuHanaPartsId_SupportArt1:
		case GfMenuHanaPartsId_SupportArt2:
		case GfMenuHanaPartsId_SupportArt3:
			GfGameUtilHana::ExecEquipSupportArtsParts(InBladeId, 0, GfItemHandle(), InPartsId - GfMenuHanaPartsId_SupportArt1);
			break;
		case GfMenuHanaPartsId_Skill1:
		case GfMenuHanaPartsId_Skill2:
		case GfMenuHanaPartsId_Skill3:
			GfGameUtilHana::ExecEquipSkillParts(InBladeId, 0, GfItemHandle(), InPartsId - GfMenuHanaPartsId_Skill1);
			break;
		case GfMenuHanaPartsId_ArtsEnhance1:
		case GfMenuHanaPartsId_ArtsEnhance2:
		case GfMenuHanaPartsId_ArtsEnhance3:
			GfGameUtilHana::ExecEquipArtsEnhanceParts(InBladeId, 0, GfItemHandle(), InPartsId - GfMenuHanaPartsId_ArtsEnhance1);
			break;
		case GfMenuHanaPartsId_SkillEx1:
		case GfMenuHanaPartsId_SkillEx2:
		case GfMenuHanaPartsId_SkillEx3:
			GfGameUtilHana::ExecEquipSkillExParts(InBladeId, 0, GfItemHandle(), InPartsId - GfMenuHanaPartsId_SkillEx1);
			break;
	}
}

void GfMenuObjHanaCustom::ExpandCircuit(uint32 InBladeId, uint32 InPartsId)
{
	switch (InPartsId)
	{
		case GfMenuHanaPartsId_ArtsEnhance1:
		case GfMenuHanaPartsId_ArtsEnhance2:
		case GfMenuHanaPartsId_ArtsEnhance3:
			GfGameUtilHana::OpenArtsEnhanceCircuit(InBladeId, InPartsId - GfMenuHanaPartsId_ArtsEnhance1);
			break;
		case GfMenuHanaPartsId_SkillEx1:
		case GfMenuHanaPartsId_SkillEx2:
		case GfMenuHanaPartsId_SkillEx3:
			GfGameUtilHana::OpenSkillCircuit(InBladeId, InPartsId - GfMenuHanaPartsId_SkillEx1);
			break;
		case GfMenuHanaPartsId_Power:
			GfGameUtilHana::ExecPowerRankup(InBladeId, GfGameUtilHana::GetPowerRank(InBladeId) + 1);
			break;
	}
}

void GfMenuObjHanaCustom::EquipParts(uint32 InBladeId, uint32 InPartsId, uint32 InItemId, GfItemHandle InItemHandle)
{
	switch (InPartsId)
	{
		case GfMenuHanaPartsId_Role:
			GfGameUtilHana::ExecEquipRoleParts(InBladeId, InItemId, InItemHandle);
			break;
		case GfMenuHanaPartsId_Attribute:
			GfGameUtilHana::ExecEquipAttributeParts(InBladeId, InItemId, InItemHandle);
			break;
		case GfMenuHanaPartsId_SupportArt1:
		case GfMenuHanaPartsId_SupportArt2:
		case GfMenuHanaPartsId_SupportArt3:
			GfGameUtilHana::ExecEquipSupportArtsParts(InBladeId, InItemId, InItemHandle, InPartsId - GfMenuHanaPartsId_SupportArt1);
			break;
		case GfMenuHanaPartsId_Skill1:
		case GfMenuHanaPartsId_Skill2:
		case GfMenuHanaPartsId_Skill3:
			GfGameUtilHana::ExecEquipSkillParts(InBladeId, InItemId, InItemHandle, InPartsId - GfMenuHanaPartsId_Skill1);
			break;
		case GfMenuHanaPartsId_ArtsEnhance1:
		case GfMenuHanaPartsId_ArtsEnhance2:
		case GfMenuHanaPartsId_ArtsEnhance3:
			GfGameUtilHana::ExecEquipArtsEnhanceParts(InBladeId, InItemId, InItemHandle, InPartsId - GfMenuHanaPartsId_ArtsEnhance1);
			break;
		case GfMenuHanaPartsId_SkillEx1:
		case GfMenuHanaPartsId_SkillEx2:
		case GfMenuHanaPartsId_SkillEx3:
			GfGameUtilHana::ExecEquipSkillExParts(InBladeId, InItemId, InItemHandle, InPartsId - GfMenuHanaPartsId_SkillEx1);
			break;
	}
}

uint32 GfMenuObjHanaCustom::GetSlotCount(uint32 InPartsId)
{
	for (const auto& SlotList : SlotLists)
	{
		if (SlotList->GetId(0) == InPartsId)
		{
			return SlotList->GetSize();
		}
	}

	return 0;
}

uint32 GfMenuObjHanaCustom::GetEquipSlot(uint32 InPartsId)
{
	if (mm::OneOf(InPartsId, GfMenuHanaPartsId_Role, GfMenuHanaPartsId_Attribute, GfMenuHanaPartsId_Power))
	{
		return 1;
	}

	const GfHanaEquipData& EquipData = GfDataHana::GetHanaEquipData(GfMenuReference::GetBlade(0));
	uint32 Count = 0;

	if (InPartsId == GfMenuHanaPartsId_SupportArt1)
	{
		for (uint32 i = 0; i < GF_HANA_SUPPORT_ARTS_MAX; ++i)
		{
			Count += EquipData.SupportArts[i].ItemId != 0;
		}
	}

	if (InPartsId == GfMenuHanaPartsId_Skill1)
	{
		for (uint32 i = 0; i < GF_HANA_SKILL_MAX; ++i)
		{
			Count += EquipData.SkillItemIds[i] != 0;
		}
	}

	if (InPartsId == GfMenuHanaPartsId_ArtsEnhance1)
	{
		for (uint32 i = 0; i < GF_HANA_ARTS_ENHANCE_MAX; ++i)
		{
			Count += EquipData.ArtsEnhance[i].ItemId != 0;
		}
	}

	if (InPartsId == GfMenuHanaPartsId_SkillEx1)
	{
		for (uint32 i = 0; i < GF_HANA_SKILL_EX_MAX; ++i)
		{
			Count += EquipData.SkillExItemIds[i] != 0;
		}
	}

	return Count;
}

uint32 GfMenuObjHanaCustom::SearchIdList(uint32 InId)
{
	for (uint32 i = 0; i < PartsIdList->GetSize(); ++i)
	{
		if (PartsIdList->GetId(i) == InId)
		{
			return i;
		}
	}

	return NO_INDEX;
}

uint32 GfMenuObjHanaCustom::GetPartsId() const
{
	return PartsIdList->GetSelectId() + SelectSlotIndex;
}

void GfMenuObjHanaCustom::MainListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MainLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			This->SetupMain(MainLayAcc);

			GfMenuObjOperationInfo::SetGuideText(GfMenuOperationGuideId_CustomizeHana, GfMenuOperationInfoGuideType_MainMenu);
			GfMenuObjMainMenu::SetSubIndexText(GfMenuMainSubContentsId_HanaCustom);
			GfMenuObjMainMenu::CloseCharChange();

			SetCommonFadeIn(MainLayAcc, GfMenuCommonFadeType_Alpha, 1);

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 2)
			{
				MainLayAcc.SetDisp(false);
				MainLayAcc.SetTerm();

				GfMenuObjCharSelect::ReturnSubMenu();

				ReturnFSLayer(This->RootAcc, GfMenuFullscreen::GetLayerIndex(This->LayerId));
			}

			break;
		}
		case GfMenuObjEvent_Open::EventType:
		{
			MainLayAcc.SetDisp(true);

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			SetCommonFadeOut(MainLayAcc, GfMenuCommonFadeType_Alpha, 2);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjHanaCustom::PartsListListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc PartsLayAcc(InObjHandle);
	uint32 BladeId = GfMenuReference::GetBlade(0);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			This->UpdatePartsList(PartsLayAcc);
			This->SetupPartsList(PartsLayAcc);
			This->RefreshPartsList(PartsLayAcc);

			SetupInputSelect(PartsLayAcc, 0, This->SlotLists.GetSize());
			SendEvent(PartsLayAcc, GfMenuObjEvent_HanaCustomEnable());

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();

			This->PartsIdList->SetIndex(Event.Index);

			uint32 Index = This->PartsIdList->GetIndex(true);
			uint32 SlotCount = This->SlotLists[Index]->GetSize();

			This->SelectSlotIndex = mm::Math::Min(This->SelectSlotIndex, SlotCount - 1);

			ui::ObjAcc SlotLayAcc = PartsLayAcc[LAY_parts$((Index + 1) * 100 + This->SelectSlotIndex)];

			ui::Util::DockObj(PartsLayAcc[IMG_parts_cursor], SlotLayAcc, ui::DockMode_Center, true);

			uint32 PartsId = This->GetPartsId();
			GfMenuItemInfo ItemInfo;

			This->GetEquipItem(BladeId, PartsId, ItemInfo);

			This->SelectedItemRef->SetItemInfo(ItemInfo);

			This->RefreshItemInfo(This->RootAcc[LAY_parts_window], PartsId, 1);

			PartsLayAcc[TXT_hp_partsinfo_index].SetDisp(PartsId != GfMenuHanaPartsId_Power);
			PartsLayAcc[TXT_hp_partsinfo_index2].SetDisp(PartsId == GfMenuHanaPartsId_Power);
			PartsLayAcc[LAY_head_en].SetDisp(PartsId != GfMenuHanaPartsId_Power);
			PartsLayAcc[LAY_head_pow].SetDisp(PartsId == GfMenuHanaPartsId_Power);
			PartsLayAcc[TXT_head_name$01].SetDisp(PartsId != GfMenuHanaPartsId_Power);

			This->SelectedPartsRef->SetValue(PartsId);

			if (Event.PrevIndex != NO_INDEX and Event.Index != Event.PrevIndex)
			{
				GfMenuObjUtil::PlaySeCursor();
			}

			break;
		}
		case ui::ObjEvent_InputAction::EventType:
		{
			const ui::ObjEvent_InputAction& Event = InEvent.As<ui::ObjEvent_InputAction>();

			if (Event.Action == ui::InputActionType_Confirm)
			{
				uint32 PartsId = This->GetPartsId();
				GfHanaResult Result;

				if (This->IsExpand(BladeId, PartsId))
				{
					This->RootAcc[LAY_need_ether].SetDisp(true);

					if (This->IsExpandCircuit(BladeId, PartsId, Result))
					{
						This->CallContextWindowId = PartsId == GfMenuHanaPartsId_Power ? GfMenuCommonWindowId_HanaRaisePower : GfMenuCommonWindowId_HanaExpandSlot;
						This->CallContext->Reset();

						GfMenuObjCommonText::Open(This->CallContext, This->CallContextWindowId, false);

						SetCallContextEventHandler(This->CallContext, PartsLayAcc);
						DisableInput(PartsLayAcc);
					}
					else
					{
						This->CallContextWindowId = 0;
						This->CallContext->Reset();

						GfMenuObjCommonText::OpenError(This->CallContext, Result == GfHanaResult_NotEnoughCrystals ? GfMenuErrorId_NotEnoughCrystals : GfMenuErrorId_PowerAlreadyMax, false);

						SetCallContextEventHandler(This->CallContext, PartsLayAcc);

						GfMenuObjUtil::PlaySeError();
					}

					break;
				}

				if (This->IsExpandParts(PartsId) and not GfMenuHanaUtil::IsOpenCircuit(BladeId, PartsId, Result))
				{
					This->CallContextWindowId = 0;
					This->CallContext->Reset();

					GfMenuObjCommonText::OpenError(This->CallContext, GfMenuErrorId_CircuitClosed, false);
					GfMenuObjUtil::PlaySeError();

					break;
				}

				GfItemType ItemType = GfItemType_None;

				switch (PartsId)
				{
					case GfMenuHanaPartsId_Role:
						ItemType = GfItemType_HanaRole;
						break;
					case GfMenuHanaPartsId_Attribute:
						ItemType = GfItemType_HanaAttribute;
						break;
					case GfMenuHanaPartsId_SupportArt1:
					case GfMenuHanaPartsId_SupportArt2:
					case GfMenuHanaPartsId_SupportArt3:
						ItemType = GfItemType_HanaSupportArt;
						break;
					case GfMenuHanaPartsId_Skill1:
					case GfMenuHanaPartsId_Skill2:
					case GfMenuHanaPartsId_Skill3:
					case GfMenuHanaPartsId_SkillEx1:
					case GfMenuHanaPartsId_SkillEx2:
					case GfMenuHanaPartsId_SkillEx3:
						ItemType = GfItemType_HanaSkill;
						break;
					case GfMenuHanaPartsId_ArtsEnhance1:
					case GfMenuHanaPartsId_ArtsEnhance2:
					case GfMenuHanaPartsId_ArtsEnhance3:
						ItemType = GfItemType_HanaArtsEnhance;
						break;
				}

				uint32 SortId = GfMenuObjSort::GetSortId(GfMenuHanaUtil::GetSortGroupId(PartsId), 0);

				if (ItemType != GfItemType_None)
				{
					This->UpdateItemList(ItemType);

					This->ItemList->Sort(SortId, false);
				}

				if (This->ItemList->IsEmpty())
				{
					GfMenuObjUtil::PlaySeError();

					break;
				}

				GfMenuObjSort::SetSortLabelText(This->RootAcc[TXT_item_sort_label], SortId);

				This->SortIndex = 0;

				SendEvent(PartsLayAcc, GfMenuObjEvent_HanaCustomDisable());
				SendEvent(This->RootAcc[LAY_sub_window], GfMenuObjEvent_HanaCustomEnable());

				GfMenuObjUtil::PlaySeConfirm();
			}
			else if (Event.Action == ui::InputActionType_Cancel)
			{
				SendEvent(PartsLayAcc, GfMenuObjEvent_HanaCustomDisable());
				SendEvent(This->RootAcc[LAY_main], GfMenuObjEvent_Close());

				GfMenuObjUtil::PlaySeCancel();
			}
			else if (Event.Action == ui::InputActionType_Action2)
			{
				uint32 PartsId = This->GetPartsId();

				if (mm::OneOf(PartsId, GfMenuHanaPartsId_Role, GfMenuHanaPartsId_Attribute, GfMenuHanaPartsId_Power))
				{
					This->CallContextWindowId = 0;
					This->CallContext->Reset();

					GfMenuObjCommonText::OpenError(This->CallContext, GfMenuErrorId_CannotRemovePart, false);
					GfMenuObjUtil::PlaySeError();
				}
				else if (GfMenuHanaUtil::GetEquipParts(BladeId, PartsId))
				{
					This->RemoveParts(BladeId, PartsId);
					This->RefreshPartsList(This->RootAcc);
					This->RefreshEquipList(This->RootAcc, BladeId);

					This->SelectedItemRef->SetItemInfo(GfMenuItemInfo());

					GfMenuObjUtil::PlaySeCancel();
				}
			}
			else if (mm::OneOf(Event.Action, ui::InputActionType_Action3, ui::InputActionType_Action4))
			{
				uint32 Index = This->PartsIdList->GetIndex(true);
				GfMenuIdList* SlotList = This->SlotLists[Index];

				if (Event.Action == ui::InputActionType_Action3)
				{
					if (This->SelectSlotIndex >= SlotList->GetSize() - 1)
					{
						This->SelectSlotIndex = 0;
					}
					else
					{
						This->SelectSlotIndex++;
					}
				}
				else
				{
					if (This->SelectSlotIndex == 0)
					{
						This->SelectSlotIndex = SlotList->GetSize() - 1;
					}
					else
					{
						This->SelectSlotIndex--;
					}
				}

				ui::ObjAcc SlotLayAcc = PartsLayAcc[LAY_parts$((Index + 1) * 100 + This->SelectSlotIndex)];

				ui::Util::DockObj(PartsLayAcc[IMG_parts_cursor], SlotLayAcc, ui::DockMode_Center, true);

				PartsLayAcc[IMG_parts_cursor].SetDisp(true);

				uint32 PartsId = SlotList->GetId(This->SelectSlotIndex);
				GfMenuItemInfo ItemInfo;

				This->GetEquipItem(BladeId, PartsId, ItemInfo);

				This->SelectedItemRef->SetItemInfo(ItemInfo);
				This->SelectedPartsRef->SetValue(PartsId);

				GfMenuObjUtil::PlaySeCursor();
			}
			else if (Event.Action == ui::InputActionType_Action5)
			{
				if (This->bEquipListVisible)
				{
					SendEvent(This->RootAcc[LAY_equip_list], GfMenuObjEvent_Close());
					SetCommonFadeIn(This->RootAcc[LAY_parts_info], GfMenuCommonFadeType_Right);

					This->bEquipListVisible = false;
				}
				else
				{
					SendEvent(This->RootAcc[LAY_equip_list], GfMenuObjEvent_Open());
					SetCommonFadeOut(This->RootAcc[LAY_parts_info], GfMenuCommonFadeType_Right);

					This->bEquipListVisible = true;
				}

				GfMenuObjUtil::PlaySeConfirm();
			}

			break;
		}
		case GfMenuObjEvent_CallContextResult::EventType:
		{
			const GfMenuObjEvent_CallContextResult& Event = InEvent.As<GfMenuObjEvent_CallContextResult>();

			if (Event.Id == This->CallContext->GetId())
			{
				if (This->CallContextWindowId)
				{
					if (Event.Result.Value1)
					{
						EnableInput(PartsLayAcc);
					}
					else
					{
						This->ExpandCircuit(BladeId, This->GetPartsId());

						SendEvent(PartsLayAcc, GfMenuObjEvent_HanaCustomEnable());
					}
				}

				This->RootAcc[LAY_need_ether].SetDisp(false);
			}

			break;
		}
		case GfMenuObjEvent_HanaCustomEnable::EventType:
		{
			PartsLayAcc[IMG_parts_cursor].SetDisp(true);

			GfMenuObjOperationInfo::Add(PartsLayAcc);

			EnableInput(PartsLayAcc);

			break;
		}
		case GfMenuObjEvent_HanaCustomDisable::EventType:
		{
			GfMenuObjOperationInfo::Remove(PartsLayAcc);

			DisableInput(PartsLayAcc);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjHanaCustom::ItemListListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc ItemListLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			This->ItemObjList->Clear();
			This->ItemObjList->PickupObj(ItemListLayAcc, LAY_hpsub_tag$);

			This->SetupItemList(ItemListLayAcc);

			ui::ControlCursorColorParams CursorParams;

			CursorParams.DispObjNameList = IMG_hpsub_sltag$;
			CursorParams.ColorObjNameList = TXT_sbpartsname$;

			This->ItemCursorColor <<= ui::ControlCursorColor::Create(MM_TAG_CALL(), ItemListLayAcc, CursorParams, This->ItemObjList);
			This->ItemCursorColor->Open(0);

			GfMenuObjUtil::CreateScrollbarPlugin(ItemListLayAcc[IMG_hpsub_scr_point], This->ItemList, IMG_hpsub_scr_line, true);

			This->RefreshItemInfo(This->RootAcc[LAY_sub_window], 0, 0);

			DisableInput(ItemListLayAcc);

			ItemListLayAcc.SetDisp(false);

			GfMenuObjSort::SetSortLabelText(This->RootAcc[TXT_item_sort_label], GfMenuObjSort::GetSortId(GfMenuSortGroupId_HanaRole, 0));

			This->SortIndex = 0;

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();

			This->ItemList->SetIndex(Event.Index);

			if (This->ItemCursorColor->InputChange(This->ItemList->GetIndex(true)))
			{
				uint32 PartsId = This->GetPartsId();

				This->RefreshItemList(PartsId);
				This->RefreshItemInfo(This->RootAcc[LAY_sub_window], PartsId, 0);

				if (Event.PrevIndex != NO_INDEX and Event.Index != Event.PrevIndex)
				{
					GfMenuObjUtil::PlaySeCursor();
				}
			}

			break;
		}
		case ui::ObjEvent_InputAction::EventType:
		{
			const ui::ObjEvent_InputAction& Event = InEvent.As<ui::ObjEvent_InputAction>();

			if (Event.Action == ui::InputActionType_Confirm)
			{
				const GfMenuItemInfo& ItemInfo = This->ItemList->GetSelectContents();
				uint32 PartsId = This->GetPartsId();

				if (GfMenuItemUtil::SearchEquipHanaParts(PartsId, ItemInfo.Id, ItemInfo.Handle))
				{
					This->CallContextWindowId = 0;
					This->CallContext->Reset();

					GfMenuObjCommonText::OpenError(This->CallContext, GfMenuErrorId_AlreadySet, false);
					GfMenuObjUtil::PlaySeError();

					break;
				}

				uint32 BladeId = GfMenuReference::GetBlade(0);
				GfHanaResult Result;

				if (not GfMenuHanaUtil::IsEquipParts(BladeId, PartsId, ItemInfo.Id, Result))
				{
					if (Result == GfHanaResult_ModelChange)
					{
						This->CallContextWindowId = GfMenuCommonWindowId_CannotEquipMultipleModelChangeItem;
						This->CallContext->Reset();

						GfMenuObjCommonText::Open(This->CallContext, This->CallContextWindowId, false);
					}
					else
					{
						This->CallContextWindowId = 0;
						This->CallContext->Reset();

						uint32 ErrorId = GfMenuErrorId_NotEnoughPower;

						switch (Result)
						{
							case GfHanaResult_InvalidParts:
								ErrorId = GfMenuErrorId_CannotSetInThisMode;
								break;
							case GfHanaResult_NoItem:
								ErrorId = GfMenuErrorId_AlreadySet;
								break;
							case GfHanaResult_SameEffect:
								ErrorId = GfMenuErrorId_CannotEquipSameEffect;
								break;
						}

						GfMenuObjCommonText::OpenError(This->CallContext, ErrorId, false);
					}

					GfMenuObjUtil::PlaySeError();

					break;
				}

				This->EquipParts(BladeId, PartsId, ItemInfo.Id, ItemInfo.Handle);
				This->RefreshPartsList(This->RootAcc);
				This->RefreshItemInfo(This->RootAcc[LAY_sub_window], 0, 0);

				GfMenuItemInfo EquipItemInfo;

				This->GetEquipItem(BladeId, PartsId, EquipItemInfo);

				This->SelectedItemRef->SetItemInfo(EquipItemInfo);

				This->RefreshEquipList(This->RootAcc, BladeId);

				SendEvent(ItemListLayAcc, GfMenuObjEvent_HanaCustomDisable());
				SendEvent(This->RootAcc[LAY_parts_window], GfMenuObjEvent_HanaCustomEnable());

				GfMenuObjUtil::PlaySe(GfMenuSeId_EquipHanaParts);
			}
			else if (Event.Action == ui::InputActionType_Cancel)
			{
				This->RefreshItemInfo(This->RootAcc[LAY_sub_window], 0, 0);

				SendEvent(ItemListLayAcc, GfMenuObjEvent_HanaCustomDisable());
				SendEvent(This->RootAcc[LAY_parts_window], GfMenuObjEvent_HanaCustomEnable());

				GfMenuObjUtil::PlaySeCancel();
			}
			else if (Event.Action == ui::InputActionType_Sort)
			{
				uint32 SortTableId = GfMenuHanaUtil::GetSortGroupId(This->GetPartsId());

				if (SortTableId)
				{
					GfMenuObjSort::Open(ItemListLayAcc, This->RootAcc[TXT_item_sort_label], SortTableId, This->SortIndex);

					DisableInput(ItemListLayAcc);

					GfMenuObjOperationInfo::Remove(ItemListLayAcc);
				}
			}

			break;
		}
		case GfMenuObjEvent_HanaCustomEnable::EventType:
		{
			GfMenuObjOperationInfo::Add(ItemListLayAcc);

			SetCommonFadeIn(ItemListLayAcc, GfMenuCommonFadeType_Alpha);
			SetupInputSelect(ItemListLayAcc, This->ItemList);
			EnableInput(ItemListLayAcc);

			break;
		}
		case GfMenuObjEvent_HanaCustomDisable::EventType:
		{
			GfMenuObjOperationInfo::Remove(ItemListLayAcc);

			SetCommonFadeOut(ItemListLayAcc, GfMenuCommonFadeType_Alpha);
			DisableInput(ItemListLayAcc);

			break;
		}
		case GfMenuObjEvent_Sort::EventType:
		{
			const GfMenuObjEvent_Sort& Event = InEvent.As<GfMenuObjEvent_Sort>();

			EnableInput(ItemListLayAcc);

			GfMenuObjOperationInfo::Add(ItemListLayAcc);

			if (This->SortIndex != Event.SortIndex)
			{
				uint32 PartsId = This->GetPartsId();
				uint32 SortTableId = GfMenuHanaUtil::GetSortGroupId(PartsId);

				if (SortTableId)
				{
					This->ItemList->Sort(GfMenuObjSort::GetSortId(SortTableId, Event.SortIndex), false);
					This->SortIndex = Event.SortIndex;

					This->RefreshItemList(PartsId);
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

void GfMenuObjHanaCustom::PlanListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc PlanLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			This->SetupPlan(PlanLayAcc);
			This->SetupItemInfo(This->RootAcc);
			This->SetupItemInfo2(This->RootAcc, GfMenuReference::GetBlade(0));

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjHanaCustom::EquipListListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc EquipLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case GfMenuObjEvent_Open::EventType:
		{
			This->RefreshEquipList(EquipLayAcc, GfMenuReference::GetBlade(0));

			SetCommonFadeIn(EquipLayAcc, GfMenuCommonFadeType_Right);

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			SetCommonFadeOut(EquipLayAcc, GfMenuCommonFadeType_Right);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}
