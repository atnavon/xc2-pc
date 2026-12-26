#include "GfMenuObjDriverArtsSet.h"

#include "GfDataBlade.h"
#include "GfDataDriver.h"
#include "GfDataDriverArts.h"
#include "GfDataItem.h"
#include "GfGameManager.h"
#include "GfGameUtil.h"
#include "GfItemUtil.h"
#include "GfMenuAdapterManager.h"
#include "GfMenuBladeList.h"
#include "GfMenuCharDataAdapter.h"
#include "GfMenuCommon.h"
#include "GfMenuDiffAdapter.h"
#include "GfMenuDriverArtsAdapter.h"
#include "GfMenuFullscreen.h"
#include "GfMenuItemList.h"
#include "GfMenuManager.h"
#include "GfMenuObjCharSelect.h"
#include "GfMenuObjCommonStatus.h"
#include "GfMenuObjCommonText.h"
#include "GfMenuObjMainMenu.h"
#include "GfMenuObjOperationInfo.h"
#include "GfMenuObjUtil.h"
#include "GfMenuReference.h"
#include "GfMenuReferenceNumber.h"
#include "GfMenuWeaponTypeAdapter.h"
#include "UIO_mnu088_dr_arts_set.h"

#include "ui/SelectObjList.h"

#define WEAPON_ICON_ROW_SIZE 7
#define WEAPON_ICON_ROW_COUNT 3
#define WEAPON2_ICON_ROW_SIZE 7
#define WEAPON2_ICON_ROW_COUNT 4

static GfWeaponTypeIdList GetFilteredWeaponTypeIds(uint32 InDriverId)
{
	GfWeaponTypeIdList WeaponTypeIds;

	GfDataDriver::GetEquipWeaponTypeIds(WeaponTypeIds, InDriverId);

	for (uint32 i = 0; i < WeaponTypeIds.GetSize(); ++i)
	{
		uint32 WeaponTypeId = WeaponTypeIds[i];
		mm::InlineArray<uint32, GF_WEAPON_TYPE_ARTS_MAX> WeaponArtsIds;

		GfMenuObjUtil::GetEnableDriverArts(WeaponArtsIds, InDriverId, WeaponTypeId);

		bool bKeep = false;

		if (WeaponTypeId == GfWeaponTypeId_Broadsword)
		{
			bKeep = not GfMenuObjUtil::IsValidBlade(GfDataDriver::GetBladeId(InDriverId, NO_INDEX));
		}
		else
		{
			for (uint32 j = 0; j < GF_WEAPON_TYPE_ARTS_MAX; ++j)
			{
				if (GfDataDriver::GetArtsLevel(InDriverId, WeaponArtsIds[j]) > 0)
				{
					bKeep = true;

					break;
				}
			}
		}

		if (not bKeep)
		{
			WeaponTypeIds.RemoveAt(i);

			i--;
		}
	}

	return WeaponTypeIds;
}

static bool IsActiveBattleChallengeWeapon()
{
	if (not GfGameManager::IsBattleChallengeInstalled())
	{
		return false;
	}

	GfWeaponTypeIdList WeaponTypeIds = GetFilteredWeaponTypeIds(GfDriverId_Rex);

	return WeaponTypeIds.Contains(GfWeaponTypeId_Monado);
}

GfMenuObjDriverArtsSet::GfMenuObjDriverArtsSet(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
	, Sequence(this)
{
	BladeList <<= GfMenuBladeList::Create(MM_TAG_CALL());
	WeaponManualItemList <<= GfMenuItemList::Create(MM_TAG_CALL());
	ArtsList <<= GfMenuDriverArtsList::Create(MM_TAG_CALL());

	bEnableWeapon2 = GfGameUtil::IsEnableIraBlade() and GfGameManager::IsBattleChallengeInstalled() and IsActiveBattleChallengeWeapon();
}

GfMenuObjDriverArtsSet::~GfMenuObjDriverArtsSet()
{
}

void GfMenuObjDriverArtsSet::Initialize()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	CreateListener<MainListener>(this, MainLayAcc);
	AttachExternalCall(GfMenuCallContextType_DriverArtsSet, MainLayAcc);
	CreateListener<WeaponTypeListener>(this, RootAcc[LAY_wpn]);
	CreateListener<ArtsListListener>(this, RootAcc[LAY_arts]);
	CreateListener<LevelupListener>(this, RootAcc[LAY_lvup_eff]);

	WeaponTypeIdRef <<= GfMenuReferenceNumber::Create(MM_TAG_CALL());
	ArtsIndexRef <<= GfMenuReferenceNumber::Create(MM_TAG_CALL());
	CallContext <<= GfMenuCallContext::Create(MM_TAG_CALL());
	WeaponTypeObjList <<= ui::SelectObjList::Create(MM_TAG_CALL(), GfMem_Program);

	ui::ListInfoParams ArtsListParams;

	ArtsListParams.PageRowSize = GF_WEAPON_TYPE_ARTS_MAX;

	ArtsList->Initialize(GfMem_Program, ArtsListParams);

	static uint32 WeaponManualItemIds[] =
	{
		GfPreciousItemId_WeaponManualLow,
		GfPreciousItemId_WeaponManualMedium,
		GfPreciousItemId_WeaponManualHigh,
	};

	ui::ListInfoParams ItemListParams;

	ItemListParams.PageRowSize = mm::CountOf(WeaponManualItemIds);

	WeaponManualItemList->Initialize(GfMem_Program, ItemListParams);

	for (uint32 i = 0; i < mm::CountOf(WeaponManualItemIds); ++i)
	{
		uint32 ItemCount = GfItemUtil::GetBoxItemCount(WeaponManualItemIds[i]);

		if (ItemCount > 0)
		{
			GfMenuItemInfo ItemInfo;

			ItemInfo.Type = GfItemType_Precious;
			ItemInfo.Id = WeaponManualItemIds[i];
			ItemInfo.Count = ItemCount;

			WeaponManualItemList->AddContents(ItemInfo);
		}
	}

	DisableInput(RootAcc[LAY_wpn]);
	DisableInput(RootAcc[LAY_arts]);

	GfMenuObj::Initialize();
}

void GfMenuObjDriverArtsSet::Update()
{
	Sequence.Update();
}

void GfMenuObjDriverArtsSet::SetupWeaponType(ui::ObjAcc InWeaponTypeLayAcc)
{
	GfMenuWeaponTypeAdapter::CreateFromReferenceDriverWeaponType(InWeaponTypeLayAcc[TXT_wpn_wp_name], GfMenuWeaponTypeAdapterMode_Text_Name, 0, WeaponTypeIdRef, false);
	GfMenuWeaponTypeAdapter::CreateFromReferenceDriverWeaponType(InWeaponTypeLayAcc[TXT_wpn_wp_num], GfMenuWeaponTypeAdapterMode_Num_WeaponPoint, 0, WeaponTypeIdRef, true);

	for (uint32 i = 0; i < GF_WEAPON_TYPE_ARTS_MAX; ++i)
	{
		if (GfMenuDriverArtsAdapter* Adapter = GfMenuDriverArtsAdapter::CreateFromListReferenceDriver(InWeaponTypeLayAcc[TXT_wpn_arts_name$(i)], GfMenuDriverArtsAdapterMode_Text_Name, ArtsList, i, 0, false))
		{
			Adapter->SetLinkDispObjHandle(InWeaponTypeLayAcc[LAY_wpn_arts$(i)]);
		}

		GfMenuDriverArtsAdapter::CreateFromListReferenceDriver(InWeaponTypeLayAcc[TXT_wpn_arts_lv$(i)], GfMenuDriverArtsAdapterMode_Num_Level, ArtsList, i, 0, false);
	}

	for (uint32 i = 0; i < GF_DRIVER_BLADE_SLOT_MAX; ++i)
	{
		GfMenuCharDataAdapter::CreateFromBladeList(InWeaponTypeLayAcc[IMG_wpn_blade_face$(i)], GfMenuCharDataAdapterMode_Img_FaceIcon, BladeList, i, false);
	}

	if (bEnableWeapon2)
	{
		ui::ObjAcc WeaponType2LayAcc(InWeaponTypeLayAcc.SearchSibling(LAY_wpn2));

		GfMenuWeaponTypeAdapter::CreateFromReferenceDriverWeaponType(WeaponType2LayAcc[TXT_wpn2_wp_name], GfMenuWeaponTypeAdapterMode_Text_Name, 0, WeaponTypeIdRef, false);
		GfMenuWeaponTypeAdapter::CreateFromReferenceDriverWeaponType(WeaponType2LayAcc[TXT_wpn2_wp_num], GfMenuWeaponTypeAdapterMode_Num_WeaponPoint, 0, WeaponTypeIdRef, true);

		for (uint32 i = 0; i < GF_WEAPON_TYPE_ARTS_MAX; ++i)
		{
			if (GfMenuDriverArtsAdapter* Adapter = GfMenuDriverArtsAdapter::CreateFromListReferenceDriver(WeaponType2LayAcc[TXT_wpn2_arts_name$(i)], GfMenuDriverArtsAdapterMode_Text_Name, ArtsList, i, 0, false))
			{
				Adapter->SetLinkDispObjHandle(WeaponType2LayAcc[LAY_wpn2_arts$(i)]);
			}

			GfMenuDriverArtsAdapter::CreateFromListReferenceDriver(WeaponType2LayAcc[TXT_wpn2_arts_lv$(i)], GfMenuDriverArtsAdapterMode_Num_Level, ArtsList, i, 0, false);
		}

		for (uint32 i = 0; i < GF_DRIVER_BLADE_SLOT_MAX; ++i)
		{
			GfMenuCharDataAdapter::CreateFromBladeList(WeaponType2LayAcc[IMG_wpn2_blade_face$(i)], GfMenuCharDataAdapterMode_Img_FaceIcon, BladeList, i, false);
		}
	}
}

void GfMenuObjDriverArtsSet::SetupWeaponTypeIcon(ui::ObjAcc InWeaponTypeLayAcc)
{
	uint32 DriverId = GfMenuReference::GetDriver(0);
	GfWeaponTypeIdList BladeWeaponTypeIds;

	for (uint32 i = 0; i < BladeList->GetSize(); ++i)
	{
		BladeWeaponTypeIds.Add(GfDataBlade::GetWeaponTypeId(BladeList->GetId(i)));
	}

	WeaponTypeIds = GetFilteredWeaponTypeIds(DriverId);

	switch (DriverId)
	{
		case GfDriverId_Rex:
			WeaponTypeIds.Remove(GfWeaponTypeId_GrailSword);
			WeaponTypeIds.InsertAt(0, GfWeaponTypeId_GrailSword);
			break;
		case GfDriverId_Nia:
			WeaponTypeIds.Remove(GfWeaponTypeId_TwinRings);
			WeaponTypeIds.InsertAt(0, GfWeaponTypeId_TwinRings);
			break;
		case GfDriverId_Sieg:
			WeaponTypeIds.Remove(GfWeaponTypeId_Greatsword);
			WeaponTypeIds.InsertAt(0, GfWeaponTypeId_Greatsword);
			break;
		case GfDriverId_Vandamme:
			WeaponTypeIds.Remove(GfWeaponTypeId_TwinScythes);
			WeaponTypeIds.InsertAt(0, GfWeaponTypeId_TwinScythes);
			break;
		case GfDriverId_Melef:
			WeaponTypeIds.Remove(GfWeaponTypeId_Sabers);
			WeaponTypeIds.InsertAt(0, GfWeaponTypeId_Sabers);
			break;
	}

	InWeaponTypeLayAcc[LAY_wpn_blade].SetDisp(true);

	for (uint32 i = 0; i < (WEAPON_ICON_ROW_SIZE * WEAPON_ICON_ROW_COUNT); ++i)
	{
		bool bDisp = false;
		bool bActive = false;

		if (i < WeaponTypeIds.GetSize())
		{
			uint32 WeaponTypeId = WeaponTypeIds[i];

			InWeaponTypeLayAcc[IMG_wpn_icon$(i)].SetImageIndex(GfMenuObjUtil::GetWeaponTypeIconIndex(WeaponTypeId));

			bDisp = true;
			bActive = BladeWeaponTypeIds.Contains(WeaponTypeId);

			if (not bActive and WeaponTypeId == GfWeaponTypeId_Broadsword)
			{
				bActive = true;

				InWeaponTypeLayAcc[LAY_wpn_blade].SetDisp(false);
			}
		}

		InWeaponTypeLayAcc[IMG_wpn_icon$(i)].SetDisp(bDisp);
		InWeaponTypeLayAcc[IMG_wpn_icon$(i)].SetColorMul(bActive ? "white" : "dr_thema01_light");
		InWeaponTypeLayAcc[IMG_wpn_lvup$(i)].SetDisp(bDisp);
	}

	if (bEnableWeapon2)
	{
		ui::ObjAcc WeaponType2LayAcc(InWeaponTypeLayAcc.SearchSibling(LAY_wpn2));

		WeaponType2LayAcc[LAY_wpn2_blade].SetDisp(true);

		for (uint32 i = 0; i < (WEAPON2_ICON_ROW_SIZE * WEAPON2_ICON_ROW_COUNT); ++i)
		{
			bool bDisp = false;
			bool bActive = false;

			if (i < WeaponTypeIds.GetSize())
			{
				uint32 WeaponTypeId = WeaponTypeIds[i];

				WeaponType2LayAcc[IMG_wpn2_icon$(i)].SetImageIndex(GfMenuObjUtil::GetWeaponTypeIconIndex(WeaponTypeId));

				bDisp = true;
				bActive = BladeWeaponTypeIds.Contains(WeaponTypeId);

				if (not bActive and WeaponTypeId == GfWeaponTypeId_Broadsword)
				{
					bActive = true;

					WeaponType2LayAcc[LAY_wpn2_blade].SetDisp(false);
				}
			}

			WeaponType2LayAcc[IMG_wpn2_icon$(i)].SetDisp(bDisp);
			WeaponType2LayAcc[IMG_wpn2_icon$(i)].SetColorMul(bActive ? "white" : "dr_thema01_light");
			WeaponType2LayAcc[IMG_wpn2_lvup$(i)].SetDisp(bDisp);
		}
	}
}

void GfMenuObjDriverArtsSet::SetupArtsList(ui::ObjAcc InArtsListLayAcc)
{
	GfMenuAdapterManager::BeginAddAfterUpdate();

	GfMenuWeaponTypeAdapter::CreateFromReferenceDriverWeaponType(InArtsListLayAcc[TXT_list_index], GfMenuWeaponTypeAdapterMode_Text_Name, 0, WeaponTypeIdRef, false);
	GfMenuWeaponTypeAdapter::CreateFromReferenceDriverWeaponType(InArtsListLayAcc[IMG_arts_wpn_icon], GfMenuWeaponTypeAdapterMode_Img_Icon, 0, WeaponTypeIdRef, false);
	GfMenuWeaponTypeAdapter::CreateFromReferenceDriverWeaponType(InArtsListLayAcc[TXT_arts_wp_num], GfMenuWeaponTypeAdapterMode_Num_WeaponPoint, 0, WeaponTypeIdRef, true);

	for (uint32 i = 0; i < GF_WEAPON_TYPE_ARTS_MAX; ++i)
	{
		GfMenuDriverArtsAdapter::CreateFromListReferenceDriver(InArtsListLayAcc[TXT_arts_name$(i)], GfMenuDriverArtsAdapterMode_Text_Name, ArtsList, i, 0, false);
		GfMenuDriverArtsAdapter::CreateFromListReferenceDriver(InArtsListLayAcc[IMG_arts_icon_type$(i)], GfMenuDriverArtsAdapterMode_Img_Type, ArtsList, i, 0, false);
		GfMenuDriverArtsAdapter::CreateFromListReferenceDriver(InArtsListLayAcc[IMG_arts_icon_enhance$(i)], GfMenuDriverArtsAdapterMode_Img_Enhance, ArtsList, i, 0, false);
		GfMenuDriverArtsAdapter::CreateFromListReferenceDriver(InArtsListLayAcc[IMG_arts_icon_react$(i)], GfMenuDriverArtsAdapterMode_Img_React, ArtsList, i, 0, false);
		GfMenuDriverArtsAdapter::CreateFromListReferenceDriver(InArtsListLayAcc[IMG_arts_icon_range$(i)], GfMenuDriverArtsAdapterMode_Img_Range, ArtsList, i, 0, false);
		GfMenuDriverArtsAdapter::CreateFromListReferenceDriver(InArtsListLayAcc[TXT_arts_tag_wp_num$(i)], GfMenuDriverArtsAdapterMode_Num_WeaponPoint, ArtsList, i, 0, false);

		if (GfMenuDriverArtsAdapter* Adapter = GfMenuDriverArtsAdapter::CreateFromListReferenceDriver(InArtsListLayAcc[TXT_arts_tag_wp_max$(i)], GfMenuDriverArtsAdapterMode_Disp_LevelMax, ArtsList, i, 0, false))
		{
			Adapter->SetReleaseLevel(1);
		}

		GfMenuDriverArtsAdapter::CreateFromListReferenceDriver(InArtsListLayAcc[TXT_arts_lv$(i)], GfMenuDriverArtsAdapterMode_Num_Level, ArtsList, i, 0, false);
	}

	GfMenuDriverArtsAdapter::CreateFromListReferenceIndexReferenceDriver(InArtsListLayAcc[TXT_param_a_txt$01], GfMenuDriverArtsAdapterMode_Text_Type, ArtsList, ArtsIndexRef, 0, false);
	GfMenuDriverArtsAdapter::CreateFromListReferenceIndexReferenceDriver(InArtsListLayAcc[TXT_param_b_txt$01], GfMenuDriverArtsAdapterMode_Text_Type, ArtsList, ArtsIndexRef, 0, false);
	GfMenuDriverArtsAdapter::CreateFromListReferenceIndexReferenceDriver(InArtsListLayAcc[TXT_param_a_txt$02], GfMenuDriverArtsAdapterMode_Text_Range, ArtsList, ArtsIndexRef, 0, false);
	GfMenuDriverArtsAdapter::CreateFromListReferenceIndexReferenceDriver(InArtsListLayAcc[TXT_param_b_txt$02], GfMenuDriverArtsAdapterMode_Text_Range, ArtsList, ArtsIndexRef, 0, false);
	GfMenuDriverArtsAdapter::CreateFromListReferenceIndexReferenceDriver(InArtsListLayAcc[TXT_param_a_txt$03], GfMenuDriverArtsAdapterMode_Text_React, ArtsList, ArtsIndexRef, 0, false);
	GfMenuDriverArtsAdapter::CreateFromListReferenceIndexReferenceDriver(InArtsListLayAcc[TXT_param_b_txt$03], GfMenuDriverArtsAdapterMode_Text_React, ArtsList, ArtsIndexRef, 0, false);
	GfMenuDriverArtsAdapter::CreateFromListReferenceIndexReferenceDriver(InArtsListLayAcc[TXT_param_a_num_index$01], GfMenuDriverArtsAdapterMode_Text_Index, ArtsList, ArtsIndexRef, 0, false);
	GfMenuDriverArtsAdapter::CreateFromListReferenceIndexReferenceDriver(InArtsListLayAcc[TXT_param_b_num_index$01], GfMenuDriverArtsAdapterMode_Text_Index, ArtsList, ArtsIndexRef, 0, false);

	GfMenuDriverArtsAdapter* DamageAdapter = GfMenuDriverArtsAdapter::CreateFromListReferenceIndexReferenceDriver(InArtsListLayAcc[TXT_param_a_num$01], GfMenuDriverArtsAdapterMode_Num_Damage, ArtsList, ArtsIndexRef, 0, false);
	GfMenuDriverArtsAdapter* NextDamageAdapter = GfMenuDriverArtsAdapter::CreateFromListReferenceIndexReferenceDriver(InArtsListLayAcc[TXT_param_b_num$01], GfMenuDriverArtsAdapterMode_Num_DamageNextLevel, ArtsList, ArtsIndexRef, 0, false);

	GfMenuDiffAdapter::Create(InArtsListLayAcc[TXT_param_b_num$01], GfMenuDiffAdapterMode_Col_Color, DamageAdapter, NextDamageAdapter, true);

	GfMenuDriverArtsAdapter* RecastAdapter = GfMenuDriverArtsAdapter::CreateFromListReferenceIndexReferenceDriver(InArtsListLayAcc[TXT_param_a_num$02], GfMenuDriverArtsAdapterMode_Num_Recast, ArtsList, ArtsIndexRef, 0, false);
	GfMenuDriverArtsAdapter* NextRecastAdapter = GfMenuDriverArtsAdapter::CreateFromListReferenceIndexReferenceDriver(InArtsListLayAcc[TXT_param_b_num$02], GfMenuDriverArtsAdapterMode_Num_RecastNextLevel, ArtsList, ArtsIndexRef, 0, false);

	GfMenuDiffAdapter::Create(InArtsListLayAcc[TXT_param_b_num$02], GfMenuDiffAdapterMode_Col_Color, NextRecastAdapter, RecastAdapter, true);

	GfMenuDriverArtsAdapter::CreateFromListReferenceIndexReferenceDriver(InArtsListLayAcc[TXT_arts_detail_a_enhance], GfMenuDriverArtsAdapterMode_Text_EnhanceDescription, ArtsList, ArtsIndexRef, 0, false);
	GfMenuDriverArtsAdapter::CreateFromListReferenceIndexReferenceDriver(InArtsListLayAcc[TXT_arts_detail_b_enhance], GfMenuDriverArtsAdapterMode_Text_EnhanceDescriptionNextLevel, ArtsList, ArtsIndexRef, 0, false);

	GfMenuAdapterManager::EndAddAfterUpdate();
}

void GfMenuObjDriverArtsSet::RefreshLevelup(ui::ObjAcc InWeaponTypeLayAcc, uint32 InDriverId, uint32 InWeaponTypeId)
{
	for (uint32 i = 0; i < GF_WEAPON_TYPE_ARTS_MAX; ++i)
	{
		GfMenuDriverArtsInfo ArtsInfo = ArtsList->GetContents(i);
		GfMenuDriverArtsLevelupResult LevelupResult = CheckArtsLevelup(InDriverId, InWeaponTypeId, ArtsInfo.Id, ArtsInfo.Level);
		bool bCanLevelUp = i < ArtsList->GetSize() and LevelupResult == GfMenuArtsLevelupResult_Yes;

		InWeaponTypeLayAcc[LAY_wpn_arts_lv_up$(i)].SetDisp(bCanLevelUp);

		if (bEnableWeapon2)
		{
			ui::ObjAcc WeaponType2LayAcc(InWeaponTypeLayAcc.SearchSibling(LAY_wpn2));

			WeaponType2LayAcc[LAY_wpn2_arts_lv_up$(i)].SetDisp(bCanLevelUp);
		}
	}
}

void GfMenuObjDriverArtsSet::RefreshLevelupWeapon(ui::ObjAcc InWeaponTypeLayAcc, uint32 InDriverId)
{
	for (uint32 i = 0; i < WeaponTypeIds.GetSize(); ++i)
	{
		uint32 WeaponTypeId = WeaponTypeIds[i];
		mm::InlineArray<uint32, GF_WEAPON_TYPE_ARTS_MAX> ArtsIds;
		uint32 ArtsCount = GfMenuObjUtil::GetEnableDriverArts(ArtsIds, InDriverId, WeaponTypeId);
		bool bCanLevelup = false;

		for (uint32 j = 0; j < ArtsCount; ++j)
		{
			if (uint32 ArtsId = ArtsIds[j])
			{
				uint32 ArtsLevel = GfDataDriver::GetArtsLevel(InDriverId, ArtsId);

				if (CheckArtsLevelup(InDriverId, WeaponTypeId, ArtsId, ArtsLevel) == GfMenuArtsLevelupResult_Yes)
				{
					bCanLevelup = true;

					break;
				}
			}
		}

		InWeaponTypeLayAcc[IMG_wpn_lvup$(i)].SetDisp(bCanLevelup);

		if (bEnableWeapon2)
		{
			ui::ObjAcc WeaponType2LayAcc(InWeaponTypeLayAcc.SearchSibling(LAY_wpn2));

			WeaponType2LayAcc[IMG_wpn2_lvup$(i)].SetDisp(bCanLevelup);
		}
	}
}

void GfMenuObjDriverArtsSet::RefreshBladeList(ui::ObjAcc InWeaponTypeLayAcc, uint32 InWeaponTypeId)
{
	for (uint32 i = 0; i < BladeList->GetSize(); ++i)
	{
		uint32 BladeId = BladeList->GetId(i);

		if (InWeaponTypeId == GfDataBlade::GetWeaponTypeId(BladeId))
		{
			InWeaponTypeLayAcc[IMG_wpn_blade_face$(i)].SetColorMul("white");
		}
		else
		{
			InWeaponTypeLayAcc[IMG_wpn_blade_face$(i)].SetColorMul("gray");
		}
	}

	if (bEnableWeapon2)
	{
		ui::ObjAcc WeaponType2LayAcc(InWeaponTypeLayAcc.SearchSibling(LAY_wpn2));

		for (uint32 i = 0; i < BladeList->GetSize(); ++i)
		{
			uint32 BladeId = BladeList->GetId(i);

			if (InWeaponTypeId == GfDataBlade::GetWeaponTypeId(BladeId))
			{
				WeaponType2LayAcc[IMG_wpn2_blade_face$(i)].SetColorMul("white");
			}
			else
			{
				WeaponType2LayAcc[IMG_wpn2_blade_face$(i)].SetColorMul("gray");
			}
		}
	}
}

void GfMenuObjDriverArtsSet::RefreshArtsList(uint32 InDriverId, uint32 InWeaponTypeId)
{
	mm::InlineArray<uint32, GF_WEAPON_TYPE_ARTS_MAX> ArtsIds;

	GfMenuObjUtil::GetEnableDriverArts(ArtsIds, InDriverId, InWeaponTypeId);

	ArtsList->Clear();

	for (uint32 i = 0; i < GF_WEAPON_TYPE_ARTS_MAX; ++i)
	{
		GfMenuDriverArtsInfo ArtsInfo;

		ArtsInfo.Id = ArtsIds[i];
		ArtsInfo.Level = GfDataDriver::GetArtsLevel(InDriverId, ArtsIds[i]);

		ArtsList->AddContents(ArtsInfo);
	}
}

void GfMenuObjDriverArtsSet::RefreshArtsSelect(ui::ObjAcc InArtsListLayAcc)
{
	for (uint32 i = 0; i < GF_WEAPON_TYPE_ARTS_MAX; ++i)
	{
		ui::ObjAcc IconTagBaseImgAcc = InArtsListLayAcc[IMG_arts_icon_tag_base$(i)];
		ui::ObjAcc IconBaseImgAcc = InArtsListLayAcc[IMG_arts_icon_base$(i)];
		ui::ObjAcc ArtsNameTxtAcc = InArtsListLayAcc[TXT_arts_name$(i)];

		if (i == SelectArtsIndex)
		{
			IconTagBaseImgAcc.SetColorAdd("sys_select");
			IconBaseImgAcc.SetColorMul("black");
			IconBaseImgAcc.SetColorAdd("sys_select");
			ArtsNameTxtAcc.LoadDefaultColor();
		}
		else if (i == SwapArtsIndex)
		{
			IconTagBaseImgAcc.SetColorAdd("sys_hold");
			IconBaseImgAcc.SetColorMul("black");
			IconBaseImgAcc.SetColorAdd("sys_hold");
			ArtsNameTxtAcc.SetColor("txt_column");
		}
		else
		{
			IconTagBaseImgAcc.LoadDefaultColor();
			IconBaseImgAcc.LoadDefaultColor();
			ArtsNameTxtAcc.LoadDefaultColor();
		}
	}
}

void GfMenuObjDriverArtsSet::RefreshArtsLevelupWeaponPoint(ui::ObjAcc InArtsListLayAcc, uint32 InDriverId, uint32 InWeaponTypeId)
{
	for (uint32 i = 0; i < GF_WEAPON_TYPE_ARTS_MAX; ++i)
	{
		GfMenuDriverArtsInfo ArtsInfo = ArtsList->GetContents(i);
		GfMenuDriverArtsLevelupResult LevelupResult = CheckArtsLevelup(InDriverId, InWeaponTypeId, ArtsInfo.Id, ArtsInfo.Level);
		bool bCanLevelUp = i < ArtsList->GetSize() and LevelupResult == GfMenuArtsLevelupResult_Yes;

		if (bCanLevelUp)
		{
			InArtsListLayAcc[TXT_arts_tag_wp_num$(i)].LoadDefaultColor();
			InArtsListLayAcc[TXT_arts_tag_wp_num$(i)].SetBorderWeight(-0.5f);
		}
		else
		{
			InArtsListLayAcc[TXT_arts_tag_wp_num$(i)].SetColor("txt_warning");
			InArtsListLayAcc[TXT_arts_tag_wp_num$(i)].SetBorderWeight(2.0f);
		}
	}
}

void GfMenuObjDriverArtsSet::RefreshArtsLevelup(ui::ObjAcc InArtsListLayAcc, uint32 InDriverId, uint32 InWeaponTypeId, uint32 InArtsIndex)
{
	GfMenuDriverArtsInfo ArtsInfo = ArtsList->GetContents(InArtsIndex);
	GfMenuDriverArtsLevelupResult LevelupResult = CheckArtsLevelup(InDriverId, InWeaponTypeId, ArtsInfo.Id, ArtsInfo.Level);

	InArtsListLayAcc[LAY_arts_detail_b].SetDisp(LevelupResult != GfMenuArtsLevelupResult_No);
	InArtsListLayAcc[IMG_arts_detail_arrow].SetDisp(LevelupResult != GfMenuArtsLevelupResult_No);
}

GfMenuDriverArtsLevelupResult GfMenuObjDriverArtsSet::CheckArtsLevelup(uint32 InDriverId, uint32 InWeaponTypeId, uint32 InArtsId, uint32 InArtsLevel)
{
	if (not InArtsId)
	{
		return GfMenuArtsLevelupResult_No;
	}

	if (InArtsLevel >= GfDataDriverArts::GetLevelMax(InArtsId))
	{
		return GfMenuArtsLevelupResult_No;
	}

	if (GfDataDriver::GetWeaponPoint(InDriverId, InWeaponTypeId) < GfDataDriverArts::GetLevelupWeaponPoint(InArtsId, InArtsLevel))
	{
		return GfMenuArtsLevelupResult_InsufficientPoint;
	}

	return GfMenuArtsLevelupResult_Yes;
}

bool GfMenuObjDriverArtsSet::SeqSelectItem(uint32& InOutState)
{
	if (InOutState == 0)
	{
		CallContext->Reset();

		GfMenuObjCommonText::OpenSelectItem(CallContext, WeaponManualItemList, GfMenuCommonTextSelectType_WeaponManualItem);

		InOutState++;

		return false;
	}

	if (not CallContext->IsTerm())
	{
		return false;
	}

	uint32 ItemIndex = NO_INDEX;
	GfMenuCallContextResult CallResult;

	if (CallContext->PopResult(CallResult))
	{
		ItemIndex = CallResult.Value1;
	}

	if (ItemIndex != NO_INDEX)
	{
		WeaponManualItemList->SetIndex(ItemIndex);

		Sequence.Call(&GfMenuObjDriverArtsSet::SeqConfirmItem);
	}
	else
	{
		Sequence.Call(&GfMenuObjDriverArtsSet::SeqReturn);
	}

	return true;
}

bool GfMenuObjDriverArtsSet::SeqConfirmItem(uint32& InOutState)
{
	if (InOutState == 0)
	{
		uint32 ItemId = WeaponManualItemList->GetSelectId();
		uint32 CommonWindowId = 0;

		switch (ItemId)
		{
			case GfPreciousItemId_WeaponManualLow:
				CommonWindowId = GfMenuCommonWindowId_UseWeaponManualLow;
				break;
			case GfPreciousItemId_WeaponManualMedium:
				CommonWindowId = GfMenuCommonWindowId_UseWeaponManualMedium;
				break;
			case GfPreciousItemId_WeaponManualHigh:
				CommonWindowId = GfMenuCommonWindowId_UseWeaponManualHigh;
				break;
		}

		CallContext->Reset();

		if (CommonWindowId)
		{
			GfMenuObjCommonText::Open(CallContext, CommonWindowId, false);
		}

		InOutState++;

		return false;
	}

	if (not CallContext->IsTerm())
	{
		return false;
	}

	GfMenuCallContextResult CallResult;

	if (CallContext->PopResult(CallResult)
		and CallResult.Value1 == 0
		and CallResult.Value2 == 0)
	{
		uint32 DriverId = GfMenuReference::GetDriver(0);
		uint32 WeaponTypeId = WeaponTypeIdRef->GetValue();
		uint32 ItemId = WeaponManualItemList->GetSelectId();
		uint32 AddPoint = GfDataItem::GetPreciousType(ItemId);

		GfDataDriver::AddWeaponPoint(DriverId, WeaponTypeId, AddPoint);
		GfItemUtil::DecItemBox(ItemId, 1);

		GfMenuItemInfo ItemInfo = WeaponManualItemList->GetSelectContents();

		ItemInfo.Count = 1;

		WeaponManualItemList->DecItem(ItemInfo, false);
	}

	Sequence.Call(&GfMenuObjDriverArtsSet::SeqReturn);

	return true;
}

bool GfMenuObjDriverArtsSet::SeqReturn()
{
	SendEvent(RootAcc[LAY_wpn], GfMenuObjEvent_DriverArtsSetReturn());

	return true;
}

void GfMenuObjDriverArtsSet::MainListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MainLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			GfMenuObjMainMenu::SetSubIndexText(GfMenuMainSubContentsId_EnhanceArt);

			SendEvent(MainLayAcc[LAY_wpn], GfMenuObjEvent_DriverArtsSetOpenWeaponType(true));

			MainLayAcc.SetDisp(true);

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
			StartControl(MainLayAcc, GfMenuControlBuilder()
				.Motion("cmn_fade_motion_lr", "fade_out_l_early")
				.StartDefault()
				.EndDefault()
				.EndHide()
				.EventParam(2));

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjDriverArtsSet::WeaponTypeListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc WeaponTypeLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			This->SetupWeaponType(WeaponTypeLayAcc);

			if (not This->WeaponTypeIds.IsEmpty())
			{
				SetupInputSelect(WeaponTypeLayAcc, 0, This->WeaponTypeIds.GetSize());
				SetInputPadLineSize(WeaponTypeLayAcc, WEAPON_ICON_ROW_SIZE);
			}

			This->WeaponTypeObjList->PickupObj(WeaponTypeLayAcc, LAY_wpn$);

			if (not GfGameUtil::IsEnableIraBlade() and not IsActiveBattleChallengeWeapon())
			{
				WeaponTypeLayAcc[LAY_wpn_list_ex].SetDisp(false);
			}

			WeaponTypeLayAcc.SetDisp(false);

			if (bEnableWeapon2)
			{
				ui::ObjAcc WeaponType2LayAcc(WeaponTypeLayAcc.SearchSibling(LAY_wpn2));

				WeaponTypeLayAcc.SetAlpha(0.0f);
				WeaponType2LayAcc.SetAlpha(1.0f);
			}

			bOperationInfo = false;

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				if (not This->WeaponTypeIds.IsEmpty())
				{
					EnableInput(WeaponTypeLayAcc);

					GfMenuObjMainMenu::OpenCharChange(WeaponTypeLayAcc, GfMainMenuCharChangeMode_Driver, false);
				}
			}
			else if (Event.Param == 2)
			{
				WeaponTypeLayAcc.SetDisp(false);
			}

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();

			if (Event.Index != NO_INDEX and (uint32)Event.Index < This->WeaponTypeIds.GetSize())
			{
				uint32 WeaponTypeId = This->WeaponTypeIds[Event.Index];

				This->WeaponTypeIdRef->SetValue(WeaponTypeId);

				if (Event.PrevIndex != NO_INDEX)
				{
					WeaponTypeLayAcc[IMG_wpn_select$(Event.PrevIndex)].SetDisp(false);

					if (bEnableWeapon2)
					{
						ui::ObjAcc WeaponType2LayAcc(WeaponTypeLayAcc.SearchSibling(LAY_wpn2));

						WeaponType2LayAcc[IMG_wpn2_select$(Event.PrevIndex)].SetDisp(false);
					}
				}

				This->WeaponTypeObjList->SetIndex(Event.Index);

				WeaponTypeLayAcc[IMG_wpn_select$(Event.Index)].SetDisp(true);

				StartControl(WeaponTypeLayAcc[LAY_wpn$(Event.Index)], GfMenuControlBuilder()
					.Motion("cmn_fade_emotion", "fade_in_select")
					.StartDefault());

				if (bEnableWeapon2)
				{
					ui::ObjAcc WeaponType2LayAcc(WeaponTypeLayAcc.SearchSibling(LAY_wpn2));

					WeaponType2LayAcc[IMG_wpn2_select$(Event.Index)].SetDisp(true);

					StartControl(WeaponType2LayAcc[LAY_wpn2$(Event.Index)], GfMenuControlBuilder()
						.Motion("cmn_fade_emotion", "fade_in_select")
						.StartDefault());
				}

				uint32 DriverId = GfMenuReference::GetDriver(0);

				This->RefreshArtsList(DriverId, WeaponTypeId);
				This->RefreshBladeList(WeaponTypeLayAcc, WeaponTypeId);
				This->RefreshLevelup(WeaponTypeLayAcc, DriverId, WeaponTypeId);

				StartControl(WeaponTypeLayAcc[LAY_wpn_arts_info], GfMenuControlBuilder()
					.Motion("cmn_fade_motion_lr", "fade_in_l")
					.StartDefault()
					.EndDefault());

				if (bEnableWeapon2)
				{
					ui::ObjAcc WeaponType2LayAcc(WeaponTypeLayAcc.SearchSibling(LAY_wpn2));

					StartControl(WeaponType2LayAcc[LAY_wpn2_arts_info], GfMenuControlBuilder()
						.Motion("cmn_fade_motion_lr", "fade_in_l")
						.StartDefault()
						.EndDefault());
				}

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
				GfMenuObjOperationInfo::Remove(WeaponTypeLayAcc);

				bOperationInfo = false;

				DisableInput(WeaponTypeLayAcc);
				SendEvent(WeaponTypeLayAcc, GfMenuObjEvent_Close());
				SendEvent(WeaponTypeLayAcc.SearchSibling(LAY_arts), GfMenuObjEvent_Open());

				GfMenuObjMainMenu::CloseCharChange();
				GfMenuObjUtil::PlaySeConfirm();
			}
			else if (Event.Action == ui::InputActionType_Cancel)
			{
				GfMenuObjOperationInfo::Remove(WeaponTypeLayAcc);

				bOperationInfo = false;

				SendEvent(This->RootAcc[LAY_main], GfMenuObjEvent_Close());
				DisableInput(WeaponTypeLayAcc);

				GfMenuObjMainMenu::DisableCharChange();
				GfMenuObjUtil::PlaySeCancel();
			}
			else if (Event.Action == ui::InputActionType_Action1)
			{
				uint32 DriverId = GfMenuReference::GetDriver(0);
				uint32 WeaponTypeId = This->WeaponTypeIdRef->GetValue();
				bool bAnyLevelup = false;

				for (uint32 i = 0; i < GF_WEAPON_TYPE_ARTS_MAX; ++i)
				{
					GfMenuDriverArtsInfo ArtsInfo = This->ArtsList->GetContents(i);

					if (This->CheckArtsLevelup(DriverId, WeaponTypeId, ArtsInfo.Id, ArtsInfo.Level) != GfMenuArtsLevelupResult_No)
					{
						bAnyLevelup = true;

						break;
					}
				}

				if (bAnyLevelup)
				{
					DisableInput(WeaponTypeLayAcc);

					uint32 WeaponPoint = GfDataDriver::GetWeaponPoint(DriverId, WeaponTypeId);

					for (uint32 i = 0; i < This->WeaponManualItemList->GetSize(); ++i)
					{
						uint32 WeaponManualItemId = This->WeaponManualItemList->GetId(i);
						uint32 AddPoint = GfDataItem::GetPreciousType(WeaponManualItemId);

						This->WeaponManualItemList->GetContents(i).UserData = (WeaponPoint + AddPoint) > GF_WP_MAX;
					}

					This->Sequence.Call(&GfMenuObjDriverArtsSet::SeqSelectItem);

					GfMenuObjMainMenu::DisableCharChange();
					GfMenuObjCommonStatus::SetInputDisable();
					GfMenuObjMainMenu::SetCloseKeyEnable(false);
				}
				else
				{
					GfMenuManager::OpenCommonWindow(GfMenuCommonWindowId_CannotUseManualAllArtsMaxLevel);
				}
			}
			else if (Event.Action == ui::InputActionType_ToggleStatus)
			{
				GfMenuObjCommonStatus::ToggleDriver();
				GfMenuObjOperationInfo::SetActionText(WeaponTypeLayAcc, ui::InputActionType_ToggleStatus, GfMenuObjCommonStatus::IsOpenDriver() ? 0 : 1);
			}

			break;
		}
		case GfMenuObjEvent_DriverArtsSetOpenWeaponType::EventType:
		{
			const GfMenuObjEvent_DriverArtsSetOpenWeaponType& Event = InEvent.As<GfMenuObjEvent_DriverArtsSetOpenWeaponType>();

			GfMenuBladeListDriverParams BladeListParams;

			BladeListParams.Type = GfMenuBladeListDriverType_Driver;
			BladeListParams.DriverId = GfMenuReference::GetDriver(0);
			BladeListParams.bKeepInvalid = true;

			This->BladeList->SetupFromDriver(BladeListParams);

			if (Event.bClear)
			{
				This->SetupWeaponTypeIcon(WeaponTypeLayAcc);

				ResetInputSelect(WeaponTypeLayAcc);
				SetupInputSelect(WeaponTypeLayAcc, 0, This->WeaponTypeIds.GetSize());
				SetInputPadLineSize(WeaponTypeLayAcc, WEAPON_ICON_ROW_SIZE);
			}

			uint32 DriverId = GfMenuReference::GetDriver(0);
			uint32 WeaponTypeId = This->WeaponTypeIdRef->GetValue();

			This->RefreshLevelup(WeaponTypeLayAcc, DriverId, WeaponTypeId);
			This->RefreshArtsList(DriverId, WeaponTypeId);
			This->RefreshBladeList(WeaponTypeLayAcc, WeaponTypeId);

			if (not bOperationInfo)
			{
				GfMenuObjOperationInfo::Add(WeaponTypeLayAcc);

				bOperationInfo = true;
			}

			GfMenuObjOperationInfo::SetActionText(WeaponTypeLayAcc, ui::InputActionType_ToggleStatus, GfMenuObjCommonStatus::IsOpenDriver() ? 0 : 1);
			GfMenuObjOperationInfo::SetActionEnable(WeaponTypeLayAcc, ui::InputActionType_Action1, not This->WeaponManualItemList->IsEmpty());
			GfMenuObjOperationInfo::SetGuideText(GfMenuOperationGuideId_WeaponSelect, GfMenuOperationInfoGuideType_MainMenu);

			This->RefreshLevelupWeapon(WeaponTypeLayAcc, DriverId);

			StartControl(WeaponTypeLayAcc[LAY_wpn_info], GfMenuControlBuilder()
				.Motion("cmn_fade_motion_lr", "fade_in_l_early")
				.StartDefault(true)
				.EventObj(WeaponTypeLayAcc)
				.EventParam(1));

			StartControl(WeaponTypeLayAcc[LAY_wpn_bg], GfMenuControlBuilder()
				.FadeIn()
				.Duration(GetControlMotionDuration("cmn_fade_motion_lr", "fade_in_r_early"))
				.StartDefault(true));

			if (bEnableWeapon2)
			{
				ui::ObjAcc WeaponType2LayAcc(WeaponTypeLayAcc.SearchSibling(LAY_wpn2));

				StartControl(WeaponType2LayAcc[LAY_wpn2_info], GfMenuControlBuilder()
					.Motion("cmn_fade_motion_lr", "fade_in_l_early")
					.StartDefault(true));

				StartControl(WeaponType2LayAcc[LAY_wpn2_bg], GfMenuControlBuilder()
					.FadeIn()
					.Duration(GetControlMotionDuration("cmn_fade_motion_lr", "fade_in_r_early"))
					.StartDefault(true));
			}

			WeaponTypeLayAcc.SetDisp(true);

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			StartControl(WeaponTypeLayAcc[LAY_wpn_info], GfMenuControlBuilder()
				.Motion("cmn_fade_motion_lr", "fade_out_l_early")
				.StartDefault()
				.EndDefault()
				.EndHide()
				.EventObj(WeaponTypeLayAcc)
				.EventParam(2));
			StartControl(WeaponTypeLayAcc[LAY_wpn_bg], GfMenuControlBuilder()
				.FadeOut()
				.Duration(GetControlMotionDuration("cmn_fade_motion_lr", "fade_in_r_early"))
				.StartDefault());

			if (bEnableWeapon2)
			{
				ui::ObjAcc WeaponType2LayAcc(WeaponTypeLayAcc.SearchSibling(LAY_wpn2));

				StartControl(WeaponType2LayAcc[LAY_wpn2_info], GfMenuControlBuilder()
					.Motion("cmn_fade_motion_lr", "fade_out_l_early")
					.StartDefault()
					.EndDefault()
					.EndHide());
				StartControl(WeaponType2LayAcc[LAY_wpn2_bg], GfMenuControlBuilder()
					.FadeOut()
					.Duration(GetControlMotionDuration("cmn_fade_motion_lr", "fade_in_r_early"))
					.StartDefault());
			}

			break;
		}
		case GfMenuObjEvent_DriverArtsSetReturn::EventType:
		{
			uint32 DriverId = GfMenuReference::GetDriver(0);
			uint32 WeaponTypeId = This->WeaponTypeIdRef->GetValue();

			This->RefreshLevelup(WeaponTypeLayAcc, DriverId, WeaponTypeId);
			This->RefreshLevelupWeapon(WeaponTypeLayAcc, DriverId);

			GfMenuObjOperationInfo::SetActionEnable(WeaponTypeLayAcc, ui::InputActionType_Action1, not This->WeaponManualItemList->IsEmpty());

			EnableInput(WeaponTypeLayAcc);

			GfMenuObjCommonStatus::SetInputEnable();
			GfMenuObjMainMenu::SetCloseKeyEnable(true);
			GfMenuObjMainMenu::OpenCharChange(WeaponTypeLayAcc, GfMainMenuCharChangeMode_Driver, false);

			break;
		}
		case GfMenuObjEvent_CharChange::EventType:
		{
			const GfMenuObjEvent_CharChange& Event = InEvent.As<GfMenuObjEvent_CharChange>();

			GfMenuReference::SetDriver(0, Event.Id);

			WeaponTypeLayAcc.SetDisp(false);

			SendEvent(WeaponTypeLayAcc, GfMenuObjEvent_DriverArtsSetOpenWeaponType(true));

			GfMenuObjCharSelect::ExecCharPosScale(false);

			for (uint32 i = 0; i < This->WeaponTypeObjList->GetSize(); ++i)
			{
				WeaponTypeLayAcc[IMG_wpn_select$(i)].SetDisp(false);
			}

			if (bEnableWeapon2)
			{
				ui::ObjAcc WeaponType2LayAcc(WeaponTypeLayAcc.SearchSibling(LAY_wpn2));

				for (uint32 i = 0; i < This->WeaponTypeObjList->GetSize(); ++i)
				{
					WeaponType2LayAcc[IMG_wpn2_select$(i)].SetDisp(false);
				}
			}

			DisableInput(WeaponTypeLayAcc);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjDriverArtsSet::ArtsListListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc ArtsListLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			This->SetupArtsList(ArtsListLayAcc);

			DisableInput(ArtsListLayAcc);

			ArtsListLayAcc.SetDisp(false);

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				EnableInput(ArtsListLayAcc);
			}

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();

			This->ArtsList->SetIndex(Event.Index);
			This->ArtsIndexRef->SetValue(Event.Index);
			This->SelectArtsIndex = Event.Index;

			This->RefreshArtsSelect(ArtsListLayAcc);

			uint32 DriverId = GfMenuReference::GetDriver(0);
			uint32 WeaponTypeId = This->WeaponTypeIdRef->GetValue();

			This->RefreshArtsLevelup(ArtsListLayAcc, DriverId, WeaponTypeId, Event.Index);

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
				uint32 DriverId = GfMenuReference::GetDriver(0);
				uint32 WeaponTypeId = This->WeaponTypeIdRef->GetValue();

				if (This->SwapArtsIndex != UINT32_MAX)
				{
					mm::Swap(This->ArtsList->GetContents(This->SelectArtsIndex), This->ArtsList->GetContents(This->SwapArtsIndex));

					for (uint32 i = 0; i < GF_DRIVER_ARTS_MAX; ++i)
					{
						GfDataDriver::SetArts(DriverId, WeaponTypeId, i, This->ArtsList->GetContents(i).Id);
					}

					This->SwapArtsIndex = UINT32_MAX;

					GfMenuObjOperationInfo::SetGuideText(GfMenuOperationGuideId_WeaponArtsSelect, GfMenuOperationInfoGuideType_MainMenu);
					GfMenuObjOperationInfo::SetActionEnable(InObjHandle, ui::InputActionType_Action1, true);

					StopControl(ArtsListLayAcc[LAY_arts_input]);

					ArtsListLayAcc[LAY_arts_input].SetDisp(false);

					This->RefreshArtsSelect(ArtsListLayAcc);
					This->RefreshArtsLevelupWeaponPoint(ArtsListLayAcc, DriverId, WeaponTypeId);

					GfMenuObjUtil::PlaySe(GfMenuSeId_Sort);
					GfMenuObjOperationInfo::SetActionEnable(InObjHandle, ui::InputActionType_Action4, true);
					GfMenuObjOperationInfo::SetActionText(InObjHandle, ui::InputActionType_Cancel, 0);
					GfMenuObjUtil::PlaySeConfirm();
				}
				else
				{
					GfMenuDriverArtsInfo ArtsInfo = This->ArtsList->GetContents(This->SelectArtsIndex);

					if (ArtsInfo.Id)
					{
						uint32 ErrorId = 0;

						if (ArtsInfo.Level >= GfDataDriverArts::GetLevelMax(ArtsInfo.Id))
						{
							ErrorId = GfMenuErrorId_AlreadyMaxLevel;
						}
						else if (GfDataDriverArts::GetLevelupWeaponPoint(ArtsInfo.Id, ArtsInfo.Level) > GfDataDriver::GetWeaponPoint(DriverId, WeaponTypeId))
						{
							ErrorId = GfMenuErrorId_NotEnoughWp;
						}

						This->CallContext->Reset();

						if (ErrorId)
						{
							GfMenuObjCommonText::OpenError(This->CallContext, ErrorId, false);
							GfMenuObjUtil::PlaySeCancel();
						}
						else
						{
							GfMenuObjCommonText::Open(This->CallContext, GfMenuCommonWindowId_StrenghtenArt, false);

							SetCallContextEventHandler(This->CallContext, ArtsListLayAcc);
							DisableInput(InObjHandle);

							GfMenuObjMainMenu::SetCloseKeyEnable(false);
							GfMenuObjOperationInfo::SetDisp(false);

							GfMenuObjUtil::PlaySeConfirm();
						}
					}
				}
			}
			else if (Event.Action == ui::InputActionType_Cancel)
			{
				if (This->SwapArtsIndex != UINT32_MAX)
				{
					This->SwapArtsIndex = UINT32_MAX;

					GfMenuObjOperationInfo::SetGuideText(GfMenuOperationGuideId_WeaponArtsSelect, GfMenuOperationInfoGuideType_MainMenu);
					GfMenuObjOperationInfo::SetActionEnable(InObjHandle, ui::InputActionType_Action4, true);
					GfMenuObjOperationInfo::SetActionText(InObjHandle, ui::InputActionType_Cancel, 0);

					This->RefreshArtsSelect(ArtsListLayAcc);
				}
				else
				{
					ArtsListLayAcc[TXT_arts_name$(This->SelectArtsIndex)].LoadDefaultColor();

					SendEvent(ArtsListLayAcc, GfMenuObjEvent_Close());
					SendEvent(This->RootAcc[LAY_wpn], GfMenuObjEvent_DriverArtsSetOpenWeaponType(false));

					GfMenuObjOperationInfo::Remove(ArtsListLayAcc);

					DisableInput(InObjHandle);
				}

				GfMenuObjUtil::PlaySeCancel();
			}
			else if (Event.Action == ui::InputActionType_Action4)
			{
				if (This->SelectArtsIndex != This->SwapArtsIndex and This->SwapArtsIndex == NO_INDEX)
				{
					This->SwapArtsIndex = This->SelectArtsIndex;

					This->RefreshArtsSelect(ArtsListLayAcc);

					GfMenuObjOperationInfo::SetGuideText(GfMenuOperationGuideId_WeaponArtsSwap, GfMenuOperationInfoGuideType_MainMenu);
					GfMenuObjOperationInfo::SetActionEnable(InObjHandle, ui::InputActionType_Action4, false);
					GfMenuObjOperationInfo::SetActionText(InObjHandle, ui::InputActionType_Cancel, 1);

					GfMenuObjUtil::PlaySeConfirm();
				}
			}
			else if (Event.Action == ui::InputActionType_ToggleStatus)
			{
				GfMenuObjCommonStatus::ToggleDriver();
				GfMenuObjOperationInfo::SetActionText(ArtsListLayAcc, ui::InputActionType_ToggleStatus, GfMenuObjCommonStatus::IsOpenDriver() ? 0 : 1);
			}

			break;
		}
		case GfMenuObjEvent_Open::EventType:
		{
			GfMenuObjOperationInfo::Add(ArtsListLayAcc);
			GfMenuObjOperationInfo::SetActionText(ArtsListLayAcc, ui::InputActionType_ToggleStatus, GfMenuObjCommonStatus::IsOpenDriver() ? 0 : 1);
			GfMenuObjOperationInfo::SetGuideText(GfMenuOperationGuideId_WeaponArtsSelect, GfMenuOperationInfoGuideType_MainMenu);

			uint32 DriverId = GfMenuReference::GetDriver(0);
			uint32 WeaponTypeId = This->WeaponTypeIdRef->GetValue();

			mm::InlineArray<uint32, GF_WEAPON_TYPE_ARTS_MAX> ArtsIds;

			uint32 ArtsCount = mm::Math::Max(GfMenuObjUtil::GetEnableDriverArts(ArtsIds, DriverId, WeaponTypeId), GF_DRIVER_ARTS_MAX);

			ResetInputSelect(ArtsListLayAcc);
			SetupInputSelect(ArtsListLayAcc, 0, ArtsCount);

			This->RefreshArtsLevelupWeaponPoint(ArtsListLayAcc, DriverId, WeaponTypeId);

			StartControl(ArtsListLayAcc, GfMenuControlBuilder()
				.Motion("cmn_fade_motion_lr", "fade_in_l_early")
				.StartDefault()
				.EventParam(1));

			if (GfMenuObjCommonStatus::IsOpenDriver())
			{
				GfMenuObjCommonStatus::CloseDriver();

				bDriverStatus = true;
			}
			else
			{
				bDriverStatus = false;
			}

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			if (bDriverStatus)
			{
				GfMenuObjCommonStatus::OpenDriver(GfMenuCommonStatusAlign_Right);
			}

			StartControl(ArtsListLayAcc, GfMenuControlBuilder()
				.Motion("cmn_fade_motion_lr", "fade_out_l_early")
				.StartDefault()
				.EndDefault()
				.EndHide()
				.EventParam(2));

			break;
		}
		case GfMenuObjEvent_CallContextResult::EventType:
		{
			const GfMenuObjEvent_CallContextResult& Event = InEvent.As<GfMenuObjEvent_CallContextResult>();

			if (Event.Id == This->CallContext->GetId())
			{
				if (Event.Result.Value1)
				{
					EnableInput(ArtsListLayAcc);

					GfMenuObjMainMenu::SetCloseKeyEnable(true);
				}
				else
				{
					uint32 DriverId = GfMenuReference::GetDriver(0);
					uint32 WeaponTypeId = This->WeaponTypeIdRef->GetValue();
					GfMenuDriverArtsInfo ArtsInfo = This->ArtsList->GetContents(This->SelectArtsIndex);

					GfGameUtil::ExecDriverArtsLevelUp(DriverId, ArtsInfo.Id, ArtsInfo.Level + 1);

					This->RefreshArtsList(DriverId, WeaponTypeId);
					This->RefreshArtsLevelupWeaponPoint(ArtsListLayAcc, DriverId, WeaponTypeId);
					This->RefreshArtsLevelup(ArtsListLayAcc, DriverId, WeaponTypeId, This->SelectArtsIndex);

					SendEvent(This->RootAcc[LAY_lvup_eff], GfMenuObjEvent_Open());
					DisableInput(ArtsListLayAcc);

					GfMenuObjUtil::PlaySe(GfMenuSeId_GetItem);
				}

				GfMenuObjOperationInfo::SetDisp(true);
			}

			break;
		}
		case GfMenuObjEvent_DriverArtsSetReturn::EventType:
		{
			EnableInput(ArtsListLayAcc);

			GfMenuObjMainMenu::SetCloseKeyEnable(true);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjDriverArtsSet::LevelupListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc LevelupLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			LevelupLayAcc.SetDisp(false);

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			SendEvent(This->RootAcc[LAY_arts], GfMenuObjEvent_DriverArtsSetReturn());

			LevelupLayAcc.SetDisp(false);

			break;
		}
		case GfMenuObjEvent_Open::EventType:
		{
			LevelupLayAcc.SetDisp(true);
			LevelupLayAcc[IMG_lvup_eff].StartAnimation("fade_in");

			StartControl(LevelupLayAcc[TXT_lvup_eff], GfMenuControlBuilder()
				.Motion("cmn_levelup_text_fadein", "fade_in")
				.EndDefault()
				.EndHide());

			StartControl(LevelupLayAcc[TXT_lvup_eff_blur], GfMenuControlBuilder()
				.Motion("cmn_levelup_text_fadein_blur", "fade_in")
				.EndDefault()
				.EndHide()
				.EventObj(LevelupLayAcc));

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}
