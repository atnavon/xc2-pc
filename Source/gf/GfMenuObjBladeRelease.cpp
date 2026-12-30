#include "GfMenuObjBladeRelease.h"

#include "GfDataBlade.h"
#include "GfDataDriver.h"
#include "GfGameManager.h"
#include "GfGameParty.h"
#include "GfGameUtil.h"
#include "GfGameVoice.h"
#include "GfItemUtil.h"
#include "GfMenuBladeList.h"
#include "GfMenuCharDataAdapter.h"
#include "GfMenuCommon.h"
#include "GfMenuDriverList.h"
#include "GfMenuFullscreen.h"
#include "GfMenuIdList.h"
#include "GfMenuItemList.h"
#include "GfMenuManager.h"
#include "GfMenuObjCharSelect.h"
#include "GfMenuObjCommonStatus.h"
#include "GfMenuObjCommonText.h"
#include "GfMenuObjMainMenu.h"
#include "GfMenuObjOperationInfo.h"
#include "GfMenuObjOutfit.h"
#include "GfMenuObjPopup.h"
#include "GfMenuObjSort.h"
#include "GfMenuObjUtil.h"
#include "GfMenuReference.h"
#include "GfSmallComFieldVoice.h"
#include "GfSmallComPartyChange.h"
#include "UIO_mnu095_blade_release.h"

#include "ui/SelectObjList.h"

static constexpr uint32 FS_INPUT = 1;
static constexpr uint32 GRID_ROWS = 3;
static constexpr uint32 GRID_COLUMNS = 5;

GfMenuObjBladeRelease::GfMenuObjBladeRelease(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
	, Sequence(this)
	, ImageSequence(this)
{
	RewardItemList <<= GfMenuItemList::Create(MM_TAG_CALL());
	SubMenuIdList <<= GfMenuIdList::Create(MM_TAG_CALL());
	DriverList <<= GfMenuDriverList::Create(MM_TAG_CALL());
	CallContext <<= GfMenuCallContext::Create(MM_TAG_CALL());
	CustomizeCallContext <<= GfMenuCallContext::Create(MM_TAG_CALL());
}

GfMenuObjBladeRelease::~GfMenuObjBladeRelease()
{
}

void GfMenuObjBladeRelease::Initialize()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];
	ui::ObjAcc ListLayAcc = MainLayAcc[LAY_list_bl];

	CreateListener<MainListener>(this, MainLayAcc);
	CreateListener<ListListener>(this, ListLayAcc);

	BladeList <<= GfMenuBladeList::Create(MM_TAG_CALL());

	GfMenuBladeListReleasableParams BladeListParams;

	BladeListParams.PageRowSize = GRID_ROWS;
	BladeListParams.PageColumnSize = GRID_COLUMNS;

	BladeList->SetupFromReleasable(BladeListParams);

	GfMenuReference::SetBlade(0, 0);

	BladeObjList <<= ui::SelectObjList::Create(MM_TAG_CALL(), GfMem_Program);
	BladeObjList->PickupObj(ListLayAcc, LAY_list_bl$);

	ui::ControlCursorSelectParams CursorParams;

	CursorParams.Type = ui::ControlCursorSelectType_Center;
	CursorParams.bDockAbsolute = true;
	CursorParams.IdleAnimationName = "loop";

	Cursor <<= ui::ControlCursorSelect::Create(MM_TAG_CALL(), ListLayAcc[IMG_list_bl_cursor], CursorParams, BladeObjList);

	for (uint32 i = 0; i < BladeObjList->GetSize(); ++i)
	{
		GfMenuCharDataAdapter::CreateFromBladeList(ListLayAcc[IMG_list_bl_face$(i)], GfMenuCharDataAdapterMode_Img_FaceIcon, BladeList, i, false);
		GfMenuCharDataAdapter::CreateFromBladeList(ListLayAcc[IMG_list_bl_info_elem$(i)], GfMenuCharDataAdapterMode_Img_BladeAttrIcon, BladeList, i, false);

		if (GfMenuCharDataAdapter* Adapter = GfMenuCharDataAdapter::CreateFromBladeList(ListLayAcc[IMG_list_bl_info_wpn$(i)], GfMenuCharDataAdapterMode_Img_BladeWeaponIcon, BladeList, i, false))
		{
			Adapter->SetLinkDispObjHandle(ListLayAcc[IMG_list_bl_info_wpn_base$(i)]);
		}

		GfMenuCharDataAdapter::CreateFromBladeList(ListLayAcc[IMG_list_bl_info_role$(i)], GfMenuCharDataAdapterMode_Img_BladeRoleIcon, BladeList, i, false);
		GfMenuCharDataAdapter::CreateFromBladeList(ListLayAcc[IMG_list_bl_info_mer$(i)], GfMenuCharDataAdapterMode_Disp_BladeInMercenary, BladeList, i, false);
		GfMenuCharDataAdapter::CreateFromBladeListOwnerDriver(ListLayAcc[IMG_list_bl_info_dr$(i)], GfMenuCharDataAdapterMode_Img_FaceIcon, BladeList, i, false);

		if (GfMenuCharDataAdapter* Adapter = GfMenuCharDataAdapter::CreateFromBladeList(ListLayAcc[IMG_list_bl_lock$(i)], GfMenuCharDataAdapterMode_Disp_BladeFavorite, BladeList, i, true))
		{
			Adapter->SetDispAlphaMode(true);
		}
	}

	GfMenuObjUtil::CreateScrollbarPlugin(ListLayAcc[IMG_list_bl_scroll_bar], BladeList, IMG_list_bl_scroll_bar_base, true);

	SetFSInputObj(FS_INPUT, ListLayAcc);
	SendEvent(ListLayAcc, GfMenuObjEvent_BladeReleaseListOpen(false));

	ui::ObjAcc BladeImgAcc = MainLayAcc[IMG_bl_img];

	GfMenuCharDataAdapter::CreateFromReferenceBlade(BladeImgAcc, GfMenuCharDataAdapterMode_Img_BladeBustup, 0, false);

	BladeImgAcc.SetAlpha(0.0f);
	BladeImgAcc.SetStreamImage2();

	GfDriverIdList PartyDriverIds;

	GfDataDriver::GetListPartyAll(PartyDriverIds);

	for (uint32 i = 0; i < PartyDriverIds.GetSize(); ++i)
	{
		uint32 DriverId = PartyDriverIds[i];

		if (DriverId == GfDriverId_Rex)
		{
			if (not GfGameManager::IsRexAwakening())
			{
				DriverIdList.Add(DriverId);
			}
		}
		else if (mm::OneOf(DriverId, GfDriverId_Nia, GfDriverId_Sieg, GfDriverId_Melef))
		{
			DriverIdList.Add(DriverId);
		}
	}

	ui::ListInfoParams SubMenuIdListParams;

	SubMenuIdListParams.PageRowSize = 3;

	SubMenuIdList->Initialize(GfMem_Program, SubMenuIdListParams);

	ui::ListInfoParams DriverListParams;

	DriverListParams.PageRowSize = DriverIdList.GetSize();

	DriverList->Initialize(GfMem_Program, DriverListParams);

	GfMenuObj::Initialize();
}

void GfMenuObjBladeRelease::Finalize()
{
	if (VoiceHandle)
	{
		GfGameVoice::StopVoice(VoiceHandle);

		VoiceHandle = GfVoiceHandle();
	}

	GfMenuObj::Finalize();
}

void GfMenuObjBladeRelease::Update()
{
	Sequence.Update();
	ImageSequence.Update();
}

void GfMenuObjBladeRelease::RefreshFavoriteAction(ui::ObjAcc InListLayAcc, uint32 InBladeId)
{
	if (InBladeId)
	{
		bool bValidBlade = GfMenuObjUtil::IsValidBlade(InBladeId);

		GfMenuObjOperationInfo::SetActionEnable(InListLayAcc, ui::InputActionType_Action4, bValidBlade);

		if (bValidBlade)
		{
			GfMenuObjOperationInfo::SetActionText(InListLayAcc, ui::InputActionType_Action4, GfDataBlade::IsFavorite(InBladeId) ? 1 : 0);
		}
	}
	else
	{
		GfMenuObjOperationInfo::SetActionEnable(InListLayAcc, ui::InputActionType_Action4, false);
	}
}

void GfMenuObjBladeRelease::SelectBlade(uint32 InBladeId)
{
	uint32 PrevBladeId = GfMenuReference::GetBlade(0);

	GfMenuReference::SetBlade(0, InBladeId);

	if (GfMenuObjUtil::IsBladeDifferentImage(PrevBladeId, InBladeId))
	{
		ui::ObjAcc BladeImgAcc = RootAcc[IMG_bl_img];

		StopControl(BladeImgAcc);

		BladeImgAcc.SetAlpha(0.0f);

		if (InBladeId)
		{
			ImageSequence.Clear();
			ImageSequence.Call(&GfMenuObjBladeRelease::SeqOpenImage);
		}
	}
}

void GfMenuObjBladeRelease::SortBladeList(uint32 InSortId)
{
	bool bSortReverse = false;

	switch (InSortId)
	{
		case GfMenuSortId_WeaponType:
		case GfMenuSortId_Attribute:
		case GfMenuSortId_Creator:
			bSortReverse = true;
			break;
	}

	BladeList->Sort(InSortId, bSortReverse);
}

bool GfMenuObjBladeRelease::SeqOpenImage()
{
	ui::ObjAcc BladeImgAcc = RootAcc[IMG_bl_img];

	if (BladeImgAcc.IsStreaming())
	{
		BladeImgAcc.SetAlpha(0.0f);

		return false;
	}

	RootAcc[LAY_main].SetLayout(BladeImgAcc, "bl_img01");

	GfMenuCharImageParams ImageParams;

	if (GfMenuObjUtil::GetCharImageParams(true, GfMenuReference::GetBlade(0), 1, ImageParams))
	{
		GfMenuObjUtil::Scale(BladeImgAcc, ImageParams.Scale);
		GfMenuObjUtil::AddPos(BladeImgAcc, ImageParams.Offset.X, ImageParams.Offset.Y);
	}

	BladeImgAcc.SetAlpha(1.0f);

	StartControl(BladeImgAcc, GfMenuControlBuilder()
		.Motion("cmn_fade_motion_lr", "fade_in_r")
		.StartDefault()
		.EndDefault());

	BladeImgAcc.SetAlpha(0.0f);

	return true;
}

bool GfMenuObjBladeRelease::SeqReleaseConfirm(uint32& InOutState)
{
	if (InOutState == 0)
	{
		GfMenuManager::OpenCommonWindow(GfMenuCommonWindowId_ReleaseBlade);

		InOutState++;

		return false;
	}

	if (GfMenuManager::IsOpenCommonWindow())
	{
		return false;
	}

	if (GfMenuManager::GetCommonWindowResult() == 0)
	{
		Sequence.Call(&GfMenuObjBladeRelease::SeqReleaseEffect1);
		Sequence.Call(&GfMenuObjBladeRelease::SeqReleaseEffect2);
		Sequence.Call(&GfMenuObjBladeRelease::SeqReleaseExec);
		Sequence.Call(&GfMenuObjBladeRelease::SeqReleaseReward);
	}

	Sequence.Call(&GfMenuObjBladeRelease::SeqReleaseResume);

	return true;
}

bool GfMenuObjBladeRelease::SeqReleaseEffect1(uint32& InOutState)
{
	ui::ObjAcc BladeImgAcc = RootAcc[IMG_bl_img];

	if (InOutState == 0)
	{
		StartControl(BladeImgAcc, GfMenuControlBuilder()
			.Brightness(1.0f)
			.Duration(1.0f));

		VoiceHandle = GfSmallComFieldVoice::CreateReleaseBlade(BladeList->GetSelectId());
		bEffectSkip = false;

		InOutState++;

		return false;
	}

	if (not bEffectSkip and GfMenuObjUtil::IsVoiceSkip())
	{
		GfGameVoice::StopVoice(VoiceHandle);

		VoiceHandle = GfVoiceHandle();

		if (IsControlBusy(BladeImgAcc))
		{
			StartControl(BladeImgAcc, GfMenuControlBuilder()
				.Brightness(1.0f)
				.Duration(0.2f));
		}

		bEffectSkip = true;
	}

	if (IsControlBusy(BladeImgAcc))
	{
		return false;
	}

	if (GfGameVoice::GetResult(VoiceHandle) < GfGameVoiceResult_Stop)
	{
		return false;
	}

	VoiceHandle = GfVoiceHandle();

	return true;
}

bool GfMenuObjBladeRelease::SeqReleaseEffect2(uint32& InOutState)
{
	ui::ObjAcc BladeImgLayAcc = RootAcc[LAY_bl_img];

	if (InOutState == 0)
	{
		StartControl(BladeImgLayAcc, GfMenuControlBuilder()
			.FadeOut()
			.Duration(bEffectSkip ? 0.2f : 1.0f)
			.EndDefault()
			.EndHide());

		InOutState++;

		return false;
	}

	if (not bEffectSkip and GfMenuObjUtil::IsVoiceSkip())
	{
		if (IsControlBusy(BladeImgLayAcc))
		{
			StartControl(BladeImgLayAcc, GfMenuControlBuilder()
				.FadeOut()
				.Duration(0.2f)
				.EndDefault()
				.EndHide());
		}

		bEffectSkip = true;
	}

	if (IsControlBusy(BladeImgLayAcc))
	{
		return false;
	}

	RootAcc[IMG_bl_img].SetColorAdd("black");

	return true;
}

bool GfMenuObjBladeRelease::SeqReleaseExec()
{
	uint32 BladeId = BladeList->GetSelectId();

	mm::InlineVector<uint32, 32> ItemIds;

	GfGameUtil::ExecBladeReleaseAddRewardItem(ItemIds, BladeId);

	ui::ListInfoParams ItemListParams;

	ItemListParams.PageRowSize = mm::Math::Max(ItemIds.GetSize(), 1);

	RewardItemList->Initialize(GfMem_Program, ItemListParams);

	for (uint32 ItemId : ItemIds)
	{
		GfMenuItemInfo ItemInfo;

		ItemInfo.Id = ItemId;
		ItemInfo.Type = GfItemUtil::GetType(ItemId);
		ItemInfo.Count = 1;

		RewardItemList->AddItem(ItemInfo, false);
	}

	GfGameUtil::ExecBladeActivateUnuse(BladeId, true);
	GfMenuObjPopup::RemoveBlade(BladeId);

	BladeList->RemoveContents(BladeList->GetIndex());

	GfMenuReference::SetBlade(0, 0);

	return true;
}

bool GfMenuObjBladeRelease::SeqReleaseReward(uint32& InOutState)
{
	if (RewardItemList->IsEmpty())
	{
		return true;
	}

	if (InOutState == 0)
	{
		CallContext->Reset();

		GfMenuObjCommonText::OpenGetItem(CallContext, RewardItemList);

		InOutState++;

		return false;
	}

	if (not CallContext->IsTerm())
	{
		return false;
	}

	return true;
}

bool GfMenuObjBladeRelease::SeqReleaseResume()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	SendEvent(MainLayAcc[LAY_list_bl], GfMenuObjEvent_BladeReleaseListOpen(false));

	GfMenuObjMainMenu::SetCloseKeyEnable(true);

	MainLayAcc[LAY_bl_img].SetDisp(true);
	MainLayAcc[LAY_bl_img].SetAlpha(1.0f);

	return true;
}

bool GfMenuObjBladeRelease::SeqSubMenuOpen(uint32& InOutState)
{
	if (InOutState == 0)
	{
		const GfMenuBladeInfo& BladeInfo = BladeList->GetSelectContents();

		SubMenuIdList->Clear();
		SubMenuIdList->AddId(1);

		if (GfMenuObjOutfit::HasOutfit(BladeInfo.Id))
		{
			SubMenuIdList->AddId(GfMenuSelectMsgId_ChangeOutfit);
		}

		if (not GfMenuObjUtil::IsScenarioBlade(BladeInfo.Id)
			and BladeInfo.Id != GfDataBlade::GetRexDefaultCommonBladeId()
			and not DriverIdList.IsEmpty()
			and GfItemUtil::GetBoxItemCount(GfPreciousItemId_BladeOwnerChange) != 0
			and not GfDataBlade::IsFreeEngage(BladeInfo.Id)
			and (DriverIdList.GetSize() > 1 or DriverIdList[0] != BladeInfo.DriverId))
		{
			SubMenuIdList->AddId(2);
		}

		CallContext->Reset();

		GfMenuObjCommonText::OpenSubMenu(CallContext, SubMenuIdList, GfMenuCommonTextSelectParams());

		SubMenuIndex = NO_INDEX;

		InOutState++;

		return false;
	}

	GfMenuCallContextResult Result;

	if (CallContext->PopResult(Result))
	{
		if (Result.Value2 == 0)
		{
			SubMenuIndex = Result.Value1;
		}
	}

	if (not CallContext->IsTerm())
	{
		return false;
	}

	if (SubMenuIndex != NO_INDEX)
	{
		switch (SubMenuIdList->GetId(SubMenuIndex))
		{
			case 1:
			{
				Sequence.Call(&GfMenuObjBladeRelease::SeqSubMenuOpenCustomize);

				break;
			}
			case 2:
			{
				uint32 BladeId = BladeList->GetSelectId();

				if (GfMenuObjUtil::IsLastEngagedBlade(BladeId))
				{
					Sequence.Call(&GfMenuObjBladeRelease::SeqSubMenuErrorOverrideLastEngaged);
				}
				else if (GfDataBlade::GetCreatorDriverId(BladeId) == GfDriverId_Rex and GfMenuObjUtil::IsLastBlade(BladeId))
				{
					Sequence.Call(&GfMenuObjBladeRelease::SeqSubMenuErrorOverrideLast);
				}
				else
				{
					Sequence.Call(&GfMenuObjBladeRelease::SeqSubMenuOverride);
				}

				break;
			}
			case GfMenuSelectMsgId_ChangeOutfit:
			{
				Sequence.Call(&GfMenuObjBladeRelease::SeqSubMenuOutfit);

				break;
			}
		}
	}
	else
	{
		Sequence.Call(&GfMenuObjBladeRelease::SeqSubMenuEnd);
	}

	return true;
}

bool GfMenuObjBladeRelease::SeqSubMenuOpenCustomize()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	SetCommonFadeOut(MainLayAcc[LAY_list_bl], GfMenuCommonFadeType_Alpha);
	SetCommonFadeOut(MainLayAcc[LAY_index], GfMenuCommonFadeType_Alpha);

	uint32 BladeId = BladeList->GetSelectId();

	GfMenuObjCharSelect::SetBlade(BladeId);

	ChangeFSLayer(MainLayAcc, GfMenuFullscreen::GetLayerIndex(LayerId) + 1, GfMenuLayerId_CharSelect, true);

	Sequence.Call(&GfMenuObjBladeRelease::SeqSubMenuWaitLoadCustomize);

	return true;
}

bool GfMenuObjBladeRelease::SeqSubMenuWaitLoadCustomize()
{
	if (GfMenuManager::IsSwitchingFullscreen())
	{
		return false;
	}

	CustomizeCallContext->Reset();

	if (not GfMenuObjCharSelect::Attach(CustomizeCallContext))
	{
		return false;
	}

	Sequence.Call(&GfMenuObjBladeRelease::SeqSubMenuWaitEndCustomize);

	RootAcc[LAY_bl_img].SetDisp(false);

	return true;
}

bool GfMenuObjBladeRelease::SeqSubMenuWaitEndCustomize()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	if (not CustomizeCallContext->IsTerm())
	{
		return false;
	}

	SetCommonFadeIn(MainLayAcc[LAY_bl_img], GfMenuCommonFadeType_Alpha);
	SetCommonFadeIn(MainLayAcc[LAY_list_bl], GfMenuCommonFadeType_Alpha);
	SetCommonFadeIn(MainLayAcc[LAY_index], GfMenuCommonFadeType_Alpha);

	GfMenuObjOperationInfo::SetGuideText(GfMenuOperationGuideId_SelectBlade, GfMenuOperationInfoGuideType_MainMenu);
	GfMenuObjMainMenu::SetSubIndexText(GfMenuMainSubContentsId_ManageBlades);

	Sequence.Wait(5);
	Sequence.Call(&GfMenuObjBladeRelease::SeqSubMenuEnd);

	return true;
}

bool GfMenuObjBladeRelease::SeqSubMenuOutfit(uint32& InOutState)
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	if (InOutState == 0)
	{
		SetCommonFadeOut(MainLayAcc[LAY_bl_img], GfMenuCommonFadeType_Alpha);
		SetCommonFadeOut(MainLayAcc[LAY_list_bl], GfMenuCommonFadeType_Alpha);
		SetCommonFadeOut(MainLayAcc[LAY_index], GfMenuCommonFadeType_Alpha);

		GfMenuObjCommonStatus::CloseBlade();

		RegisterFSLayerParam(GfMenuLayerId_Outfit, BladeList->GetSelectId());
		ChangeFSLayer(MainLayAcc, GfMenuFullscreen::GetLayerIndex(LayerId) + 1, GfMenuLayerId_Outfit, true);

		InOutState++;

		return false;
	}

	if (GfMenuManager::IsSwitchingFullscreen())
	{
		return false;
	}

	if (InOutState == 1)
	{
		if (GfMenuFullscreen::GetLayerIndex(GfMenuLayerId_Outfit) != NO_INDEX)
		{
			InOutState++;
		}

		return false;
	}

	if (GfMenuFullscreen::GetLayerIndex(GfMenuLayerId_Outfit) != NO_INDEX)
	{
		return false;
	}

	SetCommonFadeIn(MainLayAcc[LAY_bl_img], GfMenuCommonFadeType_Alpha);
	SetCommonFadeIn(MainLayAcc[LAY_list_bl], GfMenuCommonFadeType_Alpha);
	SetCommonFadeIn(MainLayAcc[LAY_index], GfMenuCommonFadeType_Alpha);

	GfMenuObjCommonStatus::OpenBlade(GfMenuCommonStatusAlign_Right);

	Sequence.Wait(5);
	Sequence.Call(&GfMenuObjBladeRelease::SeqSubMenuEnd);

	return true;
}

bool GfMenuObjBladeRelease::SeqSubMenuErrorOverrideLastEngaged(uint32& InOutState)
{
	if (InOutState == 0)
	{
		GfMenuManager::OpenCommonWindow(GfMenuCommonWindowId_CannotOverdriveLastEngagedBlade);

		InOutState++;

		return false;
	}

	if (GfMenuManager::IsOpenCommonWindow())
	{
		return false;
	}

	Sequence.Call(&GfMenuObjBladeRelease::SeqSubMenuOpen);

	return true;
}

bool GfMenuObjBladeRelease::SeqSubMenuErrorOverrideLast(uint32& InOutState)
{
	if (InOutState == 0)
	{
		GfMenuManager::OpenCommonWindow(GfMenuCommonWindowId_CannotOverdriveLastBlade);

		InOutState++;

		return false;
	}

	if (GfMenuManager::IsOpenCommonWindow())
	{
		return false;
	}

	Sequence.Call(&GfMenuObjBladeRelease::SeqSubMenuOpen);

	return true;
}

bool GfMenuObjBladeRelease::SeqSubMenuOverride(uint32& InOutState)
{
	if (InOutState == 0)
	{
		const GfMenuBladeInfo& BladeInfo = BladeList->GetSelectContents();

		DriverList->Clear();

		for (uint32 i = 0; i < DriverIdList.GetSize(); ++i)
		{
			if (DriverIdList[i] != BladeInfo.DriverId)
			{
				GfMenuDriverInfo DriverInfo;

				DriverInfo.Id = DriverIdList[i];

				DriverList->AddContents(DriverInfo);
			}
		}

		CallContext->Reset();

		GfMenuObjCommonText::OpenDriverChange(CallContext, BladeInfo.DriverId, DriverList);

		InOutState++;

		return false;
	}

	if (not CallContext->IsTerm())
	{
		return false;
	}

	GfMenuCallContextResult Result;

	if (CallContext->PopResult(Result) and Result.Value2 == 0)
	{
		const GfMenuBladeInfo& BladeInfo = BladeList->GetSelectContents();

		if (GfDataBlade::IsActivateDriver(BladeInfo.Id))
		{
			uint32 BladeSlot = GfDataBlade::GetBladeSlot(BladeInfo.Id);

			if (BladeSlot != NO_INDEX)
			{
				GfSmallComPartyChange::RemoveBlade(BladeInfo.DriverId, BladeSlot, true);
			}
		}

		DriverList->SetIndex(Result.Value1);

		GfDataBlade::SetCreatorDriverId(BladeInfo.Id, DriverList->GetSelectId());
		GfItemUtil::DecItemBox(GfPreciousItemId_BladeOwnerChange, 1);

		Sequence.Call(&GfMenuObjBladeRelease::SeqSubMenuOwnerChange);
	}
	else
	{
		Sequence.Call(&GfMenuObjBladeRelease::SeqSubMenuOpen);
	}

	return true;
}

bool GfMenuObjBladeRelease::SeqSubMenuOwnerChange(uint32& InOutState)
{
	if (InOutState == 0)
	{
		const GfMenuBladeInfo& BladeInfo = BladeList->GetSelectContents();

		CallContext->Reset();

		GfMenuObjCommonText::OpenOwnerChange(CallContext, BladeInfo.DriverId, DriverList->GetSelectId());

		InOutState++;

		return false;
	}

	if (not CallContext->IsTerm())
	{
		return false;
	}

	BladeList->UpdateOwner();

	Sequence.Call(&GfMenuObjBladeRelease::SeqSubMenuEnd);

	return true;
}

bool GfMenuObjBladeRelease::SeqSubMenuEnd()
{
	SendEvent(RootAcc[LAY_list_bl], GfMenuObjEvent_BladeReleaseListOpen(true));

	GfMenuObjMainMenu::SetCloseKeyEnable(true);

	return true;
}

void GfMenuObjBladeRelease::MainListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MainLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			StartPresetControl(MainLayAcc, GfMenuPresetControlBuilder()
				.Alpha()
				.In());

			break;
		}
		case ui::ObjEvent_Terminate::EventType:
		{
			StartPresetControl(MainLayAcc, GfMenuPresetControlBuilder()
				.Alpha()
				.Out()
				.EndTerm());

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjBladeRelease::ListListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc ListLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			SelectIndex = 0;

			This->SortIndex = 0;

			uint32 SortId = GfMenuObjSort::GetSortId(GfMenuSortGroupId_Blade, This->SortIndex);

			GfMenuObjSort::SetSortLabelText(This->RootAcc[TXT_sort_label], SortId);

			This->BladeList->Sort(SortId, false);

			GfMenuObjCommonStatus::OpenBlade(GfMenuCommonStatusAlign_Right);

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();

			if (Event.Index != NO_INDEX)
			{
				This->BladeList->SetIndex(Event.Index);
				This->BladeObjList->SetIndex(Event.Index - This->BladeList->GetColumnSize() * This->BladeList->GetRowOffset());

				uint32 BladeId = This->BladeList->GetId(Event.Index);

				This->SelectBlade(BladeId);
				This->RefreshFavoriteAction(ListLayAcc, BladeId);

				if (Event.PrevIndex != NO_INDEX and Event.Index != Event.PrevIndex)
				{
					GfMenuObjUtil::PlaySeCursor();
				}
			}

			SelectIndex = Event.Index;

			break;
		}
		case ui::ObjEvent_InputAction::EventType:
		{
			const ui::ObjEvent_InputAction& Event = InEvent.As<ui::ObjEvent_InputAction>();

			if (Event.Action == ui::InputActionType_Confirm)
			{
				if (SelectIndex >= This->BladeList->GetSize())
				{
					GfMenuObjUtil::PlaySeCancel();

					break;
				}

				uint32 BladeId = GfMenuReference::GetBlade(0);

				if (GfDataBlade::IsActivateMercenaryTeam(BladeId))
				{
					GfMenuObjUtil::PlaySeCancel();

					break;
				}

				GfMenuObjMainMenu::SetCloseKeyEnable(false);
				GfMenuObjOperationInfo::Remove(ListLayAcc);

				This->Sequence.Call(&GfMenuObjBladeRelease::SeqSubMenuOpen);

				DisableFSInput();

				This->Cursor->SetDisp(false);
			}
			else if (Event.Action == ui::InputActionType_Cancel)
			{
				GfMenuObjCommonStatus::CloseBlade();

				ReturnFSLayer(This->RootAcc, GfMenuFullscreen::GetLayerIndex(This->LayerId));
				DisableFSInput();

				GfMenuObjOperationInfo::Remove(ListLayAcc);
				GfMenuObjUtil::PlaySeCancel();
			}
			else if (Event.Action == ui::InputActionType_Action4)
			{
				if (SelectIndex >= This->BladeList->GetSize())
				{
					GfMenuObjUtil::PlaySeCancel();

					break;
				}

				uint32 BladeId = GfMenuReference::GetBlade(0);

				if (not BladeId or not GfMenuObjUtil::IsValidBlade(BladeId))
				{
					GfMenuObjUtil::PlaySeCancel();

					break;
				}

				if (GfDataBlade::IsFavorite(BladeId))
				{
					GfMenuObjUtil::SetFavorite(BladeId, false);
					GfMenuObjUtil::PlaySeCancel();
				}
				else
				{
					GfMenuObjUtil::SetFavorite(BladeId, true);
					GfMenuObjUtil::PlaySeConfirm();
				}

				This->RefreshFavoriteAction(ListLayAcc, BladeId);
			}
			else if (Event.Action == ui::InputActionType_Select)
			{
				if (SelectIndex >= This->BladeList->GetSize())
				{
					GfMenuObjUtil::PlaySeCancel();

					break;
				}

				uint32 BladeId = GfMenuReference::GetBlade(0);

				if (GfMenuObjUtil::IsBladeReleasable(BladeId))
				{
					GfMenuObjMainMenu::SetCloseKeyEnable(false);
					GfMenuObjOperationInfo::Remove(ListLayAcc);

					This->Sequence.Clear();
					This->Sequence.Call(&GfMenuObjBladeRelease::SeqReleaseConfirm);

					DisableFSInput();

					This->Cursor->SetDisp(false);
				}
				else if (GfDataBlade::IsActivateDriver(BladeId))
				{
					GfMenuManager::OpenCommonWindow(GfMenuCommonWindowId_CannotReleaseEngagedBlade);
				}
				else if (GfDataBlade::IsReleaseLock(BladeId)
					or GfMenuObjUtil::IsLastBlade(BladeId)
					or GfDataBlade::GetRexDefaultCommonBladeId() == BladeId)
				{
					GfMenuManager::OpenCommonWindow(GfMenuCommonWindowId_CannotReleaseBlade);
				}
				else if (GfDataBlade::IsFavorite(BladeId))
				{
					GfMenuManager::OpenCommonWindow(GfMenuCommonWindowId_CannotReleaseFavoriteBlade);
				}
				else
				{
					GfMenuObjUtil::PlaySeCancel();
				}
			}
			else if (Event.Action == ui::InputActionType_Sort)
			{
				GfMenuObjSort::Open(ListLayAcc, This->RootAcc[TXT_sort_label], GfMenuSortGroupId_Blade, This->SortIndex);

				DisableInput(ListLayAcc);

				GfMenuObjOperationInfo::Remove(ListLayAcc);
			}
			else if (Event.Action == ui::InputActionType_ToggleStatus)
			{
				GfMenuObjCommonStatus::ToggleBlade();
				GfMenuObjOperationInfo::SetActionText(ListLayAcc, ui::InputActionType_ToggleStatus, GfMenuObjCommonStatus::IsOpenBlade() ? 0 : 1);
			}

			break;
		}
		case GfMenuObjEvent_BladeReleaseListOpen::EventType:
		{
			const GfMenuObjEvent_BladeReleaseListOpen& Event = InEvent.As<GfMenuObjEvent_BladeReleaseListOpen>();

			ResetInputSelect(ListLayAcc);

			SelectIndex = This->BladeList->GetIndex();

			SetupInputSelect(ListLayAcc, SelectIndex, mm::Math::AlignUp(This->BladeList->GetSize(), GRID_COLUMNS));
			SetInputPadLineSize(ListLayAcc, GRID_COLUMNS);
			EnableFSInput(FS_INPUT);

			GfMenuObjOperationInfo::Add(ListLayAcc);

			if (not Event.bEnd)
			{
				GfMenuObjOperationInfo::SetGuideText(GfMenuOperationGuideId_SelectBlade, GfMenuOperationInfoGuideType_MainMenu);
				GfMenuObjMainMenu::SetSubIndexText(GfMenuMainSubContentsId_ManageBlades);
			}

			GfMenuObjOperationInfo::SetActionText(ListLayAcc, ui::InputActionType_ToggleStatus, 0);

			This->Cursor->SetDisp(true);

			break;
		}
		case GfMenuObjEvent_Sort::EventType:
		{
			const GfMenuObjEvent_Sort& Event = InEvent.As<GfMenuObjEvent_Sort>();

			EnableInput(ListLayAcc);

			GfMenuObjOperationInfo::Add(ListLayAcc);

			if (Event.bConfirm)
			{
				This->SortIndex = Event.SortIndex;

				uint32 SortId = GfMenuObjSort::GetSortId(GfMenuSortGroupId_Blade, Event.SortIndex);

				This->SortBladeList(SortId);

				uint32 BladeId = This->BladeList->GetId(SelectIndex);

				This->SelectBlade(BladeId);
				This->RefreshFavoriteAction(ListLayAcc, BladeId);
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
