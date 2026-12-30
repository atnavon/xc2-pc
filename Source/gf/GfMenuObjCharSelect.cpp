#include "GfMenuObjCharSelect.h"

#include "GfBdat_MNU_CharBladeOrder.h"
#include "GfBdat_MNU_CharDriverOrder.h"
#include "GfBdat_MNU_CharHanaOrder.h"
#include "GfBdat_MSG_menu_ms.h"
#include "GfDataBlade.h"
#include "GfDataDriver.h"
#include "GfDataHana.h"
#include "GfDataItem.h"
#include "GfDataObjAcc.h"
#include "GfDataParty.h"
#include "GfDataUtil.h"
#include "GfGameManager.h"
#include "GfGameParty.h"
#include "GfGameUtil.h"
#include "GfGameVoice.h"
#include "GfItemUtil.h"
#include "GfMenuAdapterManager.h"
#include "GfMenuBladeList.h"
#include "GfMenuCallContext.h"
#include "GfMenuCharDataAdapter.h"
#include "GfMenuCommon.h"
#include "GfMenuDriverList.h"
#include "GfMenuFullscreen.h"
#include "GfMenuItemList.h"
#include "GfMenuManager.h"
#include "GfMenuObjCommonStatus.h"
#include "GfMenuObjCommonText.h"
#include "GfMenuObjMainMenu.h"
#include "GfMenuObjOperationInfo.h"
#include "GfMenuObjOutfit.h"
#include "GfMenuObjPartyStatus.h"
#include "GfMenuObjUtil.h"
#include "GfMenuReference.h"
#include "GfMomoManager.h"
#include "GfObjCommon.h"
#include "GfSaveData.h"
#include "GfSmallComAddIdea.h"
#include "GfSmallComNiaBlade.h"
#include "GfSmallComSetBlade.h"
#include "UIO_mnu076_char_menu.h"

#include "bdat/Sheet.h"

#include "ui/ObjAcc.h"
#include "ui/SelectObjList.h"
#include "ui/Str.h"

static constexpr ui::Name CharLayNames[]
{
	LAY_char_dr,
	LAY_char_bl$01,
	LAY_char_bl$02,
	LAY_char_bl$03,
};

static constexpr ui::Name CharImgNames[]
{
	IMG_char_dr_img,
	IMG_char_bl_img$01,
	IMG_char_bl_img$02,
	IMG_char_bl_img$03,
};

static constexpr ui::Name CharGlowImgNames[]
{
	IMG_char_dr_glow,
	IMG_char_bl_glow$01,
	IMG_char_bl_glow$02,
	IMG_char_bl_glow$03,
	IMG_char_dr_glow_solo,
};

static constexpr const char* CharLayoutSlotNames[]
{
	"dr_img",
	"bl_img01",
	"bl_img02",
	"bl_img03",
};

static constexpr uint8 SP_ACTION_HOMURA_TO_HIKARI = 0;
static constexpr uint8 SP_ACTION_HIKARI_TO_HOMURA = 1;
static constexpr uint8 SP_ACTION_NIA_BLADE = 2;
static constexpr uint8 SP_ACTION_NIA_DRIVER = 3;
static constexpr uint8 SP_ACTION_TORA_IDEA_UP = 4;
static constexpr uint8 SP_ACTION_MOMO_TO_IMAGINARY = 5;
static constexpr uint8 SP_ACTION_MOMO_TO_REAL = 6;

static constexpr uint32 ToraIdeaItemIds[GfIdea_COUNT]
{
	GfPreciousExItemId_ToraIdeaBravery,
	GfPreciousExItemId_ToraIdeaTruth,
	GfPreciousExItemId_ToraIdeaCompassion,
	GfPreciousExItemId_ToraIdeaJustice,
};

static constexpr const char* ToraIdeaVoices[]
{
	"03200302",
	"03320102",
	"03490202",
	"03540101",
	"03870101",
};

static GfIdea GetToraIdeaByItem(uint32 InItemId)
{
	for (uint32 i = 0; i < GfIdea_COUNT; ++i)
	{
		if (ToraIdeaItemIds[i] == InItemId)
		{
			return (GfIdea)i;
		}
	}

	return GfIdea_COUNT;
}

struct GfMenuCharSelectOpenParam
{
	uint32 ObjId = 0;
	bool bBlade = false;
	bool bReturn = false;
	uint32 SelectCharIndex = 0;
};

void GfMenuObjCharSelect::SetDriver(uint32 InDriverId)
{
	GfMenuCharSelectOpenParam OpenParam;

	OpenParam.ObjId = InDriverId;
	OpenParam.bBlade = false;

	RegisterFSLayerParam(GfMenuLayerId_CharSelect, OpenParam);
}

void GfMenuObjCharSelect::SetBlade(uint32 InBladeId)
{
	GfMenuCharSelectOpenParam OpenParam;

	OpenParam.ObjId = InBladeId;
	OpenParam.bBlade = true;

	RegisterFSLayerParam(GfMenuLayerId_CharSelect, OpenParam);
}

bool GfMenuObjCharSelect::Attach(GfMenuCallContext* InCallContext)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_CharSelect));

	if (MainLayAcc.IsTerm())
	{
		return false;
	}

	StartCallContext(InCallContext, GfMenuCallContextType_CharSelect, MainLayAcc);

	return true;
}

void GfMenuObjCharSelect::ReturnSubMenu()
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_CharSelect));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_CharSelectSetupReturnSubMenu());
}

void GfMenuObjCharSelect::ExecCharPosScale(bool bInBlade)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_CharSelect));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_CharSelectExecCharPosScale(bInBlade));
}

void GfMenuObjCharSelect::SetCharPosScale(bool bInBlade, uint32 InId, uint32 InIndex, bool bInSolo)
{
	if (InIndex > CHARACTER_MAX)
	{
		return;
	}

	ui::Name CharLayName;
	const char* LayoutSlotName;

	if (InIndex == CHARACTER_MAX)
	{
		if (bInBlade)
		{
			CharLayName = LAY_char_bl_move;
		}
		else
		{
			CharLayName = LAY_char_dr_move;
		}

		LayoutSlotName = "character";
	}
	else
	{
		if (bInSolo)
		{
			CharLayName = LAY_char_dr_solo;
		}
		else
		{
			CharLayName = CharLayNames[InIndex];
		}

		LayoutSlotName = CharLayoutSlotNames[InIndex];
	}

	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_CharSelect));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	ui::ObjAcc CharLayAcc = MainLayAcc[CharLayName];
	GfMenuCharImageParams ImageParams;

	GfMenuObjUtil::GetCharImageParams(bInBlade, InId, InIndex, ImageParams);

	if (bInSolo)
	{
		CharLayAcc.SetLayout(CharLayAcc, "dr_img_solo");
		CharLayAcc.SetScale(mm::Vec2(ImageParams.Scale));
	}
	else
	{
		CharLayAcc.SetLayout(CharLayAcc, LayoutSlotName);
		CharLayAcc.SetScale(mm::Vec2(ImageParams.Scale));
		CharLayAcc.SetPositionCenter(CharLayAcc.GetPositionCenter() + ImageParams.Offset);
	}
}

void GfMenuObjCharSelect::DispOnChar(bool bInBlade)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_CharSelect));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	StartControl(MainLayAcc[bInBlade ? LAY_char_bl_move : LAY_char_dr_move], GfMenuControlBuilder()
		.Motion("cmn_fade_motion_lr", "fade_in_r")
		.StartDefault());

	if (bInBlade)
	{
		GfMenuObjCommonStatus::OpenBlade(GfMenuCommonStatusAlign_Right);
	}
	else
	{
		GfMenuObjCommonStatus::OpenDriver(GfMenuCommonStatusAlign_Right);
	}
}

void GfMenuObjCharSelect::DispOffChar(bool bInBlade)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_CharSelect));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	StartControl(MainLayAcc[bInBlade ? LAY_char_bl_move : LAY_char_dr_move], GfMenuControlBuilder()
		.Motion("cmn_fade_motion_lr", "warp_r")
		.StartDefault()
		.EndDefault()
		.EndHide());

	if (bInBlade)
	{
		GfMenuObjCommonStatus::CloseBlade();
	}
	else
	{
		GfMenuObjCommonStatus::CloseDriver();
	}
}

ui::ControlHandle GfMenuObjCharSelect::SetFadeIn(ui::ObjAcc InObjAcc, GfMenuCharSelectFadeType InType, uint32 InEventParam, ui::ObjHandle InEventObjHandle)
{
	GfMenuControlBuilder ControlBuilder;

	switch (InType)
	{
		case GfMenuCharSelectFadeType_Alpha:
			ControlBuilder.Duration(GetPresetControlTime(GfMenuPresetControlMethod_Alpha));
			ControlBuilder.Curve(ui::CurveType_Sin90);
			ControlBuilder.FadeIn();
			break;
		case GfMenuCharSelectFadeType_Left:
			ControlBuilder.Motion("cmn_fade_motion_lr", "fade_in_l_early");
			ControlBuilder.StartDefault();
			break;
		case GfMenuCharSelectFadeType_Right:
			ControlBuilder.Motion("cmn_fade_motion_lr", "fade_in_r_early");
			ControlBuilder.StartDefault();
			break;
	}

	ControlBuilder.EventObj(InEventObjHandle);
	ControlBuilder.EventParam(InEventParam);

	return StartControl(InObjAcc, ControlBuilder);
}

ui::ControlHandle GfMenuObjCharSelect::SetFadeOut(ui::ObjAcc InObjAcc, GfMenuCharSelectFadeType InType, uint32 InEventParam, ui::ObjHandle InEventObjHandle)
{
	GfMenuControlBuilder ControlBuilder;

	switch (InType)
	{
		case GfMenuCharSelectFadeType_Alpha:
			ControlBuilder.Duration(GetPresetControlTime(GfMenuPresetControlMethod_Alpha));
			ControlBuilder.Curve(ui::CurveType_Sin90);
			ControlBuilder.FadeOut();
			break;
		case GfMenuCharSelectFadeType_Left:
			ControlBuilder.Motion("cmn_fade_motion_lr", "fade_out_l_early");
			ControlBuilder.StartDefault();
			ControlBuilder.EndDefault();
			ControlBuilder.EndHide();
			break;
		case GfMenuCharSelectFadeType_Right:
			ControlBuilder.Motion("cmn_fade_motion_lr", "fade_out_r_early");
			ControlBuilder.StartDefault();
			ControlBuilder.EndDefault();
			ControlBuilder.EndHide();
			break;
	}

	ControlBuilder.EventObj(InEventObjHandle);
	ControlBuilder.EventParam(InEventParam);

	return StartControl(InObjAcc, ControlBuilder);
}

bool GfMenuObjCharSelect::IsCustomizeEnableChar(uint32 InCharId)
{
	if (GfDataDriver::IsValidId(InCharId))
	{
		return GfMenuObjUtil::IsCustomizeEnableDriver(InCharId);
	}
	else if (GfDataBlade::IsValidId(InCharId))
	{
		return GfMenuObjUtil::IsCustomizeEnableBlade(InCharId);
	}

	return false;
}

bool GfMenuObjCharSelect::IsMoveBusy()
{
	return bMoveBusy;
}

bool GfMenuObjCharSelect::IsSelectBusy()
{
	return bSelectBusy;
}

GfMenuObjCharSelect::GfMenuObjCharSelect(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
	, Sequence(this)
{
	ToraIdeaItemList <<= GfMenuItemList::Create(MM_TAG_CALL());
	ToraIdeaCallContext <<= GfMenuCallContext::Create(MM_TAG_CALL());
}

GfMenuObjCharSelect::~GfMenuObjCharSelect()
{
}

void GfMenuObjCharSelect::Initialize()
{
	GfMenuCharSelectOpenParam OpenParam;

	if (PopFSLayerParam(LayerId, OpenParam))
	{
		if (OpenParam.bReturn)
		{
			bSingleCharMode = false;
			ReturnDriverId = OpenParam.ObjId;
			SelectCharIndex = OpenParam.SelectCharIndex;
		}
		else
		{
			bSingleCharMode = true;
			bSingleCharBlade = OpenParam.bBlade;
			SingleCharId = OpenParam.ObjId;
		}
	}
	else
	{
		bSingleCharMode = false;
	}

	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	CreateListener<MainListener>(this, MainLayAcc);
	AttachExternalCall(GfMenuCallContextType_CharSelect, MainLayAcc);

	CreateListener<CharListener>(this, MainLayAcc[LAY_char]);
	CreateListener<SubMenuListener>(this, MainLayAcc[LAY_sub_menu]);
	CreateListener<DetailListener>(this, MainLayAcc[LAY_char_detail]);
	CreateListener<StatusListener>(this, MainLayAcc[LAY_status]);
	CreateListener<DriverListener>(this, MainLayAcc[LAY_char_dr]);
	CreateListener<DriverListener>(this, MainLayAcc[LAY_char_dr_solo]);
	CreateListener<MoveListener>(this, MainLayAcc[LAY_char_dr_move]);
	CreateListener<MoveListener>(this, MainLayAcc[LAY_char_bl_move]);

	DriverList <<= GfMenuDriverList::Create(MM_TAG_CALL());

	for (uint32 i = 0; i < GF_DRIVER_BLADE_SLOT_MAX; ++i)
	{
		BladeList[i] <<= GfMenuBladeList::Create(MM_TAG_CALL());
	}

	for (uint32 i = 0; i < CHARACTER_MAX; ++i)
	{
		CharDefaultPriority[i] = MainLayAcc[CharLayNames[i]].GetPriority();
	}

	DisableInput(MainLayAcc[LAY_char]);
	DisableInput(MainLayAcc[LAY_sub_menu]);
	DisableInput(MainLayAcc[LAY_char_detail]);

	ui::ListInfoParams ToraIdeaItemListParams;

	ToraIdeaItemListParams.PageRowSize = GfIdea_COUNT;
	ToraIdeaItemListParams.PageColumnSize = 1;

	ToraIdeaItemList->Initialize(GfMem_Program, ToraIdeaItemListParams);

	for (uint32 ItemId : ToraIdeaItemIds)
	{
		uint32 Count = GfItemUtil::GetBoxItemCount(ItemId);

		if (Count != 0)
		{
			GfMenuItemInfo ItemInfo;

			ItemInfo.Id = ItemId;
			ItemInfo.Type = GfItemUtil::GetType(ItemId);
			ItemInfo.Count = Count;

			ToraIdeaItemList->AddItem(ItemInfo, false);
		}
	}

	GfMenuObj::Initialize();
}

void GfMenuObjCharSelect::Update()
{
	Sequence.Update();
}

void GfMenuObjCharSelect::SetupCharSelect(ui::ObjAcc InMainLayAcc)
{
	GfMenuDriverListPartyParams DriverListParams;

	DriverListParams.Type = GfMenuDriverListPartyType_All;

	DriverList->SetupFromParty(DriverListParams);

	if (not DriverList->IsEmpty())
	{
		uint32 DriverIndex = ReturnDriverId ? DriverList->FindId(ReturnDriverId) : NO_INDEX;

		if (DriverIndex != NO_INDEX)
		{
			DriverList->SetIndex(DriverIndex);

			RefreshPartyIndex(ReturnDriverId);
		}

		GfMenuReference::SetDriver(0, DriverList->GetSelectId());
	}

	for (uint32 i = 0; i < GF_DRIVER_BLADE_SLOT_MAX; ++i)
	{
		GfMenuBladeListDriverParams BladeListParams;

		BladeListParams.Type = GfMenuBladeListDriverType_Driver;
		BladeListParams.bKeepInvalid = true;
		BladeListParams.DriverId = DriverList->GetSelectId();

		if (BladeListParams.DriverId)
		{
			BladeList[i]->SetupFromDriver(BladeListParams);
		}
		else
		{
			BladeList[i]->Clear();
		}
	}

	GfMenuAdapterManager::BeginAddAfterUpdate();

	GfMenuCharDataAdapter::CreateFromReferenceDriver(InMainLayAcc[IMG_char_dr_img], GfMenuCharDataAdapterMode_Img_DriverBustup, 0, false);
	GfMenuCharDataAdapter::CreateFromReferenceDriver(InMainLayAcc[IMG_char_dr_glow], GfMenuCharDataAdapterMode_Img_DriverBustup, 0, false);
	GfMenuCharDataAdapter::CreateFromReferenceDriver(InMainLayAcc[IMG_char_dr_img_solo], GfMenuCharDataAdapterMode_Img_DriverBustup, 0, false);
	GfMenuCharDataAdapter::CreateFromReferenceDriver(InMainLayAcc[IMG_char_dr_glow_solo], GfMenuCharDataAdapterMode_Img_DriverBustup, 0, false);
	GfMenuCharDataAdapter::CreateFromReferenceDriver(InMainLayAcc[TXT_status_dr_name], GfMenuCharDataAdapterMode_Text_Name, 0, false);
	GfMenuCharDataAdapter::CreateFromReferenceDriver(InMainLayAcc[TXT_status_dr_class], GfMenuCharDataAdapterMode_Text_DriverClassName, 0, true);
	GfMenuCharDataAdapter::CreateFromReferenceDriver(InMainLayAcc[TXT_status_dr_lv_num], GfMenuCharDataAdapterMode_Num_Level, 0, true);
	GfMenuCharDataAdapter::CreateFromReferenceDriver(InMainLayAcc[TXT_status_dr_hp_num], GfMenuCharDataAdapterMode_Num_MaxHp, 0, true);

	for (uint32 i = 0; i < GF_DRIVER_BLADE_SLOT_MAX; ++i)
	{
		if (GfMenuCharDataAdapter* Adapter = GfMenuCharDataAdapter::CreateFromBladeList(InMainLayAcc[IMG_char_bl_img$(i)], GfMenuCharDataAdapterMode_Img_BladeBustup, BladeList[i], NO_INDEX, false))
		{
			Adapter->SetLinkDispObjHandle(InMainLayAcc[LAY_status_bl$(i)]);
		}

		GfMenuCharDataAdapter::CreateFromBladeList(InMainLayAcc[IMG_char_bl_glow$(i)], GfMenuCharDataAdapterMode_Img_BladeBustup, BladeList[i], NO_INDEX, false);
		GfMenuCharDataAdapter::CreateFromBladeList(InMainLayAcc[TXT_status_bl_name$(i)], GfMenuCharDataAdapterMode_Text_Name, BladeList[i], NO_INDEX, false);
		GfMenuCharDataAdapter::CreateFromBladeList(InMainLayAcc[IMG_status_bl_elem_icon$(i)], GfMenuCharDataAdapterMode_Img_BladeAttrIcon, BladeList[i], NO_INDEX, true);
		GfMenuCharDataAdapter::CreateFromBladeList(InMainLayAcc[IMG_status_bl_rank_rarity$(i)], GfMenuCharDataAdapterMode_Img_BladeRarity, BladeList[i], NO_INDEX, false);
		GfMenuCharDataAdapter::CreateFromBladeList(InMainLayAcc[IMG_status_bl_rank$(i)], GfMenuCharDataAdapterMode_Img_BladeRank, BladeList[i], NO_INDEX, false);

		InMainLayAcc[IMG_char_bl_glow$(i)].SetAlpha(0.0f);
	}

	GfMenuAdapterManager::EndAddAfterUpdate();
}

void GfMenuObjCharSelect::SetupCharSubMenu(ui::ObjAcc InSubMenuLayAcc)
{
	for (uint32 i = 0; i < CharDriverOrderIds.GetCapacity(); ++i)
	{
		ui::ObjAcc IconImgAcc = InSubMenuLayAcc[IMG_sub_menu_icon_dr$(i)];

		if (i < CharDriverOrderIds.GetSize())
		{
			IconImgAcc.SetImageIndex(GetFSMenuIconId(MNU_CharDriverOrder_layer(CharDriverOrderIds[i])));
			IconImgAcc.SetDisp(true);
		}
		else
		{
			IconImgAcc.SetDisp(false);
		}
	}

	for (uint32 i = 0; i < CharBladeOrderIds.GetCapacity(); ++i)
	{
		ui::ObjAcc IconImgAcc = InSubMenuLayAcc[IMG_sub_menu_icon_bl$(i)];

		if (i < CharBladeOrderIds.GetSize())
		{
			IconImgAcc.SetImageIndex(GetFSMenuIconId(MNU_CharBladeOrder_layer(CharBladeOrderIds[i])));
			IconImgAcc.SetDisp(true);
		}
		else
		{
			IconImgAcc.SetDisp(false);
		}
	}

	for (uint32 i = 0; i < CharHanaOrderIds.GetCapacity(); ++i)
	{
		ui::ObjAcc IconImgAcc = InSubMenuLayAcc[IMG_sub_menu_icon_hana$(i)];

		if (i < CharHanaOrderIds.GetSize())
		{
			IconImgAcc.SetImageIndex(GetFSMenuIconId(MNU_CharHanaOrder_layer(CharHanaOrderIds[i])));
			IconImgAcc.SetDisp(true);
		}
		else
		{
			IconImgAcc.SetDisp(false);
		}
	}
}

void GfMenuObjCharSelect::RefreshCharSelect(uint32 InDriverId)
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];
	uint32 DriverIndex = DriverList->FindId(InDriverId);

	if (DriverIndex != NO_INDEX)
	{
		DriverList->SetIndex(DriverIndex);
	}
	else
	{
		DriverList->SetIndex(0);
	}

	uint32 DriverId = DriverList->GetSelectId();

	AdjustBladeList(DriverId);

	const GfMenuCharSelectCharInfo& CharInfo = CharInfos[DriverList->GetIndex()];

	for (uint32 i = 0; i < GF_DRIVER_BLADE_SLOT_MAX; ++i)
	{
		if (GfMenuObjUtil::IsValidBlade(CharInfo.BladeIds[i]))
		{
			MainLayAcc[LAY_char_bl$(i)].SetDisp(true);
			MainLayAcc[LAY_status_bl$(i)].SetDisp(true);
		}
		else
		{
			MainLayAcc[LAY_char_bl$(i)].SetDisp(false);
			MainLayAcc[LAY_status_bl$(i)].SetDisp(false);
		}
	}

	SendEvent(MainLayAcc[LAY_char], GfMenuObjEvent_CharSelectSetupDriverFadeIn(GetEquipBladeCount(CharInfo)));

	RefreshPartyIndex(DriverId);

	GfMenuReference::SetDriver(0, DriverId);

	SetDriverPos(MainLayAcc, DriverId);
}

void GfMenuObjCharSelect::RefreshDriver(uint32 InDriverId)
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	SetPartyData();
	AdjustBladeList(InDriverId);

	uint32 DriverIndex = DriverList->FindId(InDriverId);

	if (DriverIndex != NO_INDEX)
	{
		DriverList->SetIndex(DriverIndex);
	}

	const GfMenuCharSelectCharInfo& CharInfo = CharInfos[DriverList->GetIndex()];

	for (uint32 i = 0; i < GF_DRIVER_BLADE_SLOT_MAX; ++i)
	{
		if (GfMenuObjUtil::IsValidBlade(CharInfo.BladeIds[i]))
		{
			MainLayAcc[LAY_char_bl$(i)].SetDisp(true);
			MainLayAcc[LAY_status_bl$(i)].SetDisp(true);
		}
		else
		{
			MainLayAcc[LAY_char_bl$(i)].SetDisp(false);
			MainLayAcc[LAY_status_bl$(i)].SetDisp(false);
		}
	}
}

void GfMenuObjCharSelect::RefreshPartyIndex(uint32 InDriverId)
{
	ui::ObjAcc StatusImgAcc = RootAcc[LAY_main][LAY_status_dr][IMG_status_dr_icon];

	if (GfDataParty::IsPartyBattleMember(InDriverId))
	{
		StatusImgAcc.SetImageIndex(GfDataParty::GetDriverPartyIndex(InDriverId));
		StatusImgAcc.SetDisp(true);
	}
	else
	{
		StatusImgAcc.SetDisp(false);
	}
}

void GfMenuObjCharSelect::MoveCharSubMenuIn(uint32 InIndex, bool bInFade, bool bInSolo)
{
	for (uint32 i = 0; i < CHARACTER_MAX; ++i)
	{
		ui::Name CharLayName;

		if (i == 0 and bInSolo)
		{
			CharLayName = LAY_char_dr_solo;
		}
		else
		{
			CharLayName = CharLayNames[i];
		}

		if (i == InIndex)
		{
			ui::ObjAcc MoveLayAcc;

			if (InIndex != 0)
			{
				MoveLayAcc = RootAcc[LAY_char_bl_move];

				SetCharPosScale(true, GfMenuReference::GetBlade(0));
			}
			else
			{
				MoveLayAcc = RootAcc[LAY_char_dr_move];

				SetCharPosScale(false, GfMenuReference::GetDriver(0));
			}

			MoveLayAcc.SetDisp(true);

			StartControl(RootAcc[CharLayName], GfMenuControlBuilder()
				.Motion("cmn_fade_motion_lr", "warp_r")
				.StartDefault()
				.EndDefault()
				.EndHide());

			if (bInFade)
			{
				StartControl(MoveLayAcc, GfMenuControlBuilder()
					.Motion("cmn_fade_motion_lr", "fade_in_l")
					.StartDefault());
			}
		}
		else
		{
			StartControl(RootAcc[CharLayName], GfMenuControlBuilder()
				.Duration(0.4f)
				.FadeOut());
		}
	}
}

void GfMenuObjCharSelect::MoveCharSubMenuOut(uint32 InIndex, bool bInAll)
{
	if (bInAll)
	{
		for (uint32 i = 0; i < CHARACTER_MAX; ++i)
		{
			if (i == InIndex)
			{
				StartControl(RootAcc[i ? LAY_char_bl_move : LAY_char_dr_move], GfMenuControlBuilder()
					.Motion("cmn_fade_motion_lr", "warp_l")
					.StartDefault());
				StartControl(RootAcc[CharLayNames[i]], GfMenuControlBuilder()
					.Motion("cmn_fade_motion_lr", "fade_in_r")
					.StartDefault());
			}
			else
			{
				StartControl(RootAcc[CharLayNames[i]], GfMenuControlBuilder()
					.Duration(0.4f)
					.FadeIn());
			}
		}
	}
	else
	{
		StartControl(RootAcc[InIndex ? LAY_char_bl_move : LAY_char_dr_move], GfMenuControlBuilder()
			.Motion("cmn_fade_motion_lr", "warp_l")
			.StartDefault());
		StartControl(RootAcc[CharLayNames[InIndex]], GfMenuControlBuilder()
			.Motion("cmn_fade_motion_lr", "fade_in_r")
			.StartDefault());
	}
}

void GfMenuObjCharSelect::SetDriverPos(ui::ObjAcc InMainLayAcc, uint32 InDriverId)
{
	if (GetEquipBladeCount(InDriverId))
	{
		InMainLayAcc[LAY_char_dr].SetDisp(true);
		InMainLayAcc[LAY_char_dr_solo].SetDisp(false);
		InMainLayAcc.SetLayout(InMainLayAcc[LAY_status_dr], "driver_index_layout_normal");
	}
	else
	{
		InMainLayAcc[LAY_char_dr].SetDisp(false);
		InMainLayAcc[LAY_char_dr_solo].SetDisp(true);
		InMainLayAcc.SetLayout(InMainLayAcc[LAY_status_dr], "driver_index_layout_solo");
	}
}

void GfMenuObjCharSelect::SetCharOffset(uint32 InDriverId)
{
	for (uint32 i = 0; i < CHARACTER_MAX + 1; ++i)
	{
		const GfMenuCharSelectCharInfo& CharInfo = CharInfos[i];

		if (CharInfo.DriverId == InDriverId)
		{
			SetCharPosScale(false, InDriverId, 0, not GetEquipBladeCount(InDriverId));

			for (uint32 j = 0; j < GF_DRIVER_BLADE_SLOT_MAX; ++j)
			{
				if (GfMenuObjUtil::IsValidBlade(CharInfo.BladeIds[j]))
				{
					SetCharPosScale(true, CharInfo.BladeIds[j], j + 1, false);
				}
			}
		}
	}
}

void GfMenuObjCharSelect::SetPartyData()
{
	for (uint32 i = 0; i < CHARACTER_MAX + 1; ++i)
	{
		GfMenuCharSelectCharInfo& CharInfo = CharInfos[i];

		CharInfo.DriverId = DriverList->GetId(i);

		GfDataObjAcc DriverDataAcc(GfObjType_Driver, CharInfo.DriverId);

		if (DriverDataAcc.IsValid())
		{
			mm::Mem::Zero(CharInfo.BladeIds);

			GfBladeIdList BladeIds;

			GfMenuObjUtil::GetDriverBladeIds(CharInfo.DriverId, BladeIds, true);

			for (uint32 j = 0; j < mm::Math::Min(BladeIds.GetSize(), GF_DRIVER_BLADE_SLOT_MAX); ++j)
			{
				CharInfo.BladeIds[j] = BladeIds[j];
			}
		}
	}
}

void GfMenuObjCharSelect::AdjustBladeList(uint32 InDriverId)
{
	for (uint32 i = 0; i < CHARACTER_MAX + 1; ++i)
	{
		const GfMenuCharSelectCharInfo& CharInfo = CharInfos[i];

		if (CharInfo.DriverId == InDriverId)
		{
			for (uint32 j = 0; j < GF_DRIVER_BLADE_SLOT_MAX; ++j)
			{
				BladeList[j]->Clear();

				if (uint32 BladeId = CharInfo.BladeIds[j])
				{
					if (GfMenuObjUtil::IsValidBlade(BladeId))
					{
						GfMenuBladeInfo BladeInfo;

						BladeInfo.Id = BladeId;
						BladeInfo.DriverId = InDriverId;

						BladeList[j]->AddContents(BladeInfo);
						BladeList[j]->SetIndex(0);
					}
				}
			}

			break;
		}
	}
}

void GfMenuObjCharSelect::UpdateSpecialOperation()
{
	ui::ObjAcc CharLayAcc = RootAcc[LAY_char];

	SpecialActionIndex = NO_INDEX;

	if (SelectCharIndex == 0)
	{
		uint32 DriverId = GfMenuReference::GetDriver(0);

		if (DriverId == GfDriverId_Nia)
		{
			if (GfDataUtil::GetScenario() > GF_SCENARIO(7, 41))
			{
				SpecialActionIndex = SP_ACTION_NIA_BLADE;
			}
		}
		else if (DriverId == GfDriverId_Tora)
		{
			if (ToraIdeaItemList->GetSize() != 0)
			{
				SpecialActionIndex = SP_ACTION_TORA_IDEA_UP;
			}
		}
	}
	else
	{
		uint32 BladeId = GfMenuReference::GetBlade(0);

		if (BladeId == GfBladeId_Homura)
		{
			if (GfDataUtil::GetScenario() > GF_SCENARIO(5, 0))
			{
				SpecialActionIndex = SP_ACTION_HOMURA_TO_HIKARI;
			}
		}
		else if (BladeId == GfBladeId_Hikari)
		{
			if (GfDataUtil::GetScenario() > GF_SCENARIO(5, 0))
			{
				SpecialActionIndex = SP_ACTION_HIKARI_TO_HOMURA;
			}
		}
		else if (BladeId == GfBladeId_Nia)
		{
			if (GfDataUtil::GetScenario() > GF_SCENARIO(7, 40))
			{
				SpecialActionIndex = SP_ACTION_NIA_DRIVER;
			}
		}
		else if (BladeId == GfBladeId_Momo)
		{
			SpecialActionIndex = SP_ACTION_MOMO_TO_IMAGINARY;
		}
		else if (BladeId == GfBladeId_MomoImaginary)
		{
			SpecialActionIndex = SP_ACTION_MOMO_TO_REAL;
		}
	}

	if (SpecialActionIndex == NO_INDEX)
	{
		GfMenuObjOperationInfo::SetActionEnable(CharLayAcc, ui::InputActionType_Action5, false);
	}
	else
	{
		GfMenuObjOperationInfo::SetActionEnable(CharLayAcc, ui::InputActionType_Action5, true);
		GfMenuObjOperationInfo::SetActionText(CharLayAcc, ui::InputActionType_Action5, SpecialActionIndex);
	}
}

void GfMenuObjCharSelect::UpdateOutfitOperation()
{
	GfMenuObjOperationInfo::SetActionEnable(RootAcc[LAY_char], ui::InputActionType_Action6, GfMenuObjOutfit::HasOutfit(GetSelectCharId()));
}

uint32 GfMenuObjCharSelect::GetSelectCharId() const
{
	if (SelectCharIndex == 0)
	{
		return DriverList->GetSelectId();
	}
	else
	{
		return BladeList[SelectCharIndex - 1]->GetSelectId();
	}
}

uint32 GfMenuObjCharSelect::GetEquipBladeCount(uint32 InDriverId)
{
	for (uint32 i = 0; i < CHARACTER_MAX + 1; ++i)
	{
		const GfMenuCharSelectCharInfo& CharInfo = CharInfos[i];

		if (CharInfo.DriverId == InDriverId)
		{
			return GetEquipBladeCount(CharInfo);
		}
	}

	return 0;
}

uint32 GfMenuObjCharSelect::GetEquipBladeCount(const GfMenuCharSelectCharInfo& InCharInfo)
{
	uint32 BladeCount = 0;

	for (uint32 i = 0; i < GF_DRIVER_BLADE_SLOT_MAX; ++i)
	{
		if (GfMenuObjUtil::IsValidBlade(InCharInfo.BladeIds[i]))
		{
			BladeCount++;
		}
	}

	return BladeCount;
}

bool GfMenuObjCharSelect::SeqStreamWait()
{
	bool bSolo = not GetEquipBladeCount(GfMenuReference::GetDriver(0));

	if (RootAcc[bSolo ? LAY_char_dr_solo : LAY_char_dr].IsStreaming())
	{
		return false;
	}

	for (uint32 i = 0; i < GF_DRIVER_BLADE_SLOT_MAX; ++i)
	{
		if (RootAcc[IMG_char_bl_img$(i)].IsStreaming())
		{
			return false;
		}
	}

	if (bOpenDelay)
	{
		return false;
	}

	SetFadeIn(RootAcc[LAY_main], GfMenuCharSelectFadeType_Alpha, 1);

	return true;
}

bool GfMenuObjCharSelect::SeqStreamWaitSelectBefore()
{
	bool bSolo = not GetEquipBladeCount(GfMenuReference::GetDriver(0));

	if (ui::ControlHandle ControlHandle = GetControlHandle(RootAcc[bSolo ? LAY_char_dr_solo : LAY_char_dr]))
	{
		StopControl(ControlHandle);
	}

	for (uint32 i = 0; i < GF_DRIVER_BLADE_SLOT_MAX; ++i)
	{
		if (ui::ControlHandle ControlHandle = GetControlHandle(RootAcc[LAY_char_bl$(i)]))
		{
			StopControl(ControlHandle);
		}
	}

	return true;
}

bool GfMenuObjCharSelect::SeqStreamWaitSelect()
{
	bSelectBusy = true;

	bool bSolo = not GetEquipBladeCount(GfMenuReference::GetDriver(0));

	if (RootAcc[bSolo ? IMG_char_dr_img_solo : IMG_char_dr_img].IsStreaming())
	{
		return false;
	}

	for (uint32 i = 0; i < GF_DRIVER_BLADE_SLOT_MAX; ++i)
	{
		if (RootAcc[IMG_char_bl_img$(i)].IsStreaming())
		{
			return false;
		}
	}

	for (uint32 i = 0; i < CHARACTER_MAX; ++i)
	{
		if (i == 0 and bSolo)
		{
			SetFadeIn(RootAcc[LAY_char_dr_solo], GfMenuCharSelectFadeType_Alpha, 1);
		}
		else
		{
			SetFadeIn(RootAcc[CharLayNames[i]], GfMenuCharSelectFadeType_Alpha, 1);
		}
	}

	return true;
}

bool GfMenuObjCharSelect::SeqStreamWaitMoveDriver()
{
	bMoveBusy = true;

	if (RootAcc[IMG_char_dr_move_img].IsStreaming())
	{
		return false;
	}

	SetFadeIn(RootAcc[LAY_char_dr_move], GfMenuCharSelectFadeType_Alpha, 1);

	return true;
}

bool GfMenuObjCharSelect::SeqStreamWaitMoveBlade()
{
	bMoveBusy = true;

	if (RootAcc[IMG_char_bl_move_img].IsStreaming())
	{
		return false;
	}

	SetFadeIn(RootAcc[LAY_char_bl_move], GfMenuCharSelectFadeType_Alpha, 1);

	return true;
}

bool GfMenuObjCharSelect::SeqWaitSelect()
{
	if (bSelectBusy)
	{
		return false;
	}

	ui::ObjAcc CharLayAcc = RootAcc[LAY_char];

	if (not bSingleCharMode)
	{
		GfMenuObjMainMenu::OpenCharChange(CharLayAcc, GfMainMenuCharChangeMode_DriverIncludeGuest, false);
	}

	EnableInput(CharLayAcc);

	GfMenuObjMainMenu::SetCancelKeyEnable(true);
	GfMenuObjOperationInfo::Add(CharLayAcc);
	GfMenuObjOperationInfo::SetActionText(CharLayAcc, ui::InputActionType_Action1, GfMenuObjUtil::CheckMenuCondition(GfMenuConditionId_PartyFormChangeEnable) ? 0 : 1);

	UpdateSpecialOperation();
	UpdateOutfitOperation();

	return true;
}

bool GfMenuObjCharSelect::SeqSpecialConfirm(uint32& InOutState)
{
	if (InOutState == 0)
	{
		if (SpecialActionIndex == SP_ACTION_NIA_DRIVER and GfMenuObjUtil::IsLastEngagedBlade(GfBladeId_Nia))
		{
			GfMenuManager::OpenCommonWindow(GfMenuCommonWindowId_CannotTurnNiaBladeLastEngagedBlade);

			Sequence.Call(&GfMenuObjCharSelect::SeqSpecialConfirmWaitError);

			return true;
		}

		uint32 CommonWindowId = 0;

		switch (SpecialActionIndex)
		{
			case SP_ACTION_HOMURA_TO_HIKARI:
				CommonWindowId = GfMenuCommonWindowId_ChangeHomuraToHikari;
				break;
			case SP_ACTION_HIKARI_TO_HOMURA:
				CommonWindowId = GfMenuCommonWindowId_ChangeHikariToHomura;
				break;
			case SP_ACTION_NIA_BLADE:
				CommonWindowId = GfMenuCommonWindowId_MakeNiaBlade;
				break;
			case SP_ACTION_NIA_DRIVER:
				CommonWindowId = GfMenuCommonWindowId_MakeNiaDriver;
				break;
			case SP_ACTION_MOMO_TO_IMAGINARY:
				CommonWindowId = GfMenuCommonWindowId_ChangeMomoToImaginary;
				break;
			case SP_ACTION_MOMO_TO_REAL:
				CommonWindowId = GfMenuCommonWindowId_ChangeMomoToReal;
				break;
		}

		GfMenuManager::OpenCommonWindow(CommonWindowId);

		InOutState++;

		return false;
	}

	if (GfMenuManager::IsOpenCommonWindow())
	{
		return false;
	}

	if (GfMenuManager::GetCommonWindowResult())
	{
		Sequence.Call(&GfMenuObjCharSelect::SeqSpecialReturn);

		return true;
	}
	else
	{
		switch (SpecialActionIndex)
		{
			case SP_ACTION_HOMURA_TO_HIKARI:
				Sequence.Call(&GfMenuObjCharSelect::SeqSpecialHomuraToHikari);
				break;
			case SP_ACTION_HIKARI_TO_HOMURA:
				Sequence.Call(&GfMenuObjCharSelect::SeqSpecialHikariToHomura);
				break;
			case SP_ACTION_NIA_BLADE:
				Sequence.Call(&GfMenuObjCharSelect::SeqSpecialNiaBlade);
				break;
			case SP_ACTION_NIA_DRIVER:
				Sequence.Call(&GfMenuObjCharSelect::SeqSpecialNiaDriver);
				break;
			case SP_ACTION_MOMO_TO_IMAGINARY:
				Sequence.Call(&GfMenuObjCharSelect::SeqSpecialMomoToImaginary);
				break;
			case SP_ACTION_MOMO_TO_REAL:
				Sequence.Call(&GfMenuObjCharSelect::SeqSpecialMomoToReal);
				break;
			default:
				Sequence.Call(&GfMenuObjCharSelect::SeqSpecialReturn);
				return true;
		}

		Sequence.Wait(2);
		Sequence.Call(&GfMenuObjCharSelect::SeqSpecialChangeParty);
		Sequence.Call(&GfMenuObjCharSelect::SeqSpecialReturnChange);
	}

	return true;
}

bool GfMenuObjCharSelect::SeqSpecialConfirmWaitError()
{
	if (GfMenuManager::IsOpenCommonWindow())
	{
		return false;
	}

	Sequence.Call(&GfMenuObjCharSelect::SeqSpecialReturn);

	return true;
}

bool GfMenuObjCharSelect::SeqSpecialConfirmSelect(uint32& InOutState)
{
	if (InOutState == 0)
	{
		if (SpecialActionIndex != SP_ACTION_TORA_IDEA_UP)
		{
			return true;
		}

		ToraIdeaCallContext->Reset();

		GfMenuObjCommonText::OpenSelectItem(ToraIdeaCallContext, ToraIdeaItemList, GfMenuCommonTextSelectType_IdeaGrowItem);

		InOutState++;
	}

	if (not ToraIdeaCallContext->IsTerm())
	{
		return false;
	}

	GfMenuObjMainMenu::SetCloseKeyEnable(true);

	GfMenuCallContextResult Result;

	if (ToraIdeaCallContext->PopResult(Result) and Result.Value1 != NO_INDEX)
	{
		ToraIdeaItemList->SetIndex(Result.Value1);

		Sequence.Call(&GfMenuObjCharSelect::SeqConfirmItem);
	}
	else
	{
		Sequence.Call(&GfMenuObjCharSelect::SeqSpecialReturn);
	}

	return true;
}

bool GfMenuObjCharSelect::SeqConfirmItem(uint32& InOutState)
{
	if (InOutState == 0)
	{
		GfIdea Idea = GetToraIdeaByItem(ToraIdeaItemList->GetSelectContents().Id);

		if (Idea != GfIdea_COUNT)
		{
			uint32 CommonWindowId = 0;

			switch (Idea)
			{
				case GfIdea_Bravery:
					CommonWindowId = GfMenuCommonWindowId_ToraIdeaBravery;
					break;
				case GfIdea_Truth:
					CommonWindowId = GfMenuCommonWindowId_ToraIdeaTruth;
					break;
				case GfIdea_Compassion:
					CommonWindowId = GfMenuCommonWindowId_ToraIdeaCompassion;
					break;
				case GfIdea_Justice:
					CommonWindowId = GfMenuCommonWindowId_ToraIdeaJustice;
					break;
			}

			ToraIdeaCallContext->Reset();

			GfMenuObjCommonText::Open(ToraIdeaCallContext, CommonWindowId, false);
		}

		InOutState++;
	}

	if (not ToraIdeaCallContext->IsTerm())
	{
		return false;
	}

	GfMenuCallContextResult Result;

	if (ToraIdeaCallContext->PopResult(Result) and Result.Value1 == 0 and Result.Value2 == 0)
	{
		uint32 DriverId = GfMenuReference::GetDriver(0);
		GfMenuItemInfo ItemInfo = ToraIdeaItemList->GetSelectContents();

		GfSmallComAddIdea::Create(DriverId, GetToraIdeaByItem(ItemInfo.Id), GfDataItem::GetPreciousType(ItemInfo.Id));

		ItemInfo.Count = 1;

		ToraIdeaItemList->DecItem(ItemInfo, true);

		if (DriverId == GfDriverId_Tora)
		{
			if (VoiceHandle)
			{
				GfGameVoice::StopVoice(VoiceHandle);
			}

			VoiceHandle = GfGameVoice::PlayVoice(mm::Algo::Rand(ToraIdeaVoices));
		}
	}

	Sequence.Call(&GfMenuObjCharSelect::SeqSpecialReturn);

	return true;
}

bool GfMenuObjCharSelect::SeqSpecialReturn()
{
	SendEvent(RootAcc[LAY_char], GfMenuObjEvent_CharSelectSpecialReturn(false));

	return true;
}

bool GfMenuObjCharSelect::SeqSpecialReturnChange()
{
	SendEvent(RootAcc[LAY_char], GfMenuObjEvent_CharSelectSpecialReturn(true));

	return true;
}

bool GfMenuObjCharSelect::SeqSpecialChangeParty()
{
	uint32 PrevDriverId = DriverList->GetSelectId();

	GfMenuDriverListPartyParams DriverListParams;

	DriverListParams.Type = GfMenuDriverListPartyType_All;

	DriverList->SetupFromParty(DriverListParams);
	DriverList->SetIndex(0);

	for (uint32 i = 0; i < DriverList->GetSize(); ++i)
	{
		if (DriverList->GetId(i) == PrevDriverId)
		{
			DriverList->SetIndex(i);

			break;
		}
	}

	SetPartyData();

	return true;
}

bool GfMenuObjCharSelect::SeqSpecialHomuraToHikari()
{
	GfGameUtil::ChangeHikariCurrent(true);

	return true;
}

bool GfMenuObjCharSelect::SeqSpecialHikariToHomura()
{
	GfGameUtil::ChangeHikariCurrent(false);

	return true;
}

bool GfMenuObjCharSelect::SeqSpecialNiaBlade()
{
	GfSmallComNiaBlade::Create(true);

	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		if (GfGameParty::GetDriverId(i) == GfDriverId_Nia)
		{
			GfMenuObjPartyStatus::MemberChange(i, 0);
		}
	}

	return true;
}

bool GfMenuObjCharSelect::SeqSpecialNiaDriver()
{
	GfSmallComNiaBlade::Create(false);

	return true;
}

bool GfMenuObjCharSelect::SeqSpecialMomoToImaginary()
{
	ChangeMomoImaginaryCurrent(true);

	return true;
}

bool GfMenuObjCharSelect::SeqSpecialMomoToReal()
{
	ChangeMomoImaginaryCurrent(false);

	return true;
}

void GfMenuObjCharSelect::ChangeMomoImaginaryCurrent(bool bInEnable)
{
	GfDataBlade::SetMomoImaginaryCurrent(bInEnable);

	uint32 PrevBladeId = bInEnable ? GfBladeId_Momo : GfBladeId_MomoImaginary;
	uint32 NewBladeId = GfMomoManager::GetOtherBladeId(PrevBladeId);
	uint32 DriverId = GfMenuReference::GetDriver(0);
	GfDataObjAcc DriverDataAcc(GfObjType_Driver, DriverId);
	GfSetBladeParams SetBladeParams;

	SetBladeParams.DriverId = DriverId;
	SetBladeParams.ActiveBladeId = DriverDataAcc.GetBladeId();

	if (SetBladeParams.ActiveBladeId == PrevBladeId)
	{
		SetBladeParams.ActiveBladeId = NewBladeId;
	}

	for (uint32 i = 0; i < GF_DRIVER_BLADE_SLOT_MAX_WITH_RULE; ++i)
	{
		SetBladeParams.BladeIds[i] = DriverDataAcc.GetBladeId(i);

		if (SetBladeParams.BladeIds[i] == PrevBladeId)
		{
			SetBladeParams.BladeIds[i] = NewBladeId;
		}
	}

	GfDataBlade::SetEnableEngageRex(NewBladeId, GfDataBlade::IsEnableEngageRex(PrevBladeId));
	GfSmallComSetBlade::Create(SetBladeParams);
}

void GfMenuObjCharSelect::MainListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MainLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			This->SetupCharSelect(MainLayAcc);

			GfMenuAdapterManager::BeginAddAfterUpdate();

			GfMenuCharDataAdapter::CreateFromReferenceDriver(MainLayAcc[IMG_char_dr_move_img], GfMenuCharDataAdapterMode_Img_DriverBustup, 0, false);
			GfMenuCharDataAdapter::CreateFromReferenceBlade(MainLayAcc[IMG_char_bl_move_img], GfMenuCharDataAdapterMode_Img_BladeBustup, 0, false);

			MainLayAcc[IMG_char_bl_move_img].SetStreamImage2();

			GfMenuAdapterManager::EndAddAfterUpdate();

			This->SetPartyData();
			This->AdjustBladeList(GfMenuReference::GetDriver(0));

			GfMenuObjOperationInfo::SetGuideText(GfMenuOperationGuideId_Characters, GfMenuOperationInfoGuideType_MainMenu);
			GfMenuObjMainMenu::SetSubIndexText(GfMenuMainSubContentsId_Characters);

			MainLayAcc.SetDisp(false);

			This->bOpenDelay = not This->bSingleCharMode;

			This->Sequence.Clear();
			This->Sequence.Call(&GfMenuObjCharSelect::SeqStreamWait);

			This->CharDriverOrderIds.Clear();

			for (uint32 i = 0; i < This->CharDriverOrderIds.GetCapacity(); ++i)
			{
				uint16 OrderId = MNU_CharDriverOrder->GetFirstRowId() + i;

				if (GfMenuObjUtil::CheckMenuCondition(MNU_CharDriverOrder_useCond(OrderId)))
				{
					This->CharDriverOrderIds.Add(OrderId);
				}
			}

			for (uint32 i = 0; i < This->CharBladeOrderIds.GetCapacity(); ++i)
			{
				uint16 OrderId = MNU_CharBladeOrder->GetFirstRowId() + i;

				if (GfMenuObjUtil::CheckMenuCondition(MNU_CharBladeOrder_useCond(OrderId)))
				{
					This->CharBladeOrderIds.Add(OrderId);
				}
			}

			for (uint32 i = 0; i < This->CharHanaOrderIds.GetCapacity(); ++i)
			{
				uint16 OrderId = MNU_CharHanaOrder->GetFirstRowId() + i;

				if (GfMenuObjUtil::CheckMenuCondition(MNU_CharHanaOrder_useCond(OrderId)))
				{
					This->CharHanaOrderIds.Add(OrderId);
				}
			}

			This->bFadeOut = true;

			break;
		}
		case ui::ObjEvent_Terminate::EventType:
		{
			This->Sequence.Clear();

			GfMenuObjMainMenu::CloseCharChange();

			if (This->bFadeOut)
			{
				SetFadeOut(MainLayAcc, GfMenuCharSelectFadeType_Alpha, 2);
			}
			else
			{
				SendEvent(MainLayAcc, ui::ObjEvent_ControlEnd(2, MainLayAcc));
			}

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				if (not This->bSingleCharMode)
				{
					ui::ObjAcc CharLayAcc = MainLayAcc[LAY_char];

					GfMenuObjMainMenu::OpenCharChange(CharLayAcc, GfMainMenuCharChangeMode_DriverIncludeGuest, true);
					GfMenuObjMainMenu::SetCancelKeyEnable(true);

					EnableInput(CharLayAcc);

					GfMenuObjOperationInfo::Add(CharLayAcc);
					GfMenuObjOperationInfo::SetActionText(CharLayAcc, ui::InputActionType_Action1, GfMenuObjUtil::CheckMenuCondition(GfMenuConditionId_PartyFormChangeEnable) ? 0 : 1);

					This->UpdateSpecialOperation();
					This->UpdateOutfitOperation();
				}
			}
			else if (Event.Param == 2)
			{
				MainLayAcc.SetTerm();
			}
			else if (Event.Param == 4)
			{
				This->Sequence.Clear();
				This->Sequence.Wait(1);

				if (bMoveBlade)
				{
					This->Sequence.Call(&GfMenuObjCharSelect::SeqStreamWaitMoveBlade);
					This->SetCharPosScale(true, GfMenuReference::GetBlade(0));
				}
				else
				{
					This->Sequence.Call(&GfMenuObjCharSelect::SeqStreamWaitMoveDriver);
					This->SetCharPosScale(false, GfMenuReference::GetDriver(0));
				}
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
			SetFadeOut(MainLayAcc, GfMenuCharSelectFadeType_Alpha, 2);
			DisableInput(MainLayAcc[LAY_char]);

			break;
		}
		case GfMenuObjEvent_FadeOut::EventType:
		{
			DisableInput(MainLayAcc[LAY_char]);
			SetFadeOut(MainLayAcc, GfMenuCharSelectFadeType_Alpha);

			This->bFadeOut = false;

			break;
		}
		case GfMenuObjEvent_CharSelectSetupReturnSubMenu::EventType:
		{
			SendEvent(MainLayAcc[LAY_sub_menu], GfMenuObjEvent_CharSelectSetupReturnSubMenu());

			break;
		}
		case GfMenuObjEvent_CharSelectExecCharPosScale::EventType:
		{
			const GfMenuObjEvent_CharSelectExecCharPosScale& Event = InEvent.As<GfMenuObjEvent_CharSelectExecCharPosScale>();

			This->bMoveBusy = true;

			bMoveBlade = Event.bBlade;

			ui::ObjAcc MoveLayAcc = MainLayAcc[bMoveBlade ? LAY_char_bl_move : LAY_char_dr_move];

			MoveLayAcc.SetDisp(false);

			StopControl(MoveLayAcc);
			StartControl(MainLayAcc[LAY_bg], GfMenuControlBuilder()
				.Duration(0.06f)
				.EventObj(MainLayAcc)
				.EventParam(4));

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjCharSelect::CharListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc CharLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			if (This->bSingleCharMode)
			{
				CharLayAcc.SetDisp(false);

				SendEvent(This->RootAcc[LAY_sub_menu], GfMenuObjEvent_Open());
			}
			else
			{
				SendEvent(CharLayAcc, GfMenuObjEvent_Open());
			}

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 4)
			{
				uint32 DriverId = GfMenuReference::GetDriver(0);

				This->SetDriverPos(This->RootAcc[LAY_main], DriverId);
				This->SetCharOffset(DriverId);

				This->bOpenDelay = false;
			}

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();

			if (Event.Index != NO_INDEX and Event.Index != Event.PrevIndex)
			{
				This->SelectCharIndex = Event.Index;

				if (Event.Index == 0 or Event.Index > GF_DRIVER_BLADE_SLOT_MAX)
				{
					uint32 DriverId = This->DriverList->GetSelectId();

					GfMenuReference::SetDriver(0, DriverId);
				}
				else
				{
					while (not GfMenuObjUtil::IsValidBlade(This->BladeList[This->SelectCharIndex - 1]->GetSelectId()))
					{
						This->SelectCharIndex = mm::Math::Wrap(This->SelectCharIndex + 1, 1, GF_DRIVER_BLADE_SLOT_MAX);
					}

					GfMenuReference::SetBlade(0, This->BladeList[This->SelectCharIndex - 1]->GetSelectId());
				}

				This->UpdateSpecialOperation();
				This->UpdateOutfitOperation();

				for (uint32 i = 0; i <= CHARACTER_MAX; ++i)
				{
					ui::ObjAcc CharGlowImgAcc = CharLayAcc[CharGlowImgNames[i]];

					CharGlowImgAcc.SetAlpha(0.0f);
					CharGlowImgAcc.SetDisp(false);

					if (This->CharControlHandles[i] and This->CharControlHandles[i] == GetControlHandle(CharGlowImgAcc))
					{
						StopControl(This->CharControlHandles[i]);

						This->CharControlHandles[i] = ui::ControlHandle();
					}
				}

				if (This->SelectCharIndex <= GF_DRIVER_BLADE_SLOT_MAX)
				{
					uint32 CharIndex = This->SelectCharIndex;

					if (This->SelectCharIndex == 0 and not This->GetEquipBladeCount(GfMenuReference::GetDriver(0)))
					{
						CharIndex = CHARACTER_MAX;
					}

					ui::ObjAcc CharGlowImgAcc = CharLayAcc[CharGlowImgNames[CharIndex]];

					This->CharControlHandles[CharIndex] = StartControl(CharGlowImgAcc, GfMenuControlBuilder()
						.Duration(2.0f)
						.Curve(ui::CurveType_Triangle)
						.Alpha(0.5f)
						.Loop()
						.EndDefault()
						.Slot(This->CharControlHandles[CharIndex]));

					for (uint32 i = 0; i < CHARACTER_MAX; ++i)
					{
						uint16 Priority = This->CharDefaultPriority[i];

						if (i == This->SelectCharIndex)
						{
							Priority++;
						}

						CharLayAcc[CharLayNames[i]].SetPriority(Priority);
					}

					if (Event.PrevIndex != NO_INDEX and not This->bSelectSkipAnim)
					{
						StartControl(CharLayAcc[CharLayNames[This->SelectCharIndex]], GfMenuControlBuilder()
							.Motion("cmn_fade_emotion", "fade_in_select")
							.StartDefault());
					}

					This->bSelectSkipAnim = false;
				}

				for (uint32 i = 0; i < CHARACTER_MAX; ++i)
				{
					CharLayAcc[CharImgNames[i]].SetColorMul(i == This->SelectCharIndex ? "white" : "char_unselect");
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

			if (not This->bSelectBusy)
			{
				if (Event.Action == ui::InputActionType_Confirm)
				{
					uint32 CharId = 0;

					if (This->SelectCharIndex == 0)
					{
						CharId = This->DriverList->GetSelectId();
					}
					else
					{
						CharId = This->BladeList[This->SelectCharIndex - 1]->GetSelectId();
					}

					if (IsCustomizeEnableChar(CharId))
					{
						SendEvent(CharLayAcc, GfMenuObjEvent_Close());
						SendEvent(This->RootAcc[LAY_sub_menu], GfMenuObjEvent_Open());
						DisableInput(CharLayAcc);

						GfMenuObjMainMenu::SetCancelKeyEnable(false);
						GfMenuObjMainMenu::DisableCharChange();
						GfMenuObjUtil::PlaySeConfirm();
					}
					else
					{
						GfMenuObjUtil::PlaySeCancel();
					}
				}
				else if (Event.Action == ui::InputActionType_Cancel)
				{
					SendEvent(This->RootAcc[LAY_main], GfMenuObjEvent_Close());
					DisableInput(CharLayAcc);

					GfMenuObjOperationInfo::Remove(CharLayAcc);
				}
				else if (Event.Action == ui::InputActionType_Action1)
				{
					if (GfMenuObjUtil::CheckMenuCondition(GfMenuConditionId_PartyFormChangeEnable))
					{
						uint16 ChangeLayerId = GetFSMenuLayerId(GfFSMenuId_PartyFormation);

						GfMenuObjMainMenu::SetSubLayer(ChangeLayerId);

						ChangeFSLayer(This->RootAcc, 1, ChangeLayerId, true);

						GfMenuObjMainMenu::SetCancelKeyEnable(false);
						GfMenuObjOperationInfo::Remove(CharLayAcc);
						GfMenuObjUtil::PlaySeConfirm();
					}
				}
				else if (Event.Action == ui::InputActionType_Action5)
				{
					if (This->SpecialActionIndex != NO_INDEX)
					{
						This->Sequence.Clear();

						if (This->SpecialActionIndex == SP_ACTION_TORA_IDEA_UP)
						{
							const GfDriverIdeagramData& IdeagramData = GfDataDriver::GetIdeagramData(GfMenuReference::GetDriver(0));

							for (uint32 i = 0; i < This->ToraIdeaItemList->GetSize(); ++i)
							{
								GfMenuItemInfo& ItemInfo = This->ToraIdeaItemList->GetContents(i);
								GfIdea Idea = GetToraIdeaByItem(ItemInfo.Id);

								if (Idea == GfIdea_COUNT or IdeagramData.Ideas[Idea].Level >= GF_DRIVER_IDEA_LEVEL_MAX)
								{
									ItemInfo.UserData = 1;
								}
							}

							This->Sequence.Call(&GfMenuObjCharSelect::SeqSpecialConfirmSelect);

							GfMenuObjMainMenu::SetCloseKeyEnable(false);
						}
						else
						{
							This->Sequence.Call(&GfMenuObjCharSelect::SeqSpecialConfirm);
						}

						DisableInput(CharLayAcc);

						GfMenuObjMainMenu::DisableCharChange();
						GfMenuObjMainMenu::SetCancelKeyEnable(false);
					}
				}
				else if (Event.Action == ui::InputActionType_Action6)
				{
					uint32 CharId = This->GetSelectCharId();

					if (GfMenuObjOutfit::HasOutfit(CharId))
					{
						GfMenuCharSelectOpenParam ReturnParam;

						ReturnParam.ObjId = This->DriverList->GetSelectId();
						ReturnParam.bReturn = true;
						ReturnParam.SelectCharIndex = This->SelectCharIndex;

						RegisterFSLayerParam(This->LayerId, ReturnParam);
						RegisterFSLayerParam(GfMenuLayerId_Outfit, CharId);

						GfMenuObjMainMenu::SetSubLayer(GfMenuLayerId_Outfit);

						ChangeFSLayer(This->RootAcc, 1, GfMenuLayerId_Outfit, true);

						GfMenuObjMainMenu::SetCancelKeyEnable(false);
						GfMenuObjOperationInfo::Remove(CharLayAcc);
						GfMenuObjUtil::PlaySeConfirm();
					}
				}
			}

			break;
		}
		case GfMenuObjEvent_Open::EventType:
		{
			SendEvent(CharLayAcc, ui::ObjEvent_InputSelect(-1, This->SelectCharIndex, false));

			uint32 DriverId = This->DriverList->GetSelectId();
			uint32 EquipBladeCount = This->GetEquipBladeCount(DriverId);

			ResetInputSelect(CharLayAcc);
			SetupInputSelect(CharLayAcc, This->SelectCharIndex, EquipBladeCount + 1);

			This->AdjustBladeList(DriverId);

			CharLayAcc[LAY_char_dr].SetDisp(false);
			CharLayAcc[LAY_char_dr_solo].SetDisp(false);

			if (EquipBladeCount == 0)
			{
				CharLayAcc.SetLayout(This->RootAcc[LAY_status_dr], "driver_index_layout_solo");
			}

			StartControl(This->RootAcc[LAY_main][LAY_bg], GfMenuControlBuilder()
				.Duration(0.06f)
				.EventObj(CharLayAcc)
				.EventParam(4));

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			DisableInput(CharLayAcc[LAY_char_dr]);

			for (uint32 i = 0; i < GF_DRIVER_BLADE_SLOT_MAX; ++i)
			{
				DisableInput(CharLayAcc[LAY_char_bl$(i)]);
			}

			DisableInput(CharLayAcc);

			GfMenuObjOperationInfo::Remove(CharLayAcc);

			break;
		}
		case GfMenuObjEvent_CharSelectSetupDriverFadeIn::EventType:
		{
			const GfMenuObjEvent_CharSelectSetupDriverFadeIn& Event = InEvent.As<GfMenuObjEvent_CharSelectSetupDriverFadeIn>();

			ResetInputSelect(CharLayAcc);
			SetupInputSelect(CharLayAcc, 0, Event.BladeCount + 1);

			CharLayAcc.SetAlpha(0.0f);

			SetFadeIn(CharLayAcc, GfMenuCharSelectFadeType_Alpha, 1);

			break;
		}
		case GfMenuObjEvent_CharSelectSetupDriverNoFade::EventType:
		{
			const GfMenuObjEvent_CharSelectSetupDriverNoFade& Event = InEvent.As<GfMenuObjEvent_CharSelectSetupDriverNoFade>();

			ResetInputSelect(CharLayAcc);
			SetupInputSelect(CharLayAcc, 0, Event.BladeCount + 1);

			break;
		}
		case GfMenuObjEvent_CharSelectSetupDriverNoReset::EventType:
		{
			const GfMenuObjEvent_CharSelectSetupDriverNoReset& Event = InEvent.As<GfMenuObjEvent_CharSelectSetupDriverNoReset>();

			SetupInputSelect(CharLayAcc, This->SelectCharIndex, Event.BladeCount + 1);

			break;
		}
		case GfMenuObjEvent_CharSelectSpecialReturn::EventType:
		{
			const GfMenuObjEvent_CharSelectSpecialReturn& Event = InEvent.As<GfMenuObjEvent_CharSelectSpecialReturn>();

			GfMenuObjMainMenu::SetCancelKeyEnable(true);

			if (Event.bChange)
			{
				SendEvent(CharLayAcc, GfMenuObjEvent_CharChange(GfMenuReference::GetDriver(0), 0));
			}
			else
			{
				This->UpdateSpecialOperation();
				This->UpdateOutfitOperation();
			}

			if (not This->bSingleCharMode)
			{
				GfMenuObjMainMenu::OpenCharChange(CharLayAcc, GfMainMenuCharChangeMode_DriverIncludeGuest, false);
			}

			EnableInput(CharLayAcc);

			break;
		}
		case GfMenuObjEvent_CharSelectSelectChar::EventType:
		{
			This->Sequence.Call(&GfMenuObjCharSelect::SeqWaitSelect);

			SendEvent(CharLayAcc, ui::ObjEvent_InputSelect(-1, This->SelectCharIndex, false));

			uint32 DriverId = This->DriverList->GetSelectId();
			uint32 EquipBladeCount = This->GetEquipBladeCount(DriverId);

			ResetInputSelect(CharLayAcc);
			SetupInputSelect(CharLayAcc, This->SelectCharIndex, EquipBladeCount + 1);

			This->AdjustBladeList(DriverId);

			CharLayAcc[LAY_char_dr].SetDisp(false);
			CharLayAcc[LAY_char_dr_solo].SetDisp(false);

			if (EquipBladeCount == 0)
			{
				CharLayAcc.SetLayout(This->RootAcc[LAY_status_dr], "driver_index_layout_solo");
			}

			StartControl(This->RootAcc[LAY_main][LAY_bg], GfMenuControlBuilder()
				.Duration(0.06f)
				.EventObj(CharLayAcc)
				.EventParam(4));

			break;
		}
		case GfMenuObjEvent_CharChange::EventType:
		{
			const GfMenuObjEvent_CharChange& Event = InEvent.As<GfMenuObjEvent_CharChange>();

			This->RefreshCharSelect(Event.Id);
			This->UpdateSpecialOperation();
			This->UpdateOutfitOperation();

			ui::ObjAcc DriverLayAcc;

			if (This->GetEquipBladeCount(GfMenuReference::GetDriver(0)))
			{
				DriverLayAcc = CharLayAcc[LAY_char_dr];
			}
			else
			{
				DriverLayAcc = CharLayAcc[LAY_char_dr_solo];
			}

			DriverLayAcc.SetDisp(false);
			DriverLayAcc.SetAlpha(0.0f);

			for (uint32 i = 0; i < GF_DRIVER_BLADE_SLOT_MAX; ++i)
			{
				CharLayAcc[LAY_char_bl$(i)].SetDisp(false);
			}

			This->bSelectBusy = true;

			for (uint32 i = 0; i < CHARACTER_MAX; ++i)
			{
				ui::ObjAcc CharGlowImgAcc = CharLayAcc[CharGlowImgNames[i]];

				if (This->CharControlHandles[i] and This->CharControlHandles[i] == GetControlHandle(CharGlowImgAcc))
				{
					StopControl(This->CharControlHandles[i]);

					This->CharControlHandles[i] = ui::ControlHandle();
				}

				CharGlowImgAcc.SetAlpha(0.0f);
				CharGlowImgAcc.SetDisp(false);
			}

			for (uint32 i = 0; i < CHARACTER_MAX; ++i)
			{
				CharLayAcc[CharLayNames[i]].SetPriority(This->CharDefaultPriority[i]);
			}

			This->Sequence.Clear();
			This->Sequence.Call(&GfMenuObjCharSelect::SeqStreamWaitSelectBefore);
			This->Sequence.Wait(1);
			This->Sequence.Call(&GfMenuObjCharSelect::SeqStreamWaitSelect);

			DisableInput(CharLayAcc);
			StartControl(This->RootAcc[LAY_main][LAY_bg], GfMenuControlBuilder()
				.Duration(0.06f)
				.EventObj(CharLayAcc)
				.EventParam(4));

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjCharSelect::SubMenuListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc SubMenuLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			This->SetupCharSubMenu(SubMenuLayAcc);

			GfMenuCursorControlParams CursorParams;

			CursorParams.CursorParams.Type = ui::ControlCursorSelectType_Center;
			CursorParams.CursorParams.bDockAbsolute = true;
			CursorParams.ParentHandle = SubMenuLayAcc.GetParentHandle();
			CursorParams.CursorHandle = This->RootAcc[IMG_sub_cursor];
			CursorParams.ObjNameList = LAY_sub_menu_dr$;

			This->SubMenuCursor <<= GfMenuObjUtil::CreateCursor(CursorParams);

			mm::Recti16 CenterRect = SubMenuLayAcc.GetLayoutRect("icon_layout_center");
			mm::Recti16 RangeRect = SubMenuLayAcc.GetLayoutRect("icon_layout_range");
			ui::SelectObjList* SelectObjList = ui::SelectObjList::Create(MM_TAG_CALL(), GfMem_Program);

			for (uint32 i = 0; i < This->CharDriverOrderIds.GetSize(); ++i)
			{
				SelectObjList->AddObj(SubMenuLayAcc[LAY_sub_menu_dr$(i)]);
			}

			GfMenuObjUtil::PlaceObjectsHorz(SelectObjList, mm::Recti16::GetCenter(CenterRect), RangeRect.Pos.X - CenterRect.Pos.X - 1);

			SelectObjList->Clear();

			for (uint32 i = 0; i < This->CharBladeOrderIds.GetSize(); ++i)
			{
				SelectObjList->AddObj(SubMenuLayAcc[LAY_sub_menu_bl$(i)]);
			}

			GfMenuObjUtil::PlaceObjectsHorz(SelectObjList, mm::Recti16::GetCenter(CenterRect), RangeRect.Pos.X - CenterRect.Pos.X - 1);

			SelectObjList->Clear();

			for (uint32 i = 0; i < This->CharHanaOrderIds.GetSize(); ++i)
			{
				SelectObjList->AddObj(SubMenuLayAcc[LAY_sub_menu_hana$(i)]);
			}

			GfMenuObjUtil::PlaceObjectsHorz(SelectObjList, mm::Recti16::GetCenter(CenterRect), RangeRect.Pos.X - CenterRect.Pos.X - 1);

			SelectObjList->Release();

			DisableInput(SubMenuLayAcc);

			bOpen = false;

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				This->SubMenuCursor->SetDisp(true);

				AddResultCallContext(This->RootAcc[LAY_main], 0);
				EnableInput(SubMenuLayAcc);

				if (not This->bSingleCharMode)
				{
					GfMenuObjMainMenu::OpenCharChange(SubMenuLayAcc, This->SelectCharIndex ? GfMainMenuCharChangeMode_Blade : GfMainMenuCharChangeMode_Driver, false);
				}
			}
			else if (Event.Param == 3)
			{
				This->RootAcc[LAY_char_dr_move].SetDisp(false);
				This->RootAcc[LAY_char_bl_move].SetDisp(false);
			}
			else if (Event.Param == 4)
			{
				if (This->SelectCharIndex == 0)
				{
					This->SetCharPosScale(false, GfMenuReference::GetDriver(0));
				}
				else
				{
					This->SetCharPosScale(true, GfMenuReference::GetBlade(0));
				}
			}

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();

			This->SubMenuCursor->InputChange(Event.Index);

			if (This->SelectCharIndex == 0)
			{
				if (Event.Index < (int32)This->CharDriverOrderIds.GetSize())
				{
					uint32 OrderId = This->CharDriverOrderIds[Event.Index];

					if (GfMenuObjUtil::CheckMenuCondition(MNU_CharDriverOrder_useCond(OrderId)))
					{
						SubMenuLayAcc[TXT_sub_menu_info_dr].SetText(GetFSMenuDesc(MNU_CharDriverOrder_layer(OrderId)));
						SubMenuLayAcc[TXT_index_dr].SetText(GetFSMenuText(MNU_CharDriverOrder_layer(OrderId)));
					}
					else
					{
						SubMenuLayAcc[TXT_index_dr].SetText(ui::Str(menu_ms, GF_MENU_UNKNOWN_NAME_TEXT_ID));
					}
				}
			}
			else if (not GfDataHana::IsValid(GfMenuReference::GetBlade(0)))
			{
				if (Event.Index < (int32)This->CharBladeOrderIds.GetSize())
				{
					uint32 OrderId = This->CharBladeOrderIds[Event.Index];

					if (GfMenuObjUtil::CheckMenuCondition(MNU_CharBladeOrder_useCond(OrderId)))
					{
						SubMenuLayAcc[TXT_sub_menu_info_bl].SetText(GetFSMenuDesc(MNU_CharBladeOrder_layer(OrderId)));
						SubMenuLayAcc[TXT_index_bl].SetText(GetFSMenuText(MNU_CharBladeOrder_layer(OrderId)));
					}
					else
					{
						SubMenuLayAcc[TXT_index_bl].SetText(ui::Str(menu_ms, GF_MENU_UNKNOWN_NAME_TEXT_ID));
					}
				}
			}
			else
			{
				if (Event.Index < (int32)This->CharHanaOrderIds.GetSize())
				{
					uint32 OrderId = This->CharHanaOrderIds[Event.Index];

					if (GfMenuObjUtil::CheckMenuCondition(MNU_CharHanaOrder_useCond(OrderId)))
					{
						SubMenuLayAcc[TXT_sub_menu_info_hana].SetText(GetFSMenuDesc(MNU_CharHanaOrder_layer(OrderId)));
						SubMenuLayAcc[TXT_index_hana].SetText(GetFSMenuText(MNU_CharHanaOrder_layer(OrderId)));
					}
					else
					{
						SubMenuLayAcc[TXT_index_hana].SetText(ui::Str(menu_ms, GF_MENU_UNKNOWN_NAME_TEXT_ID));
					}
				}
			}

			if (Event.Index != NO_INDEX)
			{
				ui::ObjAcc SubMenuCharLayAcc;

				if (This->SelectCharIndex == 0)
				{
					SubMenuCharLayAcc = SubMenuLayAcc[LAY_sub_menu_dr$(Event.Index)];
				}
				else if (GfDataHana::IsValid(GfMenuReference::GetBlade(0)))
				{
					SubMenuCharLayAcc = SubMenuLayAcc[LAY_sub_menu_hana$(Event.Index)];
				}
				else
				{
					SubMenuCharLayAcc = SubMenuLayAcc[LAY_sub_menu_bl$(Event.Index)];
				}

				StartControl(SubMenuCharLayAcc, GfMenuControlBuilder()
					.Motion("cmn_fade_emotion", "fade_in_select")
					.StartDefault());

				This->SelectOrderIndex = Event.Index;
			}

			if (Event.PrevIndex != NO_INDEX and Event.Index != Event.PrevIndex)
			{
				GfMenuObjUtil::PlaySeCursor();
			}

			break;
		}
		case ui::ObjEvent_InputAction::EventType:
		{
			const ui::ObjEvent_InputAction& Event = InEvent.As<ui::ObjEvent_InputAction>();

			if (not This->bMoveBusy)
			{
				if (Event.Action == ui::InputActionType_Confirm)
				{
					uint16 FSMenuId = 0;
					uint16 MenuConditionId = 0;

					if (This->SelectCharIndex == 0)
					{
						uint32 OrderId = This->CharDriverOrderIds[This->SelectOrderIndex];

						if (MNU_CharDriverOrder->IsValidRowId(OrderId))
						{
							FSMenuId = MNU_CharDriverOrder_layer(OrderId);
							MenuConditionId = MNU_CharDriverOrder_useCond(OrderId);
						}
					}
					else if (not GfDataHana::IsValid(GfMenuReference::GetBlade(0)))
					{
						uint32 OrderId = This->CharBladeOrderIds[This->SelectOrderIndex];

						if (MNU_CharBladeOrder->IsValidRowId(OrderId))
						{
							FSMenuId = MNU_CharBladeOrder_layer(OrderId);
							MenuConditionId = MNU_CharBladeOrder_useCond(OrderId);
						}
					}
					else
					{
						uint32 OrderId = This->CharHanaOrderIds[This->SelectOrderIndex];

						if (MNU_CharHanaOrder->IsValidRowId(OrderId))
						{
							FSMenuId = MNU_CharHanaOrder_layer(OrderId);
							MenuConditionId = MNU_CharHanaOrder_useCond(OrderId);
						}
					}

					if (FSMenuId)
					{
						if (GfMenuObjUtil::CheckMenuCondition(MenuConditionId))
						{
							SendEvent(This->RootAcc[LAY_status], GfMenuObjEvent_CharSelectSetupStatusMove(FSMenuId));

							This->SubMenuCursor->SetDisp(false);

							GfMenuObjOperationInfo::Remove(SubMenuLayAcc);

							if (mm::OneOf(FSMenuId, GfFSMenuId_EngageBlades, GfFSMenuId_DriverKizunaRing))
							{
								StartControl(This->RootAcc[LAY_char_dr_move], GfMenuControlBuilder()
									.Motion("cmn_fade_motion_lr", "warp_r")
									.StartDefault()
									.EndDefault()
									.EndHide());

								GfMenuObjCommonStatus::CloseDriver();
							}
							else if (mm::OneOf(FSMenuId, GfFSMenuId_BladeKizunaRing, GfFSMenuId_Hanaswap, GfFSMenuId_CreateCrystallizeParts))
							{
								StartControl(This->RootAcc[LAY_char_bl_move], GfMenuControlBuilder()
									.Motion("cmn_fade_motion_lr", "warp_r")
									.StartDefault()
									.EndDefault()
									.EndHide());

								GfMenuObjCommonStatus::CloseBlade();
							}

							This->OrderFSMenuId = FSMenuId;

							if (This->SelectCharIndex == 0)
							{
								SetFadeOut(This->RootAcc[LAY_sub_menu_base_dr], GfMenuCharSelectFadeType_Alpha);
								SetFadeOut(This->RootAcc[LAY_sub_menu_contents_dr], GfMenuCharSelectFadeType_Left);
							}
							else if (not GfDataHana::IsValid(GfMenuReference::GetBlade(0)))
							{
								SetFadeOut(This->RootAcc[LAY_sub_menu_base_bl], GfMenuCharSelectFadeType_Alpha);
								SetFadeOut(This->RootAcc[LAY_sub_menu_contents_bl], GfMenuCharSelectFadeType_Left);

								This->SelectOrderCount = This->CharBladeOrderIds.GetSize();
							}
							else
							{
								SetFadeOut(This->RootAcc[LAY_sub_menu_base_hana], GfMenuCharSelectFadeType_Alpha);
								SetFadeOut(This->RootAcc[LAY_sub_menu_contents_hana], GfMenuCharSelectFadeType_Left);

								This->SelectOrderCount = This->CharHanaOrderIds.GetSize();
							}

							DisableInput(SubMenuLayAcc);
							ChangeFSLayer(This->RootAcc, GfMenuFullscreen::GetLayerIndex(This->LayerId) + 1, GetFSMenuLayerId(FSMenuId), true);

							GfMenuObjMainMenu::DisableCharChange();

							bOpen = false;

							GfMenuObjUtil::PlaySeConfirm();
						}
						else
						{
							GfMenuObjUtil::PlaySeCancel();
						}
					}
				}
				else if (Event.Action == ui::InputActionType_Cancel)
				{
					GfMenuObjUtil::PlaySeCancel();

					uint32 PrevCharSelectIndex = This->SelectCharIndex;

					if (This->bSingleCharMode)
					{
						GfMenuObjOperationInfo::Remove(SubMenuLayAcc);

						TermCallContext(This->RootAcc[LAY_main]);
						ReturnFSLayer(This->RootAcc, GfMenuFullscreen::GetLayerIndex(This->LayerId));
					}
					else
					{
						if (This->SelectCharIndex == 0)
						{
							This->RefreshDriver(GfMenuReference::GetDriver(0));

							SendEvent(This->RootAcc[LAY_char], GfMenuObjEvent_CharSelectSetupDriverNoFade(This->GetEquipBladeCount(GfMenuReference::GetDriver(0))));

							PrevCharSelectIndex = NO_INDEX;
						}
						else
						{
							uint32 BladeId = GfMenuReference::GetBlade(0);

							if (uint32 DriverId = GfDataBlade::GetDriverId(BladeId))
							{
								if (DriverId != GfMenuReference::GetDriver(0))
								{
									GfMenuReference::SetDriver(0, DriverId);

									This->RefreshDriver(DriverId);

									PrevCharSelectIndex = NO_INDEX;
								}
							}

							const GfMenuCharSelectCharInfo& CharInfo = This->CharInfos[This->DriverList->GetIndex()];

							for (uint32 i = 0; i < GF_DRIVER_BLADE_SLOT_MAX; ++i)
							{
								if (CharInfo.BladeIds[i] == BladeId)
								{
									This->SelectCharIndex = i + 1;

									break;
								}
							}

							if (This->SelectCharIndex != PrevCharSelectIndex)
							{
								This->bSelectSkipAnim = true;

								SendEvent(This->RootAcc[LAY_char], GfMenuObjEvent_CharSelectSetupDriverNoReset(This->GetEquipBladeCount(CharInfo)));
							}
						}

						SendEvent(This->RootAcc[LAY_char], GfMenuObjEvent_CharChange(GfMenuReference::GetDriver(0), 0));

						This->MoveCharSubMenuOut(This->SelectCharIndex, PrevCharSelectIndex != NO_INDEX);

						if (not This->bSingleCharMode)
						{
							StartControl(This->RootAcc[LAY_status], GfMenuControlBuilder()
								.Duration(0.4f)
								.FadeIn());
						}

						SendEvent(SubMenuLayAcc, GfMenuObjEvent_Close());

						GfMenuObjMainMenu::DisableCharChange();
					}
				}
				else if (Event.Action == ui::InputActionType_ToggleStatus)
				{
					if (This->SelectCharIndex == 0)
					{
						GfMenuObjCommonStatus::ToggleDriver();
						GfMenuObjOperationInfo::SetActionText(SubMenuLayAcc, ui::InputActionType_ToggleStatus, GfMenuObjCommonStatus::IsOpenDriver() ? 0 : 1);
					}
					else
					{
						GfMenuObjCommonStatus::ToggleBlade();
						GfMenuObjOperationInfo::SetActionText(SubMenuLayAcc, ui::InputActionType_ToggleStatus, GfMenuObjCommonStatus::IsOpenBlade() ? 0 : 1);
					}
				}
			}

			break;
		}
		case GfMenuObjEvent_Open::EventType:
		{
			if (This->bSingleCharMode)
			{
				GfMenuObjMainMenu::SetCloseKeyEnable(true);

				if (This->bSingleCharBlade)
				{
					This->SelectCharIndex = 1;

					GfMenuReference::SetBlade(0, This->SingleCharId);
				}
				else
				{
					This->SelectCharIndex = 0;

					GfMenuReference::SetDriver(0, This->SingleCharId);
				}
			}

			uint32 BladeId = 0;

			if (This->SelectCharIndex == 0)
			{
				SetFadeIn(This->RootAcc[LAY_sub_menu_base_dr], GfMenuCharSelectFadeType_Alpha);
				SetFadeIn(This->RootAcc[LAY_sub_menu_contents_dr], GfMenuCharSelectFadeType_Left, 1, SubMenuLayAcc);

				GfMenuObjCommonStatus::OpenDriver(GfMenuCommonStatusAlign_Right);
			}
			else
			{
				BladeId = GfMenuReference::GetBlade(0);

				if (GfDataHana::IsValid(BladeId))
				{
					SetFadeIn(This->RootAcc[LAY_sub_menu_base_hana], GfMenuCharSelectFadeType_Alpha);
					SetFadeIn(This->RootAcc[LAY_sub_menu_contents_hana], GfMenuCharSelectFadeType_Left, 1, SubMenuLayAcc);
				}
				else
				{
					SetFadeIn(This->RootAcc[LAY_sub_menu_base_bl], GfMenuCharSelectFadeType_Alpha);
					SetFadeIn(This->RootAcc[LAY_sub_menu_contents_bl], GfMenuCharSelectFadeType_Left, 1, SubMenuLayAcc);
				}

				if (not This->bSingleCharMode)
				{
					GfMenuObjCommonStatus::OpenBlade(GfMenuCommonStatusAlign_Right);
				}
			}

			bOpen = true;

			This->MoveCharSubMenuIn(This->SelectCharIndex, not This->bSingleCharMode, not This->GetEquipBladeCount(GfMenuReference::GetDriver(0)));

			if (This->bSingleCharMode)
			{
				This->RootAcc[LAY_status].SetDisp(false);
			}
			else
			{
				StartControl(This->RootAcc[LAY_status], GfMenuControlBuilder()
					.Duration(0.4f)
					.FadeOut());
			}

			GfMenuObjOperationInfo::Add(SubMenuLayAcc);
			GfMenuObjOperationInfo::SetGuideText(This->SelectCharIndex ? GfMenuOperationGuideId_CustomizeBlade : GfMenuOperationGuideId_CustomizeDriver, GfMenuOperationInfoGuideType_MainMenu);
			GfMenuObjMainMenu::SetSubIndexText(This->SelectCharIndex ? GfMenuMainSubContentsId_BladeSetup : GfMenuMainSubContentsId_DriverSetup);

			This->SubMenuCursor->Open(0);
			This->SubMenuCursor->SetDisp(false);

			SendEvent(SubMenuLayAcc, GfMenuObjEvent_CharSelectSelectChar(BladeId));

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			This->SubMenuCursor->SetDisp(false);

			GfMenuObjOperationInfo::Remove(SubMenuLayAcc);
			GfMenuObjOperationInfo::SetGuideText(GfMenuOperationGuideId_Characters, GfMenuOperationInfoGuideType_MainMenu);
			GfMenuObjMainMenu::SetSubIndexText(GfMenuMainSubContentsId_Characters);

			SendEvent(This->RootAcc[LAY_char], GfMenuObjEvent_CharSelectSelectChar(0));

			if (This->SelectCharIndex == 0)
			{
				SetFadeOut(This->RootAcc[LAY_sub_menu_base_dr], GfMenuCharSelectFadeType_Alpha);
				SetFadeOut(This->RootAcc[LAY_sub_menu_contents_dr], GfMenuCharSelectFadeType_Left);

				GfMenuObjCommonStatus::CloseDriver();
			}
			else if (not GfDataHana::IsValid(GfMenuReference::GetBlade(0)))
			{
				SetFadeOut(This->RootAcc[LAY_sub_menu_base_bl], GfMenuCharSelectFadeType_Alpha);
				SetFadeOut(This->RootAcc[LAY_sub_menu_contents_bl], GfMenuCharSelectFadeType_Left);

				GfMenuObjCommonStatus::CloseBlade();
			}
			else
			{
				SetFadeOut(This->RootAcc[LAY_sub_menu_base_hana], GfMenuCharSelectFadeType_Alpha);
				SetFadeOut(This->RootAcc[LAY_sub_menu_contents_hana], GfMenuCharSelectFadeType_Left);

				GfMenuObjCommonStatus::CloseBlade();
			}

			DisableInput(SubMenuLayAcc);

			bOpen = false;

			break;
		}
		case GfMenuObjEvent_CharSelectSetupReturnSubMenu::EventType:
		{
			SendEvent(This->RootAcc[LAY_status], GfMenuObjEvent_CharSelectSetupStatusReset());

			uint32 DriverId = GfMenuReference::GetDriver(0);

			if (mm::OneOf(This->OrderFSMenuId, GfFSMenuId_EngageBlades, GfFSMenuId_DriverKizunaRing))
			{
				This->SetCharPosScale(false, DriverId);

				StartControl(This->RootAcc[LAY_char_dr_move], GfMenuControlBuilder()
					.Motion("cmn_fade_motion_lr", "fade_in_r")
					.StartDefault());

				GfMenuObjCommonStatus::OpenDriver(GfMenuCommonStatusAlign_Right);
			}
			else if (mm::OneOf(This->OrderFSMenuId, GfFSMenuId_BladeKizunaRing, GfFSMenuId_Hanaswap, GfFSMenuId_CreateCrystallizeParts))
			{
				This->SetCharPosScale(true, GfMenuReference::GetBlade(0));

				StartControl(This->RootAcc[LAY_char_bl_move], GfMenuControlBuilder()
					.Motion("cmn_fade_motion_lr", "fade_in_r")
					.StartDefault());

				GfMenuObjCommonStatus::OpenBlade(GfMenuCommonStatusAlign_Right);
			}

			This->SetPartyData();
			This->AdjustBladeList(DriverId);

			uint32 DriverIndex = This->DriverList->FindId(DriverId);

			if (DriverIndex != NO_INDEX)
			{
				This->DriverList->SetIndex(DriverIndex);
			}

			if (This->SelectCharIndex == 0)
			{
				const GfMenuCharSelectCharInfo& CharInfo = This->CharInfos[This->DriverList->GetIndex()];

				for (uint32 i = 0; i < GF_DRIVER_BLADE_SLOT_MAX; ++i)
				{
					if (GfMenuObjUtil::IsValidBlade(CharInfo.BladeIds[i]))
					{
						This->RootAcc[LAY_char_bl$(i)].SetDisp(true);
						This->RootAcc[LAY_status_bl$(i)].SetDisp(true);
					}
					else
					{
						This->RootAcc[LAY_char_bl$(i)].SetDisp(false);
						This->RootAcc[LAY_status_bl$(i)].SetDisp(false);
					}
				}

				SendEvent(This->RootAcc[LAY_char], GfMenuObjEvent_CharSelectSetupDriverNoFade(This->GetEquipBladeCount(CharInfo)));
			}

			if (This->SelectCharIndex == 0)
			{
				SetFadeIn(This->RootAcc[LAY_sub_menu_base_dr], GfMenuCharSelectFadeType_Alpha);
				SetFadeIn(This->RootAcc[LAY_sub_menu_contents_dr], GfMenuCharSelectFadeType_Left, 1, SubMenuLayAcc);

				GfMenuObjOperationInfo::SetActionText(SubMenuLayAcc, ui::InputActionType_ToggleStatus, GfMenuObjCommonStatus::IsOpenDriver() ? 0 : 1);
			}
			else if (not GfDataHana::IsValid(GfMenuReference::GetBlade(0)))
			{
				This->RootAcc[LAY_sub_menu_hana].SetDisp(false);
				This->RootAcc[LAY_sub_menu_bl].SetDisp(true);

				SetFadeIn(This->RootAcc[LAY_sub_menu_base_bl], GfMenuCharSelectFadeType_Alpha);
				SetFadeIn(This->RootAcc[LAY_sub_menu_contents_bl], GfMenuCharSelectFadeType_Left, 1, SubMenuLayAcc);

				GfMenuObjOperationInfo::SetActionText(SubMenuLayAcc, ui::InputActionType_ToggleStatus, GfMenuObjCommonStatus::IsOpenBlade() ? 0 : 1);

				if (This->SelectOrderCount != This->CharBladeOrderIds.GetSize())
				{
					GfMenuObjUtil::ChangeCursorTarget(This->SubMenuCursor, SubMenuLayAcc.GetParentHandle(), LAY_sub_menu_bl$);

					SetupInputSelect(SubMenuLayAcc, 0, This->CharBladeOrderIds.GetSize());
				}
			}
			else
			{
				This->RootAcc[LAY_sub_menu_bl].SetDisp(false);
				This->RootAcc[LAY_sub_menu_hana].SetDisp(true);

				SetFadeIn(This->RootAcc[LAY_sub_menu_base_hana], GfMenuCharSelectFadeType_Alpha);
				SetFadeIn(This->RootAcc[LAY_sub_menu_contents_hana], GfMenuCharSelectFadeType_Left, 1, SubMenuLayAcc);

				GfMenuObjOperationInfo::SetActionText(SubMenuLayAcc, ui::InputActionType_ToggleStatus, GfMenuObjCommonStatus::IsOpenBlade() ? 0 : 1);

				if (This->SelectOrderCount != This->CharHanaOrderIds.GetSize())
				{
					GfMenuObjUtil::ChangeCursorTarget(This->SubMenuCursor, SubMenuLayAcc.GetParentHandle(), LAY_sub_menu_hana$);

					SetupInputSelect(SubMenuLayAcc, 0, This->CharHanaOrderIds.GetSize());
				}
			}

			bOpen = true;

			GfMenuObjOperationInfo::Add(SubMenuLayAcc);
			GfMenuObjOperationInfo::SetGuideText(This->SelectCharIndex ? GfMenuOperationGuideId_CustomizeBlade : GfMenuOperationGuideId_CustomizeDriver, GfMenuOperationInfoGuideType_MainMenu);
			GfMenuObjMainMenu::SetSubIndexText(This->SelectCharIndex ? GfMenuMainSubContentsId_BladeSetup : GfMenuMainSubContentsId_DriverSetup);

			EnableInput(SubMenuLayAcc);

			if (not This->bSingleCharMode)
			{
				GfMenuObjMainMenu::OpenCharChange(SubMenuLayAcc, This->SelectCharIndex ? GfMainMenuCharChangeMode_Blade : GfMainMenuCharChangeMode_Driver, false);
			}

			break;
		}
		case GfMenuObjEvent_CharSelectSelectChar::EventType:
		{
			const GfMenuObjEvent_CharSelectSelectChar& Event = InEvent.As<GfMenuObjEvent_CharSelectSelectChar>();

			if (This->SelectCharIndex == 0)
			{
				This->RootAcc[LAY_sub_menu_dr].SetDisp(true);
				This->RootAcc[LAY_sub_menu_bl].SetDisp(false);
				This->RootAcc[LAY_sub_menu_hana].SetDisp(false);

				GfMenuObjUtil::ChangeCursorTarget(This->SubMenuCursor, SubMenuLayAcc.GetParentHandle(), LAY_sub_menu_dr$);

				ResetInputSelect(SubMenuLayAcc);
				SetupInputSelect(SubMenuLayAcc, 0, This->CharDriverOrderIds.GetSize());
			}
			else if (not GfDataHana::IsValid(Event.BladeId))
			{
				This->RootAcc[LAY_sub_menu_dr].SetDisp(false);
				This->RootAcc[LAY_sub_menu_hana].SetDisp(false);
				This->RootAcc[LAY_sub_menu_bl].SetDisp(true);
				This->RootAcc[LAY_sub_menu_base_bl].SetDisp(true);
				This->RootAcc[LAY_sub_menu_base_bl].SetAlpha(1.0f);
				This->RootAcc[LAY_sub_menu_contents_bl].SetDisp(true);

				GfMenuObjUtil::ChangeCursorTarget(This->SubMenuCursor, SubMenuLayAcc.GetParentHandle(), LAY_sub_menu_bl$);

				ResetInputSelect(SubMenuLayAcc);
				SetupInputSelect(SubMenuLayAcc, 0, This->CharBladeOrderIds.GetSize());
			}
			else
			{
				This->RootAcc[LAY_sub_menu_dr].SetDisp(false);
				This->RootAcc[LAY_sub_menu_bl].SetDisp(false);
				This->RootAcc[LAY_sub_menu_hana].SetDisp(true);
				This->RootAcc[LAY_sub_menu_base_hana].SetDisp(true);
				This->RootAcc[LAY_sub_menu_base_hana].SetAlpha(1.0f);
				This->RootAcc[LAY_sub_menu_contents_hana].SetDisp(true);

				GfMenuObjUtil::ChangeCursorTarget(This->SubMenuCursor, SubMenuLayAcc.GetParentHandle(), LAY_sub_menu_hana$);

				ResetInputSelect(SubMenuLayAcc);
				SetupInputSelect(SubMenuLayAcc, 0, This->CharHanaOrderIds.GetSize());
			}

			break;
		}
		case GfMenuObjEvent_CharChange::EventType:
		{
			const GfMenuObjEvent_CharChange& Event = InEvent.As<GfMenuObjEvent_CharChange>();

			This->bMoveBusy = true;

			if (This->SelectCharIndex == 0)
			{
				GfMenuReference::SetDriver(0, Event.Id);

				This->RootAcc[LAY_char_dr_move].SetDisp(false);

				StopControl(This->RootAcc[LAY_char_dr_move]);

				This->Sequence.Clear();
				This->Sequence.Wait(1);
				This->Sequence.Call(&GfMenuObjCharSelect::SeqStreamWaitMoveDriver);
			}
			else
			{
				GfMenuReference::SetBlade(0, Event.Id);

				SendEvent(SubMenuLayAcc, GfMenuObjEvent_CharSelectSelectChar(Event.Id));

				This->RootAcc[LAY_char_bl_move].SetDisp(false);

				StopControl(This->RootAcc[LAY_char_bl_move]);

				This->Sequence.Clear();
				This->Sequence.Wait(1);
				This->Sequence.Call(&GfMenuObjCharSelect::SeqStreamWaitMoveBlade);
			}

			StartControl(This->RootAcc[LAY_main][LAY_bg], GfMenuControlBuilder()
				.Duration(0.06f)
				.EventObj(SubMenuLayAcc)
				.EventParam(4));

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjCharSelect::DetailListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc DetailLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			bBlade = false;

			break;
		}
		case ui::ObjEvent_InputAction::EventType:
		{
			const ui::ObjEvent_InputAction& Event = InEvent.As<ui::ObjEvent_InputAction>();

			if (Event.Action == ui::InputActionType_Cancel)
			{
				GfMenuObjMainMenu::SetSubIndexText(bBlade ? GfMenuMainSubContentsId_BladeSetup : GfMenuMainSubContentsId_DriverSetup);
			}

			break;
		}
		case GfMenuObjEvent_CharSelectOpenDetail::EventType:
		{
			const GfMenuObjEvent_CharSelectOpenDetail& Event = InEvent.As<GfMenuObjEvent_CharSelectOpenDetail>();

			bBlade = Event.bBlade;

			DetailLayAcc.SetDisp(true);

			GfMenuObjMainMenu::SetSubIndexText(bBlade ? GfMenuMainSubContentsId_BladeInfo : GfMenuMainSubContentsId_DriverInfo);

			EnableInput(DetailLayAcc);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjCharSelect::StatusListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc StatusLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case GfMenuObjEvent_CharSelectSetupStatusMove::EventType:
		{
			const GfMenuObjEvent_CharSelectSetupStatusMove& Event = InEvent.As<GfMenuObjEvent_CharSelectSetupStatusMove>();

			This->StatusPos = StatusLayAcc.GetPosition();

			switch (Event.FSMenuId)
			{
				case GfFSMenuId_EnhanceArts:
				{
					mm::Recti16 Rect = This->RootAcc[LAY_main].GetLayoutRect("drindex_atst");

					StatusLayAcc.SetPosition(Rect.Pos);

					break;
				}
				case GfFSMenuId_EngageBlades:
				{
					mm::Recti16 Rect = This->RootAcc[LAY_main].GetLayoutRect("drindex_atst");

					StatusLayAcc.SetPosition(mm::Vec2i16(-This->StatusPos.X - Rect.Size.X, Rect.Pos.Y));

					break;
				}
				case GfFSMenuId_Accessories:
				{
					mm::Recti16 Rect = This->RootAcc[LAY_main].GetLayoutRect("drindex_acs");

					StatusLayAcc.SetPosition(Rect.Pos);

					break;
				}
			}

			break;
		}
		case GfMenuObjEvent_CharSelectSetupStatusReset::EventType:
		{
			StatusLayAcc.SetPosition(This->StatusPos);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjCharSelect::DriverListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	switch (InEvent.Type)
	{
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				This->bSelectBusy = false;

				EnableInput(This->RootAcc[LAY_char]);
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

void GfMenuObjCharSelect::MoveListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	switch (InEvent.Type)
	{
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				This->bMoveBusy = false;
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
