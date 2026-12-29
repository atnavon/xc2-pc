#include "GfMenuObjUtil.h"

#include "GfBdat_BTL_Arts_En.h"
#include "GfBdat_BTL_Class.h"
#include "GfBdat_BTL_ElementalCombo.h"
#include "GfBdat_BTL_Enhance.h"
#include "GfBdat_BTL_EnhanceEff.h"
#include "GfBdat_CHR_Bl.h"
#include "GfBdat_CHR_Dr.h"
#include "GfBdat_MNU_BlImageID.h"
#include "GfBdat_MNU_Condition.h"
#include "GfBdat_MNU_DrImageID.h"
#include "GfBdat_MNU_Msg_Mercenaries.h"
#include "GfBdat_MNU_Msg_Reaction.h"
#include "GfBdat_MNU_SoundBgm.h"
#include "GfBdat_MNU_SoundSe.h"
#include "GfBdat_MSG_bld_mercename.h"
#include "GfBdat_MSG_btl_arts_en_ms.h"
#include "GfBdat_MSG_btl_class_ms.h"
#include "GfBdat_MSG_btl_elementalcombo_ms.h"
#include "GfBdat_MSG_menu_class.h"
#include "GfBdat_MSG_menu_enemy_reaction.h"
#include "GfBdat_MSG_menu_ms.h"
#include "GfBdat_RSC_BgmList.h"
#include "GfDataBlade.h"
#include "GfDataDriver.h"
#include "GfDataDriverArts.h"
#include "GfDataFlags.h"
#include "GfDataHana.h"
#include "GfDataManager.h"
#include "GfDataMercenaries.h"
#include "GfDataObjAcc.h"
#include "GfDataParty.h"
#include "GfDataUtil.h"
#include "GfGameCondition.h"
#include "GfGameManager.h"
#include "GfGameParty.h"
#include "GfGameUtil.h"
#include "GfManager.h"
#include "GfMenuBladeList.h"
#include "GfMenuManager.h"
#include "GfMenuObj.h"
#include "GfMenuReference.h"
#include "GfMenuSoundManager.h"
#include "GfMercenariesCommon.h"
#include "GfMomoManager.h"
#include "GfObjAcc.h"
#include "GfObjCommon.h"
#include "GfObjPropertyCharacter.h"
#include "GfObjUtil.h"
#include "GfReqCommand.h"
#include "GfSaveData.h"

#include "bdat/Sheet.h"

#include "btl/ArtsData.h"
#include "btl/Utility.h"

#include "fw/Language.h"
#include "fw/PadManager.h"
#include "fw/ParamList.h"
#include "fw/SoundCommon.h"
#include "fw/SoundManager.h"

#include "ui/ColorLibrary.h"
#include "ui/ObjAcc.h"
#include "ui/ObjPluginDisp.h"
#include "ui/ObjPluginFit.h"
#include "ui/ObjPluginNumber.h"
#include "ui/ObjPluginScrollbar.h"
#include "ui/ObjPluginSync.h"
#include "ui/SelectObjList.h"
#include "ui/Str.h"
#include "ui/Util.h"

const GfMenuParams* GfMenuObjUtil::GetMenuParams()
{
	return GfManager::GetParamList(GfParamList_Menu)->GetParam<GfMenuParams>(0);
}

void GfMenuObjUtil::DockPos(ui::ObjHandle InObjHandle, ui::ObjHandle InDockToObjHandle, ui::DockMode InMode, bool bInAbsolute)
{
	ui::Util::DockObj(InObjHandle, InDockToObjHandle, InMode, bInAbsolute);
}

void GfMenuObjUtil::AddPos(ui::ObjAcc InObjAcc, int16 InX, int16 InY)
{
	InObjAcc.SetPosition(InObjAcc.GetPosition() + mm::Vec2i16(InX, InY));
}

void GfMenuObjUtil::Scale(ui::ObjAcc InObjAcc, float InScale)
{
	InObjAcc.SetScale(InObjAcc.GetScale() * InScale);
}

ui::ObjPluginDisp* GfMenuObjUtil::CreateFollowDispPlugin(ui::ObjHandle InObjHandle, ui::ObjHandle InFollowObjHandle)
{
	ui::ObjPluginDisp* Plugin = ui::ObjPluginDisp::Create(InObjHandle);

	if (not Plugin)
	{
		return nullptr;
	}

	Plugin->SetFollowObjHandle(InFollowObjHandle);

	return Plugin;
}

ui::ObjPluginDock* GfMenuObjUtil::CreateDockPlugin(ui::ObjHandle InObjHandle, ui::ObjHandle InTargetHandle, ui::ObjDockMode InDockMode, ui::ObjDockOffsetMode InOffsetMode, const mm::Vec2i16& InOffset, const mm::Recti16& InClampRect)
{
	ui::ObjPluginDock* Plugin = ui::ObjPluginDock::Create(InObjHandle);

	if (not Plugin)
	{
		return nullptr;
	}

	Plugin->SetTargetObj(InTargetHandle);
	Plugin->SetDockMode(InDockMode);
	Plugin->SetOffsetMode(InOffsetMode);
	Plugin->SetOffset(InOffset);
	Plugin->SetClampRect(InClampRect);

	return Plugin;
}

ui::ObjPluginFit* GfMenuObjUtil::CreateFitPlugin(ui::ObjHandle InObjHandle, ui::ObjHandle InTargetHandle, ui::ObjFitFlags InFlags, const mm::Vec2i16& InBorder, const mm::Vec2i16& InSizeMin, const mm::Vec2i16& InSizeAdd, uint16 InBorderReduction)
{
	ui::ObjPluginFit* Plugin = ui::ObjPluginFit::Create(InObjHandle);

	if (not Plugin)
	{
		return nullptr;
	}

	Plugin->SetTargetObj(InTargetHandle);
	Plugin->SetBorder(InBorder);
	Plugin->SetSizeMin(InSizeMin);
	Plugin->SetSizeAdd(InSizeAdd);
	Plugin->SetBorderReduction(InBorderReduction);
	Plugin->SetFlags(InFlags);

	return Plugin;
}

ui::ObjPluginSync* GfMenuObjUtil::CreateSyncPlugin(ui::ObjHandle InObjHandle, ui::ObjHandle InTargetHandle, ui::ObjSyncFlags InFlags)
{
	ui::ObjPluginSync* Plugin = ui::ObjPluginSync::Create(InObjHandle);

	if (not Plugin)
	{
		return nullptr;
	}

	Plugin->SetTargetObj(InTargetHandle);
	Plugin->SetTargetFlags(InFlags);

	return Plugin;
}

ui::ObjPluginScrollbar* GfMenuObjUtil::CreateScrollbarPlugin(ui::ObjHandle InObjHandle, const ui::ListInfoBase* InList, const ui::Name& InBaseObjName, bool bInScale)
{
	ui::ObjPluginScrollbar* Plugin = ui::ObjPluginScrollbar::Create(InObjHandle, InList, InBaseObjName);

	if (not Plugin)
	{
		return nullptr;
	}

	Plugin->SetScaleEnable(bInScale);

	return Plugin;
}

ui::ObjPluginNumber* GfMenuObjUtil::CreateNumberPlugin(ui::ObjHandle InObjHandle, int32 InValue)
{
	ui::ObjPluginNumber* Plugin = ui::ObjPluginNumber::Create(InObjHandle);

	if (not Plugin)
	{
		return nullptr;
	}

	Plugin->SetMin(InValue);
	Plugin->SetMax(InValue);
	Plugin->SetNumber(InValue);

	return Plugin;
}

ui::ControlCursorSelect* GfMenuObjUtil::CreateCursor(const GfMenuCursorControlParams& InParams)
{
	ui::SelectObjList* SelectObjList = ui::SelectObjList::Create(MM_TAG_CALL(), GfMem_Program);

	if (not SelectObjList)
	{
		return nullptr;
	}

	if (InParams.ObjNameList)
	{
		SelectObjList->PickupObj(InParams.ParentHandle, InParams.ObjNameList);
	}
	else if (InParams.ObjNames)
	{
		ui::ObjAcc ParentAcc(InParams.ParentHandle);

		for (uint32 i = 0; i < InParams.ObjNameCount; ++i)
		{
			if (ui::ObjHandle ObjHandle = ParentAcc[InParams.ObjNames[i]])
			{
				SelectObjList->AddContents(ObjHandle);
			}
		}
	}

	ui::ControlCursorSelect* Cursor = ui::ControlCursorSelect::Create(MM_TAG_CALL(), InParams.CursorHandle, InParams.CursorParams, SelectObjList);

	SelectObjList->Release();

	return Cursor;
}

void GfMenuObjUtil::ChangeCursorTarget(ui::ControlCursorSelect* InCursor, ui::ObjHandle InParentHandle, ui::NameList InNameList)
{
	if (not InCursor)
	{
		return;
	}

	ui::SelectObjList* SelectObjList = InCursor->GetSelectObjList();

	SelectObjList->Clear();
	SelectObjList->PickupObj(InParentHandle, InNameList);
}

void GfMenuObjUtil::ChangeCursorTarget(ui::ControlCursorSelect* InCursor, ui::ObjHandle InParentHandle, const ui::Name* InObjNames, uint32 InObjNameCount)
{
	if (not InCursor)
	{
		return;
	}

	ui::SelectObjList* SelectObjList = InCursor->GetSelectObjList();

	SelectObjList->Clear();

	ui::ObjAcc ParentAcc(InParentHandle);

	for (uint32 i = 0; i < InObjNameCount; ++i)
	{
		if (ui::ObjHandle ObjHandle = ParentAcc[InObjNames[i]])
		{
			SelectObjList->AddContents(ObjHandle);
		}
	}
}

void GfMenuObjUtil::PlaceObjectsVert(ui::SelectObjList* InObjectList, const mm::Vec2i16& InPosition, uint32 InItemHeight)
{
	uint32 ItemCount = InObjectList->GetSize();

	if (not ItemCount)
	{
		return;
	}

	mm::Vec2i16 Pos = InPosition;

	if (mm::Math::Even(ItemCount))
	{
		Pos.Y += InItemHeight / 2;
	}

	Pos.Y -= (ItemCount / 2) * InItemHeight;

	for (uint32 i = 0; i < ItemCount; ++i)
	{
		ui::ObjAcc ObjAcc(InObjectList->GetObj(i));

		ObjAcc.SetPositionCenter(Pos);

		Pos.Y += InItemHeight;
	}
}

void GfMenuObjUtil::PlaceObjectsVert(ui::ObjHandle InRefHandle, ui::NameList InNameList, uint32 InObjCount, const mm::Vec2i16& InPosition, uint32 InItemHeight)
{
	if (not InObjCount)
	{
		return;
	}

	mm::Vec2i16 Pos = InPosition;

	if (mm::Math::Even(InObjCount))
	{
		Pos.Y += InItemHeight / 2;
	}

	Pos.Y -= (InObjCount / 2) * InItemHeight;

	for (uint32 i = 0; i < InObjCount; ++i)
	{
		ui::ObjAcc ObjAcc(InRefHandle, InNameList(i));

		ObjAcc.SetPositionCenter(Pos);

		Pos.Y += InItemHeight;
	}
}

void GfMenuObjUtil::PlaceObjectsHorz(ui::SelectObjList* InSelectObjList, const mm::Vec2i16& InPosition, uint32 InItemWidth)
{
	uint32 ItemCount = InSelectObjList->GetSize();

	if (not ItemCount)
	{
		return;
	}

	mm::Vec2i16 Pos = InPosition;

	if (mm::Math::Even(ItemCount))
	{
		Pos.X += InItemWidth / 2;
	}

	Pos.X -= (ItemCount / 2) * InItemWidth;

	for (uint32 i = 0; i < ItemCount; ++i)
	{
		ui::ObjAcc ObjAcc(InSelectObjList->GetObj(i));

		ObjAcc.SetPositionCenter(Pos);

		Pos.X += InItemWidth;
	}
}

void GfMenuObjUtil::PlaceObjectsHorz(ui::ObjHandle InRefHandle, ui::NameList InNameList, uint32 InObjCount, const mm::Vec2i16& InPosition, uint32 InItemWidth)
{
	if (not InObjCount)
	{
		return;
	}

	mm::Vec2i16 Pos = InPosition;

	if (mm::Math::Even(InObjCount))
	{
		Pos.X += InItemWidth / 2;
	}

	Pos.X -= (InObjCount / 2) * InItemWidth;

	for (uint32 i = 0; i < InObjCount; ++i)
	{
		ui::ObjAcc ObjAcc(InRefHandle, InNameList(i));

		ObjAcc.SetPositionCenter(Pos);

		Pos.X += InItemWidth;
	}
}

void GfMenuObjUtil::PlaceObjectsHorzLeft(ui::ObjHandle InRefHandle, ui::NameList InNameList, uint32 InObjCount, const mm::Vec2i16& InPosition, uint32 InItemWidth)
{
	if (not InObjCount)
	{
		return;
	}

	mm::Vec2i16 Cursor = InPosition;

	for (uint32 i = 0; i < InObjCount; ++i)
	{
		ui::ObjAcc ObjAcc(InRefHandle, InNameList(i));

		ObjAcc.SetPositionCenter(Cursor);

		Cursor.X += InItemWidth;
	}
}

void GfMenuObjUtil::PlaceObjectsHorzRatio(ui::ObjHandle InRefHandle, ui::ObjHandle InPlaceHandle, float InRatio, int16 InOffset)
{
	ui::ObjAcc RefAcc(InRefHandle);
	ui::ObjAcc PlaceAcc(InPlaceHandle);

	mm::Recti16 RefRect = RefAcc.GetRect(false, true);
	mm::Recti16 PlaceRect = PlaceAcc.GetRect(false, true);

	PlaceRect.Size.X += InOffset;

	mm::Vec2i16 PlacePos = PlaceAcc.GetPositionCenter();

	if (PlaceRect.Size.X <= RefRect.Size.X)
	{
		PlacePos.X = RefRect.Pos.X + (PlaceRect.Size.X / 2) + mm::Math::Trunc((RefRect.Size.X - PlaceRect.Size.X) * InRatio);
	}
	else
	{
		PlacePos.X = RefRect.Pos.X + (RefRect.Size.X / 2);
	}

	PlaceAcc.SetPositionCenter(PlacePos);
}

mm::Col3 GfMenuObjUtil::GetPresetColor(const char* InName)
{
	mm::Col3 Color;

	if (ui::ColorLibrary::Get().Find(InName, Color))
	{
		return Color;
	}

	return mm::Col3::Black;
}

fw::SoundHandle GfMenuObjUtil::PlaySe(const char* InName)
{
	if (fw::SoundManager* SoundManager = fw::SoundManager::GetPtr())
	{
		return SoundManager->PlaySe(InName, nullptr, 1.0f, fw::SoundCategory_System);
	}

	return fw::SoundHandle();
}

fw::SoundHandle GfMenuObjUtil::PlaySe(GfMenuSeId InId)
{
	if (fw::SoundManager* SoundManager = fw::SoundManager::GetPtr())
	{
		if (uint32 ResourceId = MNU_SoundSe_resource_id(InId))
		{
			return SoundManager->PlaySe(ResourceId, nullptr, 1.0f, fw::SoundCategory_None);
		}
	}

	return fw::SoundHandle();
}

void GfMenuObjUtil::StopSe(fw::SoundHandle InSeHandle, float InFadeTime)
{
	if (fw::SoundManager* SoundManager = fw::SoundManager::GetPtr())
	{
		SoundManager->Stop(InSeHandle, InFadeTime);
	}
}

fw::SoundHandle GfMenuObjUtil::PlaySeConfirm()
{
	return PlaySe(GfMenuSeId_Confirm);
}

fw::SoundHandle GfMenuObjUtil::PlaySeCancel()
{
	return PlaySe(GfMenuSeId_Cancel);
}

fw::SoundHandle GfMenuObjUtil::PlaySeCursor()
{
	return PlaySe(GfMenuSeId_Cursor);
}

fw::SoundHandle GfMenuObjUtil::PlaySeError()
{
	return PlaySe(GfMenuSeId_Error);
}

fw::SoundHandle GfMenuObjUtil::PlaySeTab()
{
	return PlaySe(GfMenuSeId_Tab);
}

fw::SoundHandle GfMenuObjUtil::PlaySeSort()
{
	return PlaySe(GfMenuSeId_Sort);
}

fw::SoundHandle GfMenuObjUtil::PlaySeAction(ui::InputActionType InType)
{
	switch (InType)
	{
		case ui::InputActionType_Cancel:
		case ui::InputActionType_Close:
			return PlaySeCancel();
		case ui::InputActionType_Confirm:
			return PlaySeConfirm();
	}

	return fw::SoundHandle();
}

fw::SoundHandle GfMenuObjUtil::PlayBgm(GfMenuBgmId InId, bool bInPrepare, fw::SoundCategory InCategory)
{
	if (fw::SoundManager* SoundManager = fw::SoundManager::GetPtr())
	{
		if (uint32 ResourceId = MNU_SoundBgm_resource(InId))
		{
			if (const char* BgmName = mm::String::NullIfEmpty(RSC_BgmList_filename(ResourceId)))
			{
				return SoundManager->PlayBgm(mm::Str128::Format("stream/bgm/%s", BgmName), 1.0f, bInPrepare, InCategory);
			}
		}
	}

	return fw::SoundHandle();
}

void GfMenuObjUtil::StopBgm(fw::SoundHandle InBgmHandle, float InFadeTime)
{
	if (fw::SoundManager* SoundManager = fw::SoundManager::GetPtr())
	{
		SoundManager->Stop(InBgmHandle, InFadeTime);
	}
}

GfSoundHandle GfMenuObjUtil::PlayJingle(GfMenuBgmId InId)
{
	return GfMenuSoundManager::PlayJingle(InId);
}

void GfMenuObjUtil::PlayVibration(fw::PadVibration InVibration)
{
	fw::PadManager::Get().PlayVibration(InVibration);
}

uint16 GfMenuObjUtil::GetButtonIconId(ml::PadButtonBitmap InButtonBitmap)
{
	if (InButtonBitmap.Test(ml::PadButton_Up))
	{
		return 26;
	}
	else if (InButtonBitmap.Test(ml::PadButton_Right))
	{
		return 29;
	}
	else if (InButtonBitmap.Test(ml::PadButton_Down))
	{
		return 27;
	}
	else if (InButtonBitmap.Test(ml::PadButton_Left))
	{
		return 28;
	}
	else if (InButtonBitmap.Test(ml::PadButton_X))
	{
		return 10;
	}
	else if (InButtonBitmap.Test(ml::PadButton_A))
	{
		return 12;
	}
	else if (InButtonBitmap.Test(ml::PadButton_B))
	{
		return 13;
	}
	else if (InButtonBitmap.Test(ml::PadButton_Y))
	{
		return 11;
	}
	else if (InButtonBitmap.Test(ml::PadButton_R1))
	{
		return 19;
	}
	else if (InButtonBitmap.Test(ml::PadButton_R2))
	{
		return 25;
	}
	else if (InButtonBitmap.Test(ml::PadButton_R3))
	{
		return 15;
	}
	else if (InButtonBitmap.Test(ml::PadButton_L1))
	{
		return 18;
	}
	else if (InButtonBitmap.Test(ml::PadButton_L2))
	{
		return 24;
	}
	else if (InButtonBitmap.Test(ml::PadButton_L3))
	{
		return 14;
	}
	else if (InButtonBitmap.Test(ml::PadButton_Minus))
	{
		return 8;
	}
	else if (InButtonBitmap.Test(ml::PadButton_Plus))
	{
		return 9;
	}

	return NO_INDEX;
}

uint16 GfMenuObjUtil::GetPadSelectIconId(ui::PadSelectType InType)
{
	switch (InType)
	{
		case ui::PadSelectType_UpDownPageLeftRight:
			return 30;
		case ui::PadSelectType_LeftRight:
			return 31;
		case ui::PadSelectType_L1R1:
			return 19;
		case ui::PadSelectType_LThumbUpDown:
			return 16;
		case ui::PadSelectType_LThumbLeftRight:
			return 16;
		case ui::PadSelectType_LeftRightLineUpDown:
			return 5;
		case ui::PadSelectType_RThumbUpDown:
			return 17;
		case ui::PadSelectType_RThumbLeftRight:
			return 17;
	}

	return NO_INDEX;
}

uint16 GfMenuObjUtil::GetPointerSelectIconId()
{
	return 17;
}

uint32 GfMenuObjUtil::GetWeaponTypeIconIndex(uint32 InWeaponTypeId)
{
	switch (InWeaponTypeId)
	{
		case GfWeaponTypeId_Monado:
			return 26;
		case GfWeaponTypeId_Knives:
			return 27;
		case GfWeaponTypeId_Uchigatana:
			return 28;
		case GfWeaponTypeId_DualSwords:
			return 29;
	}

	return InWeaponTypeId - 1;
}

static constexpr uint32 CommonBladeIconReplaceTable[][2] =
{
	{ 248, GfIconId_CommonBladeMale1, },
	{ 250, GfIconId_CommonBladeFemale1, },
	{ 252, GfIconId_CommonBladeBrute1, },
	{ 253, GfIconId_CommonBladeAnimal1, },
};

uint16 GfMenuObjUtil::GetFaceIconId(const GfGameData& InGameData, GfObjType InObjType, uint32 InObjId)
{
	if (not InObjId)
	{
		return 0;
	}

	uint32 Scenario = GfDataUtil::GetScenario(InGameData);
	uint16 IconId = 0;

	if (InObjType == GfObjType_Driver)
	{
		IconId = CHR_Dr_Still(InObjId);

		if (InObjId == GfDriverId_Rex)
		{
			if (Scenario > GF_SCENARIO(7, 56))
			{
				IconId = GfIconId_RexAwakening;
			}
			else if (Scenario > GF_SCENARIO(1, 29))
			{
				IconId = GfIconId_RexBeginning;
			}
		}
	}
	else if (InObjType == GfObjType_Blade)
	{
		const GfBladeData& BladeData = GfDataBlade::GetBladeData(InGameData, InObjId);

		IconId = BladeData.StillId;

		if (GfDataBlade::IsCommonBlade(InObjId))
		{
			for (uint32 i = 0; i < mm::CountOf(CommonBladeIconReplaceTable); ++i)
			{
				if (IconId == CommonBladeIconReplaceTable[i][0])
				{
					IconId = CommonBladeIconReplaceTable[i][1];
				}
			}

			uint32 ExtraPartIndex = 0;

			for (uint32 i = 0; i < GF_BLADE_EXTRA_PART_MAX; ++i)
			{
				if (GfDataBlade::IsExtraPart(BladeData, i))
				{
					ExtraPartIndex = i;

					break;
				}
			}

			if (ExtraPartIndex != 0)
			{
				if (IconId == GfIconId_CommonBladeFemale1)
				{
					ExtraPartIndex = mm::Math::WrapExc(ExtraPartIndex + 1, 0, GF_BLADE_EXTRA_PART_MAX);
				}

				IconId += ExtraPartIndex;
			}
		}
		else
		{
			if (InObjId == GfBladeId_Saika)
			{
				if (Scenario > GF_SCENARIO(7, 24))
				{
					IconId = GfIconId_SaikaClearGlasses;
				}
			}
		}
	}

	return IconId;
}

uint16 GfMenuObjUtil::GetFaceIconId(GfObjType InObjType, uint32 InObjId)
{
	return GetFaceIconId(GfDataManager::GetGameData(), InObjType, InObjId);
}

bool GfMenuObjUtil::GetCharImageParams(bool bInBlade, uint32 InId, uint32 InIndex, GfMenuCharImageParams& OutParams)
{
	if (InIndex >= MNU_DrImageID_offs_x_COUNT)
	{
		return false;
	}

	uint32 MenuId = 0;

	if (bInBlade)
	{
		MenuId = GetMenuBladeId(InId);
	}
	else
	{
		if (CHR_Dr->IsValidRowId(InId))
		{
			uint32 IconId = CHR_Dr_Still(InId);

			for (uint32 IterImageId : MNU_DrImageID)
			{
				if (MNU_DrImageID_icon_id(IterImageId) == IconId)
				{
					MenuId = IterImageId;

					break;
				}
			}
		}
	}

	if (not MenuId)
	{
		return false;
	}

	if (bInBlade)
	{
		OutParams.Offset.X = MNU_BlImageID_offs_x(MenuId, InIndex);
		OutParams.Offset.Y = MNU_BlImageID_offs_y(MenuId, InIndex);
		OutParams.Scale = MNU_BlImageID_scale(MenuId, InIndex);
	}
	else
	{
		OutParams.Offset.X = MNU_DrImageID_offs_x(MenuId, InIndex);
		OutParams.Offset.Y = MNU_DrImageID_offs_y(MenuId, InIndex);
		OutParams.Scale = MNU_DrImageID_scale(MenuId, InIndex);
	}

	return true;
}

uint32 GfMenuObjUtil::GetMenuDriverId(uint32 InDriverId)
{
	if (not InDriverId)
	{
		return 0;
	}

	uint32 IconId = GetFaceIconId(GfObjType_Driver, InDriverId);

	for (uint32 IterImageId : MNU_DrImageID)
	{
		if (MNU_DrImageID_icon_id(IterImageId) == IconId)
		{
			return IterImageId;
		}
	}

	return 0;
}

uint32 GfMenuObjUtil::GetMenuBladeId(uint32 InBladeId)
{
	if (not InBladeId)
	{
		return 0;
	}

	uint32 IconId = GetFaceIconId(GfObjType_Blade, InBladeId);
	uint32 MenuId = 0;

	for (uint32 IterImageId : MNU_BlImageID)
	{
		if (MNU_BlImageID_icon_id(IterImageId) == IconId)
		{
			MenuId = IterImageId;

			break;
		}
	}

	if (GfDataBlade::IsCommonBlade(InBladeId))
	{
		uint32 WeaponTypeId = GfDataBlade::GetWeaponTypeId(InBladeId);

		switch (WeaponTypeId)
		{
			case GfWeaponTypeId_Lance:
				MenuId += 4;
				break;
			case GfWeaponTypeId_EtherCannon:
				MenuId += 8;
				break;
			case GfWeaponTypeId_Hammer:
				MenuId += 12;
				break;
			case GfWeaponTypeId_Katana:
				MenuId += 16;
				break;
			case GfWeaponTypeId_Ball:
				MenuId += 20;
				break;
			case GfWeaponTypeId_KnuckleClaws:
				MenuId += 24;
				break;
		}
	}

	return MenuId;
}

bool GfMenuObjUtil::IsInBattleChallengeMap()
{
	return GfGameManager::IsBattleChallengeInstalled() and GfGameManager::GetMapId() == GfMapId_LandOfChallenge;
}

bool GfMenuObjUtil::CheckMenuCondition(uint32 InMenuConditionId)
{
	if (MNU_Condition->IsValidRowId(InMenuConditionId))
	{
		uint32 ConditionId = MNU_Condition_cond(InMenuConditionId);

		return GfGameCondition::IsCondition(ConditionId);
	}

	return false;
}

uint32 GfMenuObjUtil::GetBladeSlotCount()
{
	if (GfDataFlags::Get(GfFlag1_BladeSlotCount3))
	{
		return 3;
	}

	if (GfDataFlags::Get(GfFlag1_BladeSlotCount2))
	{
		return 2;
	}

	return 1;
}

uint32 GfMenuObjUtil::GetBladeSlotCount(const GfGameData& InGameData)
{
	if (GfDataFlags::Get(InGameData.Flags, GfFlag1_BladeSlotCount3))
	{
		return 3;
	}

	if (GfDataFlags::Get(InGameData.Flags, GfFlag1_BladeSlotCount2))
	{
		return 2;
	}

	return 1;
}

uint32 GfMenuObjUtil::GetBladeIdFromDriverSlot(uint32 InDriverId, uint32 InSlotIndex)
{
	for (uint32 i = 0; i < GF_PARTY_MAX; ++i)
	{
		if (GfDataParty::GetDriverId(i) == InDriverId)
		{
			return GetBladeIdFromPartySlot(i, InSlotIndex, false);
		}
	}

	return 0;
}

uint32 GfMenuObjUtil::GetBladeIdFromPartySlot(uint32 InPartyIndex, uint32 InSlotIndex, bool bInBeforeBattle)
{
	if (InPartyIndex < GF_PARTY_MAX)
	{
		uint32 BladeSlot = GetBladeSlot(InPartyIndex, InSlotIndex, bInBeforeBattle);

		if (BladeSlot != NO_INDEX)
		{
			GfDataObjAcc DriverDataAcc(GfObjType_Driver, GfDataParty::GetDriverId(InPartyIndex));

			return GfMomoManager::GetCurrentBladeId(DriverDataAcc.GetBladeId(BladeSlot));
		}
	}

	return 0;
}

uint32 GfMenuObjUtil::GetBladeIdFromPartyBackSlot(uint32 InPartyIndex, uint32 InSlotIndex, bool bInBeforeBattle)
{
	if (GfDataParty::GetDriverId(InPartyIndex) != GfDriverId_Rex)
	{
		return 0;
	}

	uint32 HomuraSlot = NO_INDEX;

	for (uint32 i = 0; i < GF_DRIVER_BLADE_SLOT_MAX; ++i)
	{
		if (GfDataDriver::GetBladeId(GfDriverId_Rex, i) == GfBladeId_Homura)
		{
			HomuraSlot = i;

			break;
		}
	}

	if (HomuraSlot == NO_INDEX)
	{
		return 0;
	}

	uint32 BladeSlot = GetBladeSlot(InPartyIndex, InSlotIndex, bInBeforeBattle);

	if (BladeSlot == NO_INDEX)
	{
		return 0;
	}

	if (BladeSlot != HomuraSlot)
	{
		return 0;
	}

	if (GfDataDriver::GetActiveBladeSlot(GfDriverId_Rex) < GF_DRIVER_BLADE_SLOT_MAX)
	{
		BladeSlot = GF_DRIVER_BLADE_SLOT_HIKARI;
	}

	return GfDataDriver::GetBladeId(GfDriverId_Rex, BladeSlot);
}

GfObjHandle GfMenuObjUtil::GetBladeHandleFromPartySlot(uint32 InPartyIndex, uint32 InSlotIndex, bool bInBeforeBattle)
{
	uint32 BladeSlot = GetBladeSlot(InPartyIndex, InSlotIndex, bInBeforeBattle);

	if (BladeSlot != NO_INDEX)
	{
		return GfGameParty::GetHandleBlade(InPartyIndex, BladeSlot);
	}

	return GfObjHandle();
}

uint32 GfMenuObjUtil::GetBladeSlot(uint32 InPartyIndex, uint32 InSlotIndex, bool bInBeforeBattle)
{
	GfDataObjAcc DriverDataAcc(GfObjType_Driver, GfDataParty::GetDriverId(InPartyIndex));

	if (not DriverDataAcc.IsValid())
	{
		return NO_INDEX;
	}

	if (InSlotIndex == NO_INDEX)
	{
		return DriverDataAcc.GetActiveBladeSlot();
	}

	uint32 BladeSlotCount = GetBladeSlotCount();

	if (InSlotIndex >= BladeSlotCount)
	{
		return NO_INDEX;
	}

	uint32 BladeSlot = DriverDataAcc.GetActiveBladeSlot();

	if (bInBeforeBattle and (GfMenuManager::IsBattleState(GfMenuBattleState_PlayerBattle) or GfMenuManager::IsBattleState(GfMenuBattleState_Battle)))
	{
		uint32 BattleStartBladeSlot = GfGameParty::GetBattleStartBladeSlot(InPartyIndex);

		if (BattleStartBladeSlot != NO_INDEX)
		{
			BladeSlot = BattleStartBladeSlot;
		}
	}

	MM_ASSERT(BladeSlot != NO_INDEX);

	if (DriverDataAcc.GetId() == GfDriverId_Rex)
	{
		if (mm::OneOf(BladeSlot, GF_DRIVER_BLADE_SLOT_HIKARI, GF_DRIVER_BLADE_SLOT_PNEUMA))
		{
			for (uint32 i = 0; i < GF_DRIVER_BLADE_SLOT_MAX; ++i)
			{
				if (DriverDataAcc.GetBladeId(i) == GfBladeId_Homura)
				{
					BladeSlot = i;

					break;
				}
			}
		}
	}

	BladeSlot += InSlotIndex;

	if (BladeSlot >= BladeSlotCount)
	{
		BladeSlot -= BladeSlotCount;
	}

	if (DriverDataAcc.GetId() == GfDriverId_Rex and DriverDataAcc.GetBladeId(BladeSlot) == GfBladeId_Homura)
	{
		if (DriverDataAcc.GetActiveBladeSlot() == GF_DRIVER_BLADE_SLOT_PNEUMA)
		{
			BladeSlot = GF_DRIVER_BLADE_SLOT_PNEUMA;
		}
		else if (bInBeforeBattle)
		{
			if (GfMenuReference::GetHomuraModeInBattle() == GfHomuraMode_Hikari)
			{
				BladeSlot = GF_DRIVER_BLADE_SLOT_HIKARI;
			}
		}
		else if (GfDataBlade::IsHikariCurrent())
		{
			BladeSlot = GF_DRIVER_BLADE_SLOT_HIKARI;
		}
	}

	return BladeSlot;
}

uint32 GfMenuObjUtil::GetBladeRevType(uint32 InBladeId)
{
	if (GfDataBlade::GetHpMaxRev(InBladeId) / 100.0f > 0.0f)
	{
		return 1;
	}

	if (GfDataBlade::GetStrengthRev(InBladeId) / 100.0f > 0.0f)
	{
		return 2;
	}

	if (GfDataBlade::GetEtherRev(InBladeId) / 100.0f > 0.0f)
	{
		return 3;
	}

	if (GfDataBlade::GetDexterityRev(InBladeId) / 100.0f > 0.0f)
	{
		return 4;
	}

	if (GfDataBlade::GetAgilityRev(InBladeId))
	{
		return 5;
	}

	if (GfDataBlade::GetLuckRev(InBladeId))
	{
		return 6;
	}

	return 0;
}

int32 GfMenuObjUtil::GetBladeRev(uint32 InBladeId)
{
	uint32 RevType = GetBladeRevType(InBladeId);
	uint32 Value;

	switch (RevType)
	{
		case 1:
			Value = GfDataBlade::GetHpMaxRev(InBladeId);
			break;
		case 2:
			Value = GfDataBlade::GetStrengthRev(InBladeId);
			break;
		case 3:
			Value = GfDataBlade::GetEtherRev(InBladeId);
			break;
		case 4:
			Value = GfDataBlade::GetDexterityRev(InBladeId);
			break;
		case 5:
			Value = GfDataBlade::GetAgilityRev(InBladeId);
			break;
		case 6:
			Value = GfDataBlade::GetLuckRev(InBladeId);
			break;
		default:
			return 0;
	}

	return mm::Math::Round(Value / 100.0f * 100.0f);
}

void GfMenuObjUtil::SetFavorite(uint32 InBladeId, bool bInEnable)
{
	if (mm::OneOf(InBladeId, GfBladeId_Homura, GfBladeId_Hikari))
	{
		GfDataBlade::SetFavorite(GfBladeId_Homura, bInEnable);
		GfDataBlade::SetFavorite(GfBladeId_Hikari, bInEnable);
	}
	else if (mm::OneOf(InBladeId, GfBladeId_HanaJS, GfBladeId_HanaJK, GfBladeId_HanaJD))
	{
		GfDataBlade::SetFavorite(GfBladeId_HanaJS, bInEnable);
		GfDataBlade::SetFavorite(GfBladeId_HanaJK, bInEnable);
		GfDataBlade::SetFavorite(GfBladeId_HanaJD, bInEnable);
	}
	else if (GfMomoManager::IsMomo(InBladeId))
	{
		GfDataBlade::SetFavorite(GfBladeId_Momo, bInEnable);
		GfDataBlade::SetFavorite(GfBladeId_MomoImaginary, bInEnable);
	}
	else
	{
		GfDataBlade::SetFavorite(InBladeId, bInEnable);
	}
}

bool GfMenuObjUtil::IsBladeFavorite(uint32 InBladeId)
{
	return GfDataBlade::IsFavorite(InBladeId);
}

bool GfMenuObjUtil::IsBladeReleasable(uint32 InBladeId)
{
	if (not GfMenuObjUtil::IsBladeSelectable(InBladeId)
		or GfDataBlade::IsReleaseLock(InBladeId)
		or GfDataBlade::IsFavorite(InBladeId)
		or GfDataBlade::GetRexDefaultCommonBladeId() == InBladeId)
	{
		return false;
	}

	if (GfDataBlade::GetCreatorDriverId(InBladeId) == GfDriverId_Rex
		and IsLastBlade(InBladeId))
	{
		return false;
	}

	return true;
}

bool GfMenuObjUtil::IsBladeSelectable(uint32 InBladeId, const GfMenuBladeList* InTeamBladeList)
{
	if (not InBladeId)
	{
		return false;
	}

	if (GfDataBlade::IsActivateDriver(InBladeId))
	{
		return false;
	}

	if (GfDataMercenaries::GetTeamIdByBlade(InBladeId))
	{
		return false;
	}

	if (InTeamBladeList and InTeamBladeList->FindId(InBladeId) != NO_INDEX)
	{
		return false;
	}

	return true;
}

bool GfMenuObjUtil::IsValidBlade(uint32 InBladeId)
{
	return InBladeId and not GfDataBlade::IsDummyBlade(InBladeId);
}

bool GfMenuObjUtil::IsScenarioBlade(uint32 InBladeId)
{
	return InBladeId == GfBladeId_Wadatsumi or GfDataBlade::IsRegularBlade(InBladeId);
}

bool GfMenuObjUtil::IsBladeDifferentImage(uint32 InBladeId1, uint32 InBladeId2)
{
	return GfMenuObjUtil::GetMenuBladeId(InBladeId1) != GfMenuObjUtil::GetMenuBladeId(InBladeId2);
}

bool GfMenuObjUtil::IsBladeHana(uint32 InBladeId)
{
	return GfDataHana::IsValid(InBladeId);
}

bool GfMenuObjUtil::IsBattle(GfObjHandle InObjHandle)
{
	GfObjAcc ObjAcc(InObjHandle);

	if (ObjAcc.GetType() == GfObjType_Enemy)
	{
		if (GfObjPropertyCharacter* PropertyCharacter = GfObjUtil::GetPropertyCharacter(InObjHandle))
		{
			return PropertyCharacter->bBattle;
		}
	}

	return false;
}

bool GfMenuObjUtil::IsEnemyNamed(GfObjHandle InObjHandle)
{
	GfDataObjAcc DataAcc(InObjHandle);

	if (GfEnemyData* EnemyData = DataAcc.GetEnemyData())
	{
		if (EnemyData->Flags & GfEnemyDataFlag_Named)
		{
			return true;
		}
	}

	return false;
}

bool GfMenuObjUtil::IsEnemyBoss(GfObjHandle InObjHandle)
{
	GfDataObjAcc DataAcc(InObjHandle);

	if (GfEnemyData* EnemyData = DataAcc.GetEnemyData())
	{
		if (EnemyData->Flags & GfEnemyDataFlag_Boss)
		{
			return true;
		}
	}

	return false;
}

bool GfMenuObjUtil::IsVoiceSkip()
{
	return ui::Util::GetPadData().Down.TestAny(ml::PadButton_A, ml::PadButton_B);
}

bool GfMenuObjUtil::IsCustomizeEnableDriver(uint32 InDriverId)
{
	if (mm::OneOf(InDriverId, GfDriverId_Shin, GfDriverId_Shin_Pc, GfDriverId_Metsu))
	{
		return false;
	}

	if (GfDataUtil::GetScenario() > GF_SCENARIO(2, 0))
	{
		return true;
	}

	if (InDriverId == GfDriverId_Rex)
	{
		return true;
	}

	return false;
}

bool GfMenuObjUtil::IsCustomizeEnableBlade(uint32 InBladeId)
{
	if (InBladeId == GfBladeId_Zantetsu_Metsu)
	{
		return false;
	}

	if (GfDataUtil::GetScenario() > GF_SCENARIO(2, 0))
	{
		return true;
	}

	return false;
}

bool GfMenuObjUtil::HasHomura(uint32 InDriverId)
{
	GfDataObjAcc DriverDataAcc(GfObjType_Driver, InDriverId);

	if (DriverDataAcc.IsValid()
		and GfDataBlade::GetCreatorDriverId(GfBladeId_Homura) == InDriverId
		and not GfDataBlade::IsActivateUnuse(GfBladeId_Homura))
	{
		return true;
	}

	return false;
}

bool GfMenuObjUtil::IsLeaderBladeEnable()
{
	uint32 DriverId = GfDataParty::GetDriverId(0);
	uint32 BladeId = GfDataDriver::GetBladeId(DriverId, NO_INDEX);

	return BladeId and not GfDataBlade::IsDummyBlade(BladeId);
}

bool GfMenuObjUtil::IsBladeNoBuildWeapon(uint32 InBladeId)
{
	return GfDataBlade::IsIraBlade(InBladeId);
}

bool GfMenuObjUtil::IsLastBlade(uint32 InBladeId, const GfMenuBladeList* InExcludeBladeList)
{
	GfBladeIdList BladeIds;

	GfDataBlade::GetListPartyForm(BladeIds);
	GfDataBlade::GetListReserve(BladeIds);

	uint32 CreatorDriverId = GfDataBlade::GetCreatorDriverId(InBladeId);
	uint32 BladeCount = BladeIds.CountWhere([&](uint32 IterBladeId)
	{
		if (not mm::OneOf(IterBladeId, GfBladeId_Suzaku, GfBladeId_Momo, GfBladeId_MomoImaginary)
			and GfDataBlade::IsReleaseLock(IterBladeId))
		{
			return false;
		}

		if (InExcludeBladeList and InExcludeBladeList->FindId(IterBladeId) != NO_INDEX)
		{
			return false;
		}

		return GfDataBlade::GetCreatorDriverId(IterBladeId) == CreatorDriverId;
	});

	return BladeCount <= 1;
}

bool GfMenuObjUtil::IsLastEngagedBlade(uint32 InBladeId)
{
	uint32 DriverId = GfDataBlade::GetDriverId(InBladeId);

	if (not DriverId)
	{
		return false;
	}

	GfBladeIdList BladeIds;

	GfMenuObjUtil::GetDriverBladeIds(DriverId, BladeIds, false);

	return BladeIds.GetSize() <= 1;
}

ui::Str GfMenuObjUtil::GetClassName(uint32 InClassId)
{
	return ui::Str(btl_class_ms, BTL_Class_Name(InClassId));
}

ui::Str GfMenuObjUtil::GetClassBuffName(uint32 InClassId, uint32 InBuffIndex)
{
	uint32 Index = 0;

	if (BTL_Class_DamageDown(InClassId))
	{
		if (Index++ == InBuffIndex)
		{
			return ui::Str(menu_class, 1);
		}
	}

	if (BTL_Class_DamageUP(InClassId))
	{
		if (Index++ == InBuffIndex)
		{
			return ui::Str(menu_class, 2);
		}
	}

	if (BTL_Class_HealUP(InClassId))
	{
		if (Index++ == InBuffIndex)
		{
			return ui::Str(menu_class, 3);
		}
	}

	if (int8 Value = BTL_Class_AutoHate(InClassId))
	{
		if (Index++ == InBuffIndex)
		{
			if (Value > 0)
			{
				return ui::Str(menu_class, 4);
			}
			else if (Value < 0)
			{
				return ui::Str(menu_class, 6);
			}
		}
	}

	if (int8 Value = BTL_Class_ArtsHate(InClassId))
	{
		if (Index++ == InBuffIndex)
		{
			if (Value > 0)
			{
				return ui::Str(menu_class, 5);
			}
			else if (Value < 0)
			{
				return ui::Str(menu_class, 7);
			}
		}
	}

	return ui::Str();
}

uint32 GfMenuObjUtil::GetClassBuffLevel(uint32 InClassId, uint32 InBuffIndex)
{
	uint32 Index = 0;

	if (BTL_Class_DamageDown(InClassId))
	{
		if (Index++ == InBuffIndex)
		{
			return BTL_Class_DamageDownNum(InClassId);
		}
	}

	if (BTL_Class_DamageUP(InClassId))
	{
		if (Index++ == InBuffIndex)
		{
			return BTL_Class_DamageUPNum(InClassId);
		}
	}

	if (BTL_Class_HealUP(InClassId))
	{
		if (Index++ == InBuffIndex)
		{
			return BTL_Class_HealUPNum(InClassId);
		}
	}

	if (BTL_Class_AutoHate(InClassId))
	{
		if (Index++ == InBuffIndex)
		{
			return BTL_Class_AutoHateNum(InClassId);
		}
	}

	if (BTL_Class_ArtsHate(InClassId))
	{
		if (Index++ == InBuffIndex)
		{
			return BTL_Class_ArtsHateNum(InClassId);
		}
	}

	return 0;
}

uint32 GfMenuObjUtil::GetClassBuffValue(uint32 InClassId, uint32 InBuffIndex)
{
	uint32 Index = 0;

	if (int8 Value = BTL_Class_DamageDown(InClassId))
	{
		if (Index++ == InBuffIndex)
		{
			return mm::Math::Abs(Value);
		}
	}

	if (int8 Value = BTL_Class_DamageUP(InClassId))
	{
		if (Index++ == InBuffIndex)
		{
			return mm::Math::Abs(Value);
		}
	}

	if (int8 Value = BTL_Class_HealUP(InClassId))
	{
		if (Index++ == InBuffIndex)
		{
			return mm::Math::Abs(Value);
		}
	}

	if (int8 Value = BTL_Class_AutoHate(InClassId))
	{
		if (Index++ == InBuffIndex)
		{
			return mm::Math::Abs(Value);
		}
	}

	if (int8 Value = BTL_Class_ArtsHate(InClassId))
	{
		if (Index++ == InBuffIndex)
		{
			return mm::Math::Abs(Value);
		}
	}

	return 0;
}

GfMenuCanDisengageBladeResult GfMenuObjUtil::CanDisengageBlade(uint32 InBladeId, uint32 InSourceDriverId, const GfBladeIdList* InExcludeBladeIds)
{
	if (not InBladeId)
	{
		return GfMenuCanDisengageBladeResult_Allowed;
	}

	uint32 DriverId = GfDataBlade::GetDriverId(InBladeId);

	if (InBladeId == GfBladeId_Wadatsumi or GfDataBlade::IsRegularBlade(InBladeId))
	{
		if (InSourceDriverId != GfDriverId_Rex or not GfGameManager::IsRexAwakening())
		{
			if (InBladeId == GfBladeId_Suzaku)
			{
				if (DriverId == GfDriverId_Vandamme)
				{
					return GfMenuCanDisengageBladeResult_Disallowed;
				}
			}
			else
			{
				if (DriverId)
				{
					if (not mm::OneOf(InBladeId, GfBladeId_Nia, GfBladeId_Wadatsumi) and DriverId == GfDataBlade::GetCreatorDriverId(InBladeId))
					{
						return GfMenuCanDisengageBladeResult_Disallowed;
					}
				}
			}
		}
	}

	if (not DriverId)
	{
		return GfMenuCanDisengageBladeResult_Allowed;
	}

	if (InSourceDriverId and DriverId != InSourceDriverId and GfDataDriver::GetBladeId(DriverId, NO_INDEX) == InBladeId)
	{
		return GfMenuCanDisengageBladeResult_OtherDriverTopPosition;
	}

	GfBladeIdList AvailableBladeIds;

	GfDataBlade::GetListDriver(AvailableBladeIds, DriverId);

	for (uint32 i = 0; i < AvailableBladeIds.GetSize(); ++i)
	{
		if (AvailableBladeIds[i] == GfBladeId_Hikari and GfDataBlade::GetBladeSlot(GfBladeId_Hikari) == GF_DRIVER_BLADE_SLOT_HIKARI)
		{
			AvailableBladeIds.RemoveAt(i);

			i--;
		}
		else if (AvailableBladeIds[i] == GfBladeId_Pneuma and GfDataBlade::GetBladeSlot(GfBladeId_Pneuma) == GF_DRIVER_BLADE_SLOT_PNEUMA)
		{
			AvailableBladeIds.RemoveAt(i);

			i--;
		}
	}

	if (InExcludeBladeIds and not InExcludeBladeIds->IsEmpty())
	{
		for (uint32 i = 0; i < AvailableBladeIds.GetSize(); ++i)
		{
			uint32 AvailableBladeId = AvailableBladeIds[i];

			if (AvailableBladeId == GfBladeId_Homura
				and GfDataBlade::IsHikariCurrent()
				and GfDataBlade::GetBladeSlot(GfBladeId_Hikari) == GF_DRIVER_BLADE_SLOT_HIKARI)
			{
				AvailableBladeId = GfBladeId_Hikari;
			}

			if (InExcludeBladeIds->Contains(AvailableBladeId))
			{
				AvailableBladeIds.RemoveAt(i);
				i--;
			}
		}
	}

	if (AvailableBladeIds.GetSize() <= 1)
	{
		return GfMenuCanDisengageBladeResult_CantMoveTopPosition;
	}

	return GfMenuCanDisengageBladeResult_Allowed;
}

void GfMenuObjUtil::SetupPartyDrivers(const GfDriverIdList& InDriverIdList)
{
	if (InDriverIdList.IsEmpty())
	{
		return;
	}

	GfPartySetupParams PartySetupParams;

	for (uint32 i = 0; i < InDriverIdList.GetSize(); ++i)
	{
		if (uint32 DriverId = InDriverIdList[i])
		{
			GfPartyMemberInfo& PartyMemberInfo = PartySetupParams.PartyInfo.Members[i];
			GfDataObjAcc DriverDataAcc(GfObjType_Driver, DriverId);

			PartyMemberInfo.DriverId = DriverId;
			PartyMemberInfo.BladeSlot = DriverDataAcc.GetActiveBladeSlot();

			uint32 BladeSlotCount = GfDataDriver::GetBladeSlotCount(DriverId);

			for (uint32 j = 0; j < BladeSlotCount; ++j)
			{
				PartyMemberInfo.BladeIds[j] = DriverDataAcc.GetBladeId(j);
			}
		}
	}

	GfReqCommand::ReqChangeParty(PartySetupParams);
}

bool GfMenuObjUtil::GetArtsIconInfo(uint32 InId, uint32 InLevel, GfMenuArtsIconInfo& OutIconInfo)
{
	if (not InId)
	{
		return false;
	}

	OutIconInfo.Type = 0;
	OutIconInfo.Enhance = 0;
	OutIconInfo.Reaction = 0;
	OutIconInfo.Range = GfArtsRange_OneTarget;

	const btl::ArtsData& ArtsData = btl::Utility::GetArtsData(btl::ArtsDataType_Driver, InId);

	if (ArtsData.GetArtsType() == GfArtsType_Heal)
	{
		OutIconInfo.Type = 12;

		if (ArtsData.GetTargetType() == btl::ArtsTargetType_Party)
		{
			OutIconInfo.Range = GfArtsRange_All;
		}
	}
	else if (ArtsData.GetArtsType() == GfArtsType_Guard)
	{
		OutIconInfo.Type = 13;
	}
	else
	{
		if (InLevel > 0 and InLevel <= btl::ARTS_LEVEL_MAX)
		{
			if (uint32 EnhanceId = ArtsData.GetEnhanceId(InLevel))
			{
				if (uint32 EnhanceEffectId = BTL_Enhance_EnhanceEffect(EnhanceId))
				{
					OutIconInfo.Enhance = 4 + BTL_EnhanceEff_Icon(EnhanceEffectId);
				}
			}
		}

		uint32 TimingCount = ArtsData.GetTimingCount();

		for (uint32 i = 0; i < TimingCount; ++i)
		{
			bool bStop = false;

			switch (ArtsData.GetTimingEffect(i))
			{
				case btl::ArtsTimingEffectType_None:
					break;
				case btl::ArtsTimingEffectType_Break:
					OutIconInfo.Reaction = 3;
					break;
				case btl::ArtsTimingEffectType_Down:
					OutIconInfo.Reaction = 4;
					break;
				case btl::ArtsTimingEffectType_Rising:
					OutIconInfo.Reaction = 5;
					break;
				case btl::ArtsTimingEffectType_Smash:
					OutIconInfo.Reaction = 6;
					break;
				case btl::ArtsTimingEffectType_KnockbackLvl1:
				case btl::ArtsTimingEffectType_KnockbackLvl2:
				case btl::ArtsTimingEffectType_KnockbackLvl3:
				case btl::ArtsTimingEffectType_KnockbackLvl4:
				case btl::ArtsTimingEffectType_KnockbackLvl5:
					OutIconInfo.Reaction = 1;
					break;
				case btl::ArtsTimingEffectType_BlowLvl1:
				case btl::ArtsTimingEffectType_BlowLvl2:
				case btl::ArtsTimingEffectType_BlowLvl3:
				case btl::ArtsTimingEffectType_BlowLvl4:
				case btl::ArtsTimingEffectType_BlowLvl5:
					OutIconInfo.Reaction = 2;
					break;
				default:
					bStop = true;
					break;
			}

			if (bStop)
			{
				break;
			}
		}

		switch (ArtsData.GetRangeType())
		{
			case btl::ArtsRangeType_Circle:
			case btl::ArtsRangeType_UpDown:
				OutIconInfo.Range = GfArtsRange_Circle;
				break;
			case btl::ArtsRangeType_Front:
			case btl::ArtsRangeType_Back:
			case btl::ArtsRangeType_FrontBack:
				OutIconInfo.Range = GfArtsRange_Ahead;
				break;
		}

		if (not OutIconInfo.Reaction)
		{
			OutIconInfo.Type = 4 + ArtsData.GetIcon();
		}
	}

	return true;
}

GfAttribute GfMenuObjUtil::GetElementalComboAttribute(uint32 InElementalComboId)
{
	if (not InElementalComboId)
	{
		return GfAttribute_None;
	}

	return (GfAttribute)BTL_ElementalCombo_Atr(InElementalComboId);
}

const char* GfMenuObjUtil::GetElementalComboAttributeColor(uint32 InElementalComboId)
{
	GfAttribute Attribute = GetElementalComboAttribute(InElementalComboId);

	if (Attribute == GfAttribute_None)
	{
		return nullptr;
	}

	static constexpr const char* NameTable[] =
	{
		"elemental01",
		"elemental02",
		"elemental03",
		"elemental04",
		"elemental05",
		"elemental06",
		"elemental07",
		"elemental08",
	};

	return NameTable[Attribute - 1];
}

ui::Str GfMenuObjUtil::GetElementalComboName(uint32 InElementalComboId)
{
	if (uint32 TextId = BTL_ElementalCombo_Name(InElementalComboId))
	{
		return ui::Str(btl_elementalcombo_ms, TextId);
	}
	else if (const char* DebugName = BTL_ElementalCombo_DebugName(InElementalComboId))
	{
		return ui::Str(DebugName, false);
	}
	else
	{
		return ui::Str();
	}
}

ui::Str GfMenuObjUtil::GetFightComboName(btl::FightComboType InFightComboType)
{
	return ui::Str(menu_enemy_reaction, MNU_Msg_Reaction_name(InFightComboType));
}

ui::Str GfMenuObjUtil::GetEnemyArtsName(uint32 InArtsId)
{
	return ui::Str(btl_arts_en_ms, BTL_Arts_En_Name(InArtsId));
}

uint32 GfMenuObjUtil::GetEnableDriverArts(mm::InlineArray<uint32, GF_WEAPON_TYPE_ARTS_MAX>& OutArtsIds, uint32 InDriverId, uint32 InWeaponTypeId)
{
	mm::InlineArray<uint32, GF_DRIVER_ARTS_MAX> SlotArtsIds;
	mm::InlineArray<uint32, GF_WEAPON_TYPE_ARTS_MAX> EnableArtsIds;

	for (uint32 i = 0; i < GF_DRIVER_ARTS_MAX; ++i)
	{
		SlotArtsIds[i] = GfDataDriver::GetArts(InDriverId, InWeaponTypeId, i);
	}

	GfDataDriverArts::GetEnableArts(EnableArtsIds, InDriverId, InWeaponTypeId);

	uint32 ArtCount = 0;

	for (uint32 i = 0; i < GF_DRIVER_ARTS_MAX; ++i)
	{
		OutArtsIds[i] = SlotArtsIds[i];

		if (OutArtsIds[i])
		{
			ArtCount++;
		}
	}

	for (uint32 EnableArtId : EnableArtsIds)
	{
		if (GfDataDriver::GetArtsLevel(InDriverId, EnableArtId) > 0)
		{
			if (not SlotArtsIds.Contains(EnableArtId))
			{
				OutArtsIds[GF_DRIVER_ARTS_MAX] = EnableArtId;

				ArtCount++;

				break;
			}
		}
	}

	return ArtCount;
}

void GfMenuObjUtil::GetDriverBladeIds(uint32 InDriverId, GfBladeIdList& OutBladeIds, bool bInAllowDummy)
{
	GfDataObjAcc DriverDataAcc(GfObjType_Driver, InDriverId);

	if (not DriverDataAcc.IsValid())
	{
		return;
	}

	uint32 ActiveBladeId = DriverDataAcc.GetBladeId();

	if (not IsValidBlade(ActiveBladeId))
	{
		return;
	}

	OutBladeIds.Add(ActiveBladeId);

	uint32 BladeSlotCount = GetBladeSlotCount();

	for (uint32 i = 1; i < BladeSlotCount; ++i)
	{
		uint32 BladeId = GetBladeIdFromDriverSlot(DriverDataAcc.GetId(), i);

		if (bInAllowDummy or IsValidBlade(BladeId))
		{
			OutBladeIds.Add(BladeId);
		}
	}
}

ui::Str GfMenuObjUtil::GetBladeTeamName(uint32 InBladeId)
{
	if (not InBladeId)
	{
		return ui::Str();
	}

	if (not GfDataBlade::IsCommonBlade(InBladeId))
	{
		if (uint32 TextId = CHR_Bl_MerceName(InBladeId))
		{
			return ui::Str(bld_mercename, TextId);
		}

		return ui::Str();
	}

	ui::Str BladeName = GfDataBlade::GetName(InBladeId);
	ui::Str TeamLabel(menu_ms, MNU_Msg_Mercenaries_name(20));
	fw::LanguageType Language = fw::Language::GetTextLanguage();
	mm::Str256 TeamName;

	if (mm::OneOf(Language, fw::LanguageType_US, fw::LanguageType_FR, fw::LanguageType_IT, fw::LanguageType_ES))
	{
		TeamName.Append(TeamLabel.GetStr(""));
		TeamName.Append(' ');
		TeamName.Append(BladeName.GetStr(""));
	}
	else
	{
		TeamName.Append(BladeName.GetStr(""));
		TeamName.Append(TeamLabel.GetStr(""));
	}

	return ui::Str(TeamName, true);
}

uint32 GfMenuObjUtil::GetMissionConditionBladeCount(const GfMercenariesMissionConditionInfo& InCondition, const GfMenuBladeList* InBladeList)
{
	uint32 Count = 0;

	for (uint32 i = 0; i < InBladeList->GetSize(); ++i)
	{
		uint32 BladeId = InBladeList->GetId(i);

		if (not BladeId)
		{
			continue;
		}

		GfDataObjAcc BladeDataAcc(GfObjType_Blade, BladeId);
		bool bMatch = false;

		switch (InCondition.ConditionType)
		{
			case GfMercenariesRequestConditionType_WeaponType:
			{
				bMatch = BladeDataAcc.GetWeaponTypeId() == InCondition.Param1;

				break;
			}
			case GfMercenariesRequestConditionType_Power:
			{
				bMatch = GfDataBlade::GetPower(BladeId) >= InCondition.Param2;

				break;
			}
			case GfMercenariesRequestConditionType_Race:
			{
				bMatch = GfDataBlade::GetQuestRace(BladeId) == InCondition.Param1;

				break;
			}
			case GfMercenariesRequestConditionType_Gender:
			{
				bMatch = BladeDataAcc.GetGender() == InCondition.Param1;

				break;
			}
			case GfMercenariesRequestConditionType_Arts:
			{
				for (uint32 j = 0; j < GF_BLADE_ARTS_MAX; ++j)
				{
					if (BladeDataAcc.GetBladeArtsId(j) == InCondition.Param1 and BladeDataAcc.GetBladeArtsLevel(j) >= InCondition.Param2)
					{
						bMatch = true;

						break;
					}
				}

				break;
			}
			case GfMercenariesRequestConditionType_FieldSkill:
			{
				for (uint32 j = 0; j < GF_BLADE_FIELD_SKILL_MAX; ++j)
				{
					if (BladeDataAcc.GetBladeFieldSkillId(j) == InCondition.Param1 and BladeDataAcc.GetBladeFieldSkillLevel(j) >= InCondition.Param2)
					{
						bMatch = true;

						break;
					}
				}

				break;
			}
			case GfMercenariesRequestConditionType_Attribute:
			{
				bMatch = BladeDataAcc.GetAttribute() == InCondition.Param1;

				break;
			}
		}

		if (bMatch)
		{
			Count++;
		}
	}

	return Count;
}

bool GfMenuObjUtil::CheckMissionCondition(uint32 InMissionId, const GfMenuBladeList* InBladeList)
{
	if (not InBladeList)
	{
		return false;
	}

	if (GfDataMercenaries::GetMissionState(InMissionId) != GfMercenariesMissionState_Ready)
	{
		return false;
	}

	GfMercenariesMissionConditionInfo Condition;

	for (uint32 i = 0; i < GF_MERC_MISSION_COND_MAX; ++i)
	{
		if (GfDataMercenaries::GetMissionCondition(Condition, InMissionId, i))
		{
			uint32 Count = GetMissionConditionBladeCount(Condition, InBladeList);

			if (Count < Condition.RequiredBladeCount)
			{
				return false;
			}
		}
	}

	return true;
}
