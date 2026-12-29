#include "GfMenuObjBladeCreate.h"

#include "GfBdat_ITM_BoosterList.h"
#include "GfBdat_ITM_CrystalList.h"
#include "GfBdat_MNU_BladeCreate.h"
#include "GfBdat_MNU_Msg_OperationGuide.h"
#include "GfBdat_MSG_menu_ideacollar_ms.h"
#include "GfBdat_MSG_menu_operation_guide.h"
#include "GfDataBlade.h"
#include "GfDataManager.h"
#include "GfDataMercenaries.h"
#include "GfGameManager.h"
#include "GfGameUtil.h"
#include "GfItemUtil.h"
#include "GfMenuAdapterManager.h"
#include "GfMenuBladeCreateCamera.h"
#include "GfMenuCharDataAdapter.h"
#include "GfMenuDriverList.h"
#include "GfMenuFade.h"
#include "GfMenuFullscreen.h"
#include "GfMenuItemAdapter.h"
#include "GfMenuItemList.h"
#include "GfMenuManager.h"
#include "GfMenuModelView.h"
#include "GfMenuObjBladeName.h"
#include "GfMenuObjBladeSet.h"
#include "GfMenuObjCommonStatus.h"
#include "GfMenuObjCommonText.h"
#include "GfMenuObjFade.h"
#include "GfMenuObjMainMenu.h"
#include "GfMenuObjOperationInfo.h"
#include "GfMenuObjUtil.h"
#include "GfMenuReference.h"
#include "GfMenuReferenceAdapter.h"
#include "GfMenuReferenceNumber.h"
#include "GfMenuSoundManager.h"
#include "GfObjAcc.h"
#include "GfPlayFactory.h"
#include "GfReqCommand.h"
#include "GfReqManager.h"
#include "GfSequentialPlaySignal.h"
#include "GfSmallComPartyChange.h"
#include "UIO_mnu055_blade_create.h"

#include "bdat/Sheet.h"

#include "fw/PadManager.h"
#include "fw/RenderParam.h"
#include "fw/SoundCommon.h"

#include "ui/ControlRadarGraph.h"
#include "ui/ObjAcc.h"
#include "ui/SelectObjList.h"
#include "ui/Str.h"

static constexpr uint32 FS_INPUT_DRIVER_SELECT = 0;
static constexpr uint32 FS_INPUT_CORE_CRYSTAL_SELECT = 1;
static constexpr uint32 FS_INPUT_BOOSTER_SELECT = 2;
static constexpr uint32 FS_INPUT_RESULT = 3;
static constexpr uint32 FS_INPUT_BOOSTER_NUM = 4;

void GfMenuObjBladeCreate::SetBladeCreateId(uint32 InBladeCreateId)
{
	RegisterFSLayerParam(GfMenuLayerId_BladeCreate, InBladeCreateId);
}

uint32 GfMenuObjBladeCreate::GetDriverCameraIndex(uint32 InDriverId)
{
	static constexpr uint32 DriverIds[] =
	{
		GfDriverId_Rex,
		GfDriverId_Nia,
		GfDriverId_Melef,
		GfDriverId_Sieg,
	};

	return mm::Algo::IndexOf(DriverIds, InDriverId);
}

GfMenuObjBladeCreate::GfMenuObjBladeCreate(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
	, Sequence(this)
{
	BoosterCountRef <<= GfMenuReferenceNumber::Create(MM_TAG_CALL());
	Camera <<= mm::New<GfMenuBladeCreateCamera>(MM_TAG_ALLOC(GfMem_Program));
}

GfMenuObjBladeCreate::~GfMenuObjBladeCreate()
{
}

void GfMenuObjBladeCreate::Initialize()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	MainLayAcc[TXT_guide].SetDisp(false);

	uint32 BladeCreateId;

	if (PopFSLayerParam(LayerId, BladeCreateId))
	{
		if (MNU_BladeCreate->IsValidRowId(BladeCreateId))
		{
			ForcedCoreCrystalItemId = MNU_BladeCreate_limited_item(BladeCreateId);
			bForcedSetBlade = MNU_BladeCreate_after_pt_in(BladeCreateId) == 1;
		}

		bForced = true;
	}

	Page = GfMenuBladeCreatePage_INVALID;
	PrevPage = GfMenuBladeCreatePage_INVALID;

	ui::ObjAcc DriverSelectLayAcc = RootAcc[LAY_dr_select];
	ui::ObjAcc CoreCrystalSelectLayAcc = RootAcc[LAY_core_select];
	ui::ObjAcc BoosterSelectLayAcc = RootAcc[LAY_bst_select];
	ui::ObjAcc ConfirmLayAcc = RootAcc[LAY_confirm];
	ui::ObjAcc CreationLayAcc = RootAcc[LAY_create];
	ui::ObjAcc ResultLayAcc = RootAcc[LAY_result];

	CreateListener<MainListener>(this, MainLayAcc);
	CreateListener<DriverSelectListener>(this, DriverSelectLayAcc);
	CreateListener<CoreCrystalSelectListener>(this, CoreCrystalSelectLayAcc);
	CreateListener<BoosterSelectListener>(this, BoosterSelectLayAcc);
	CreateListener<ConfirmListener>(this, ConfirmLayAcc);
	CreateListener<CreationListener>(this, CreationLayAcc);
	CreateListener<ResultListener>(this, ResultLayAcc);

	SetFSInputObj(FS_INPUT_DRIVER_SELECT, DriverSelectLayAcc);
	SetFSInputObj(FS_INPUT_CORE_CRYSTAL_SELECT, CoreCrystalSelectLayAcc);
	SetFSInputObj(FS_INPUT_BOOSTER_SELECT, BoosterSelectLayAcc);
	SetFSInputObj(FS_INPUT_RESULT, ResultLayAcc);

	ModelView = mm::New<GfMenuModelView>(MM_TAG_ALLOC(GfMem_Program), MainLayAcc[SCR_mdl_view], 1);
	DriverList <<= GfMenuDriverList::Create(MM_TAG_CALL());

	GfMenuDriverListPartyParams DriverListParams;

	DriverListParams.PageRowSize = 4;
	DriverListParams.Type = GfMenuDriverListPartyType_All;

	if (bForced)
	{
		DriverList->Initialize(GfMem_Program, DriverListParams);
		DriverList->AddContents(GfMenuDriverInfo(GfDriverId_Rex));

		GfMenuObjOperationInfo::Open();
	}
	else
	{
		DriverList->SetupFromParty(DriverListParams);

		static constexpr GfDriverId AllowedDriverIds[] =
		{
			GfDriverId_Rex,
			GfDriverId_Nia,
			GfDriverId_Sieg,
			GfDriverId_Melef,
		};

		for (uint32 i = 0; i < DriverList->GetSize(); ++i)
		{
			if (not mm::Algo::TryFind(AllowedDriverIds, (GfDriverId)DriverList->GetId(i)))
			{
				DriverList->RemoveContents(i);

				--i;
			}
		}

		if (not DriverList->IsEmpty())
		{
			DriverList->SetIndex(0);

			DriverCameraIndex = GetDriverCameraIndex(DriverList->GetSelectId()) * DRIVER_CAMERA_COUNT;
		}
	}

	CoreCrystalList <<= GfMenuItemList::Create(MM_TAG_CALL());
	BoosterList <<= GfMenuItemList::Create(MM_TAG_CALL());

	GfMenuCharDataAdapter::CreateFromReferenceDriver(DriverSelectLayAcc[TXT_dr_select_name], GfMenuCharDataAdapterMode_Text_Name, 0, false);

	CoreCrystalObjList <<= ui::SelectObjList::Create(MM_TAG_CALL(), GfMem_Program);
	CoreCrystalObjList->PickupObj(CoreCrystalSelectLayAcc, LAY_core_select_base$);

	ui::ControlCursorSelectParams CoreCrystalCursorParams;

	CoreCrystalCursorParams.Type = ui::ControlCursorSelectType_Center;
	CoreCrystalCursorParams.bDockAbsolute = true;

	CoreCrystalCursor <<= ui::ControlCursorSelect::Create(MM_TAG_CALL(), CoreCrystalSelectLayAcc[IMG_core_select_cursor], CoreCrystalCursorParams, CoreCrystalObjList);

	GfMenuAdapterManager::BeginAddAfterUpdate();

	for (uint32 i = 0; i < CoreCrystalObjList->GetSize(); ++i)
	{
		if (GfMenuItemAdapter* Adapter = GfMenuItemAdapter::CreateFromList(CoreCrystalSelectLayAcc[TXT_core_sel_item_name$(i)], GfMenuItemAdapterMode_Text_Name, CoreCrystalList, i, false))
		{
			Adapter->SetLinkDispObjHandle(CoreCrystalSelectLayAcc[LAY_core_sel_item$(i)]);
		}

		GfMenuItemAdapter::CreateFromList(CoreCrystalSelectLayAcc[TXT_core_sel_item_num$(i)], GfMenuItemAdapterMode_Num_Count, CoreCrystalList, i, true);
		GfMenuItemAdapter::CreateFromList(CoreCrystalSelectLayAcc[TXT_core_sel_item_max$(i)], GfMenuItemAdapterMode_Num_CountMax, CoreCrystalList, i, true);
		GfMenuItemAdapter::CreateFromList(CoreCrystalSelectLayAcc[IMG_core_sel_item_icon$(i)], GfMenuItemAdapterMode_Img_IconAll, CoreCrystalList, i, true);
	}

	GfMenuAdapterManager::EndAddAfterUpdate();

	GfMenuObjUtil::CreateScrollbarPlugin(MainLayAcc[IMG_core_sel_scroll_bar], CoreCrystalList, IMG_core_sel_scroll_base, true);

	BoosterObjList <<= ui::SelectObjList::Create(MM_TAG_CALL(), GfMem_Program);
	BoosterObjList->PickupObj(BoosterSelectLayAcc, LAY_bst_select_base$);

	ui::ControlCursorSelectParams BoosterCursorParams;

	BoosterCursorParams.Type = ui::ControlCursorSelectType_Center;
	BoosterCursorParams.bDockAbsolute = true;

	BoosterCursor <<= ui::ControlCursorSelect::Create(MM_TAG_CALL(), BoosterSelectLayAcc[IMG_bst_select_cursor], BoosterCursorParams, BoosterObjList);

	for (uint32 i = 0; i < BoosterObjList->GetSize(); ++i)
	{
		if (GfMenuItemAdapter* Adapter = GfMenuItemAdapter::CreateFromList(BoosterSelectLayAcc[TXT_bst_sel_item_name$(i)], GfMenuItemAdapterMode_Text_Name, BoosterList, i, false))
		{
			Adapter->SetLinkDispObjHandle(BoosterSelectLayAcc[LAY_bst_sel_item$(i)]);
		}

		GfMenuItemAdapter::CreateFromList(BoosterSelectLayAcc[TXT_bst_sel_item_num$(i)], GfMenuItemAdapterMode_Num_Count, BoosterList, i, true);
		GfMenuItemAdapter::CreateFromList(BoosterSelectLayAcc[TXT_bst_sel_item_max$(i)], GfMenuItemAdapterMode_Num_CountMax, BoosterList, i, true);
		GfMenuItemAdapter::CreateFromList(BoosterSelectLayAcc[IMG_bst_sel_item_icon$(i)], GfMenuItemAdapterMode_Img_IconAll, BoosterList, i, true);
	}

	GfMenuObjUtil::CreateScrollbarPlugin(MainLayAcc[IMG_bst_sel_scroll_bar], BoosterList, IMG_bst_sel_scroll_base, true);

	ui::ObjAcc BoosterNumLayAcc = BoosterSelectLayAcc[LAY_bst_select_dialog];

	GfMenuReferenceAdapter::Create(BoosterNumLayAcc[TXT_bst_select_dialog_num], BoosterCountRef, true);

	SetFSInputObj(FS_INPUT_BOOSTER_NUM, BoosterNumLayAcc);

	CreateListener<BoosterNumListener>(this, BoosterNumLayAcc);

	ui::ObjAcc IdeagramLayAcc = MainLayAcc[LAY_dr_idea];

	RadarGraphControl <<= ui::ControlRadarGraph::Create(IdeagramLayAcc[POL_dr_idea_graph]);

	for (uint32 i = 0; i < GfIdea_COUNT; ++i)
	{
		ui::ObjAcc IdeaLevelNumTxtAcc = IdeagramLayAcc[TXT_dr_idea_lv_num$(i)];

		if (GfMenuCharDataAdapter* Adapter = GfMenuCharDataAdapter::CreateFromReferenceDriver(IdeaLevelNumTxtAcc, GfMenuCharDataAdapterMode_Num_DriverIdeaLevel, 0, true))
		{
			Adapter->SetVirtual(true);
			Adapter->SetIndex(i);
		}

		RadarGraphControl->SetNumberPlugin(i, IdeaLevelNumTxtAcc);

		IdeagramLayAcc[TXT_dr_idea_lv_category$(i)].SetText(ui::Str(menu_ideacollar_ms, i + 1));
	}

	CreateListener<IdeagramListener>(this, IdeagramLayAcc);

	GfMenuCharDataAdapter::CreateFromReferenceBlade(ResultLayAcc[IMG_result_bl_img], GfMenuCharDataAdapterMode_Img_BladeBustup, 0, false);

	DisableFSInput();

	Sequence.Clear();
	Sequence.Wait(2);
	Sequence.Call(&GfMenuObjBladeCreate::SeqStart);
	Sequence.Call(&GfMenuObjBladeCreate::SeqWaitLoading);
	Sequence.Call(&GfMenuObjBladeCreate::SeqCreateDriverObj);
	Sequence.Call(&GfMenuObjBladeCreate::SeqWaitLoading);
	Sequence.Call(&GfMenuObjBladeCreate::SeqSetupDriverObj);
	Sequence.Call(&GfMenuObjBladeCreate::SeqEnd);

	ConfirmCallContext <<= GfMenuCallContext::Create(MM_TAG_CALL());

	bSkipBoosterSelect = false;
	bSkipAwakening = false;

	GfMenuObj::Initialize();

	if (not bForced)
	{
		GfMenuObjMainMenu::SetCloseKeyEnable(false);
	}
}

void GfMenuObjBladeCreate::Finalize()
{
	mm::SafeDelete(GfMem_Program, ModelView);

	GfMenuObj::Finalize();
}

void GfMenuObjBladeCreate::Update()
{
	Sequence.Update();

	if (ModelView)
	{
		ModelView->Update();
	}
}

ui::ObjHandle GfMenuObjBladeCreate::GetPageObject(ui::ObjHandle InObjHandle, GfMenuBladeCreatePage InPage, bool bInSibling)
{
	static constexpr ui::Name PageLayNames[] =
	{
		LAY_dr_select,
		LAY_core_select,
		LAY_bst_select,
		LAY_confirm,
		LAY_create,
		LAY_result,
	};

	if (InObjHandle and InPage < GfMenuBladeCreatePage_COUNT)
	{
		ui::ObjAcc ObjAcc(InObjHandle);

		if (bInSibling)
		{
			return ObjAcc.SearchSibling(PageLayNames[InPage]);
		}
		else
		{
			return ObjAcc[PageLayNames[InPage]];
		}
	}

	return ui::ObjHandle();
}

void GfMenuObjBladeCreate::ChangePage(ui::ObjHandle InObjHandle, GfMenuBladeCreatePage InNextPage, bool bInSibling, bool bInPopCamera)
{
	ui::ObjAcc PageLayAcc(GetPageObject(InObjHandle, Page, bInSibling));
	ui::ObjAcc NextPageLayAcc(GetPageObject(InObjHandle, InNextPage, bInSibling));

	if (NextPageLayAcc)
	{
		SendEvent(PageLayAcc, GfMenuObjEvent_Close());
		SendEvent(NextPageLayAcc, GfMenuObjEvent_Open());

		PrevPage = Page;
		Page = InNextPage;

		DisableFSInput();

		if (bInPopCamera)
		{
			ModelView->PopCamera(0.5f);
		}

		if (InNextPage != GfMenuBladeCreatePage_DriverSelect)
		{
			ModelView->PushCamera(DriverCameraIndex + mm::Math::Clamp<uint32>(InNextPage, 0, DRIVER_CAMERA_COUNT - 1), 0.5f);
		}
		else
		{
			ModelView->ResetCamera(CameraIndex, 0.0f);
		}
	}
}

void GfMenuObjBladeCreate::NextPage(ui::ObjHandle InObjHandle, bool bInSibling)
{
	GfMenuBladeCreatePage NextPage;

	switch (Page)
	{
		case GfMenuBladeCreatePage_DriverSelect:
		{
			NextPage = GfMenuBladeCreatePage_CoreCrystalSelect;

			break;
		};
		case GfMenuBladeCreatePage_CoreCrystalSelect:
		{
			if (bSkipBoosterSelect)
			{
				NextPage = GfMenuBladeCreatePage_Confirm;
			}
			else
			{
				NextPage = GfMenuBladeCreatePage_BoosterSelect;
			}

			break;
		};
		case GfMenuBladeCreatePage_BoosterSelect:
		{
			NextPage = GfMenuBladeCreatePage_Confirm;

			break;
		};
		case GfMenuBladeCreatePage_Confirm:
		{
			NextPage = GfMenuBladeCreatePage_Create;

			break;
		};
		case GfMenuBladeCreatePage_Create:
		{
			NextPage = GfMenuBladeCreatePage_Result;

			break;
		};
		case GfMenuBladeCreatePage_Result:
		case GfMenuBladeCreatePage_INVALID:
		{
			NextPage = GfMenuBladeCreatePage_DriverSelect;

			break;
		};
		default:
		{
			return;
		}
	}

	ChangePage(InObjHandle, NextPage, bInSibling, false);
}

void GfMenuObjBladeCreate::ReturnPage(ui::ObjHandle InObjHandle)
{
	GfMenuBladeCreatePage PrevPage;

	switch (Page)
	{
		case GfMenuBladeCreatePage_CoreCrystalSelect:
		{
			PrevPage = GfMenuBladeCreatePage_DriverSelect;

			break;
		};
		case GfMenuBladeCreatePage_BoosterSelect:
		{
			PrevPage = GfMenuBladeCreatePage_CoreCrystalSelect;

			break;
		};
		case GfMenuBladeCreatePage_Confirm:
		{
			if (bSkipBoosterSelect)
			{
				PrevPage = GfMenuBladeCreatePage_CoreCrystalSelect;
			}
			else
			{
				PrevPage = GfMenuBladeCreatePage_BoosterSelect;
			}

			break;
		};
		case GfMenuBladeCreatePage_Create:
		{
			PrevPage = GfMenuBladeCreatePage_Confirm;

			break;
		};
		default:
		{
			return;
		}
	}

	ChangePage(InObjHandle, PrevPage, true, true);
}

void GfMenuObjBladeCreate::SetGuideDisp(bool bInEnable)
{
	RootAcc[LAY_guide].SetDisp(bInEnable);
}

void GfMenuObjBladeCreate::SetGuideText(uint16 InGuideId)
{
	ui::ObjAcc GuideTxtAcc = RootAcc[TXT_guide];
	uint32 TextId = MNU_Msg_OperationGuide_name(InGuideId);

	GuideTxtAcc.SetText(ui::Str(menu_operation_guide, TextId));
	GuideTxtAcc.SetDisp(true);

	StartControl(GuideTxtAcc, GfMenuControlBuilder()
		.Duration(0.2f)
		.Motion("cmn_fade_motion_lr", "fade_in_l")
		.StartDefault());
}

void GfMenuObjBladeCreate::RefreshCoreCrystalList()
{
	if (not CoreCrystalList or not CoreCrystalObjList)
	{
		return;
	}

	for (uint32 i = 0; i < CoreCrystalList->GetSize(); ++i)
	{
		if (uint32 CoreCrystalItemId = CoreCrystalList->GetId(i))
		{
			ui::ObjAcc NameTxtAcc = RootAcc[TXT_core_sel_item_name$(i)];
			ui::ObjAcc ItemNumTxtAcc = RootAcc[TXT_core_sel_item_num$(i)];
			ui::ObjAcc ItemMaxTxtAcc = RootAcc[TXT_core_sel_item_max$(i)];
			ui::ObjAcc ItemSlashTxtAcc = RootAcc[TXT_core_sel_item_slash$(i)];

			if (GetInvalidCoreCrystalCommonWindowId(CoreCrystalItemId) == GfMenuCommonWindowId_None)
			{
				NameTxtAcc.LoadDefaultColor();
				NameTxtAcc.SetBorderWeight(-0.5f);
				ItemNumTxtAcc.SetBorderWeight(-0.5f);
				ItemMaxTxtAcc.SetBorderWeight(-0.5f);
				ItemSlashTxtAcc.SetBorderWeight(-0.5f);
			}
			else
			{
				NameTxtAcc.SetColor("txt_disable");
				NameTxtAcc.SetBorderWeight(1.0f);
				ItemNumTxtAcc.SetBorderWeight(1.0f);
				ItemMaxTxtAcc.SetBorderWeight(1.0f);
				ItemSlashTxtAcc.SetBorderWeight(1.0f);
			}
		}
	}

	if (ModelView->CheckObj(GfObjType_UI, ModelView->GetMapObjId(1)) and ModelView->CheckObj(GfObjType_UI, ModelView->GetMapObjId(2)))
	{
		GfMenuModelViewControlParams ControlParams1(ModelView->FindMapObj(1), 0.1f, false);
		GfMenuModelViewControlParams ControlParams2(ModelView->FindMapObj(2), 0.1f, false);

		if (GetInvalidCoreCrystalCommonWindowId(CoreCrystalList->GetSelectId()) == GfMenuCommonWindowId_None)
		{
			ControlParams1.SetMoveAlpha(1.0f);
			ControlParams2.SetMoveAlpha(0.0f);
		}
		else
		{
			ControlParams1.SetMoveAlpha(0.0f);
			ControlParams2.SetMoveAlpha(1.0f);
		}

		ModelView->StartObjControl(ControlParams1);
		ModelView->StartObjControl(ControlParams2);
	}
}

void GfMenuObjBladeCreate::UpdateIdea(bool bInCommit)
{
	for (uint32 i = 0; i < GfIdea_COUNT; ++i)
	{
		GfMenuReference::SetDriverVirtualIdeaLevelAdd(i, 0);
	}

	uint32 IdeaLevels[GfIdea_COUNT] = {};

	if (Page >= GfMenuBladeCreatePage_BoosterSelect)
	{
		if (BoosterCountRef->GetValue() > 0)
		{
			GfIdea Idea = GetIdea();

			IdeaLevels[Idea] = BoosterCountRef->GetValue();

			if (bInCommit)
			{
				CreateBoosterIndex = BoosterList->GetIndex();
				CreateBoosterCount = BoosterCountRef->GetValue();
			}
		}
	}

	for (uint32 i = 0; i < GfIdea_COUNT; ++i)
	{
		GfMenuReference::SetDriverVirtualIdeaLevelAdd(i, IdeaLevels[i]);
	}
}

GfIdea GfMenuObjBladeCreate::GetIdea()
{
	uint32 BoosterItemId = BoosterList->GetSelectId();

	return (GfIdea)(BoosterItemId - ITM_BoosterList->GetFirstRowId());
}

void GfMenuObjBladeCreate::StopAllSounds()
{
	if (DriverSeHandle)
	{
		GfMenuObjUtil::StopSe(DriverSeHandle, 0.0f);
	}

	if (CoreCrystalSeHandle)
	{
		GfMenuObjUtil::StopSe(CoreCrystalSeHandle, 0.0f);
	}

	if (CreateSeHandle)
	{
		GfMenuObjUtil::StopSe(CreateSeHandle, 0.0f);
	}
}

GfMenuCommonWindowId GfMenuObjBladeCreate::GetInvalidCoreCrystalCommonWindowId(uint32 InCoreCrystalItemId)
{
	if (InCoreCrystalItemId == GfCoreCrystalItemId_Wadatsumi and DriverList->GetSelectId() != GfDriverId_Melef)
	{
		return GfMenuCommonWindowId_BladeCreateMelefOnly;
	}

	if (not GfItemUtil::IsValidCrystal(InCoreCrystalItemId))
	{
		return GfMenuCommonWindowId_BladeCreateInvalidCrystal;
	}

	return GfMenuCommonWindowId_None;
}

bool GfMenuObjBladeCreate::SeqStart()
{
	if (fw::RenderParam::IsSeamMapRead())
	{
		return false;
	}

	bSetBladePrompt = false;

	GfMenuSoundManager::FadeOutFieldBgm(0.5f);

	return true;
}

bool GfMenuObjBladeCreate::SeqWaitLoading()
{
	return not ModelView->IsLoading();
}

bool GfMenuObjBladeCreate::SeqCreateDriverObj()
{
	DriverCameraAngleStep = mm::Math::DegToRad(360.0f / DriverList->GetSize());

	fw::Transform DriverTransform = fw::Transform::Identity;

	for (uint32 i = 0; i < DriverList->GetSize(); ++i)
	{
		uint32 DriverId = DriverList->GetId(i);

		if (DriverList->GetSize() > 1)
		{
			float Yaw = DriverCameraAngleStep * i;
			mm::Quat Rotation = mm::Quat::Yaw(Yaw);

			DriverTransform.Position = mm::Quat::Rotate(Rotation, mm::Vec3::UnitZ);
			DriverTransform.Rotation = Rotation;

			uint32 DriverCameraIndex = GetDriverCameraIndex(DriverId) * DRIVER_CAMERA_COUNT;

			for (uint32 j = 0; j < DRIVER_CAMERA_COUNT; ++j)
			{
				mm::Vec3 CameraPosition;
				float CameraYaw;

				if (j)
				{
					CameraPosition = ModelView->GetCameraPos(DriverCameraIndex + j);
					CameraYaw = ModelView->GetCameraRot(DriverCameraIndex + j).Y;
				}
				else
				{
					CameraPosition = ModelView->GetCameraPos(0);
					CameraYaw = ModelView->GetCameraRot(0).Y;
				}

				CameraPosition = mm::Quat::Rotate(Rotation, CameraPosition + mm::Vec3::UnitZ);
				CameraYaw += Yaw;

				ModelView->SetCameraPos(DriverCameraIndex + j, CameraPosition);
				ModelView->SetCameraYaw(DriverCameraIndex + j, CameraYaw);
			}
		}

		ModelView->AddDriver(DriverId, DriverTransform);
	}

	uint32 DriverCameraIndex = GetDriverCameraIndex(DriverList->GetId(0)) * DRIVER_CAMERA_COUNT;
	mm::Vec3 CameraPos = ModelView->GetCameraPos(DriverCameraIndex);
	mm::Vec3 CameraRot = ModelView->GetCameraRot(DriverCameraIndex);

	if (DriverList->GetSize() == 2)
	{
		Camera->SetYawOffset(mm::Math::DegToRad(-8.0f));
		Camera->SetDefault(CameraPos + mm::Vec3(0.1f, 0.0f, 0.0f), CameraRot);
	}
	else
	{
		Camera->SetDefault(CameraPos, CameraRot);
	}

	CameraIndex = ModelView->AddCamera(Camera);

	ModelView->PushCamera(CameraIndex, 0.0f);

	RootAcc[LAY_dr_select_arrow].SetDisp(DriverList->GetSize() > 1);

	return true;
}

bool GfMenuObjBladeCreate::SeqSetupDriverObj()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	StartControl(MainLayAcc, GfMenuControlBuilder()
		.Duration(0.25f)
		.FadeIn());

	ChangePage(RootAcc, GfMenuBladeCreatePage_DriverSelect, false, false);

	ModelView->PlayEffect(8, "bc_30_000", GfObjHandle());

	DriverSeHandle = GfMenuObjUtil::PlaySe("se_fld_allmap_701");

	return true;
}

bool GfMenuObjBladeCreate::SeqEnd()
{
	EnableFSInput(Page);

	return true;
}

bool GfMenuObjBladeCreate::SeqSetupCoreCrystal()
{
	uint32 DriverId = DriverList->GetSelectId();
	GfObjHandle DriverObjHandle = ModelView->FindObj(GfObjType_Driver, DriverId);
	GfObjHandle MapObj1Handle = ModelView->FindMapObj(1);
	GfObjHandle MapObj2Handle = ModelView->FindMapObj(2);

	ModelView->AttachObj(MapObj1Handle, DriverObjHandle, "EX_wp_R");
	ModelView->AttachObj(MapObj2Handle, DriverObjHandle, "EX_wp_R");

	ModelView->SetObjScale(MapObj1Handle, mm::Vec3(0.7f));
	ModelView->SetObjScale(MapObj2Handle, mm::Vec3(0.7f));
	ModelView->SetObjDisp(MapObj2Handle, false);

	CoreCrystalSeHandle = GfMenuObjUtil::PlaySe("se_fld_allmap_706");

	RefreshCoreCrystalList();

	return true;
}

bool GfMenuObjBladeCreate::SeqSave()
{
	SaveReqHandle = GfReqCommand::ReqSave();

	GfMenuObjFade::DispSaving(true, 0);

	return true;
}

bool GfMenuObjBladeCreate::SeqSaveWait()
{
	if (GfReqManager::IsValid(SaveReqHandle))
	{
		return false;
	}

	GfMenuObjFade::DispSaving(false, 0);

	SaveReqHandle = GfReqHandle();

	return true;
}

bool GfMenuObjBladeCreate::SeqCreateSkip()
{
	if (GfMenuManager::IsFading())
	{
		return false;
	}

	uint32 DriverId = DriverList->GetSelectId();
	GfObjHandle DriverObjHandle = ModelView->FindObj(GfObjType_Driver, DriverId);

	ModelView->SendObjCommand(DriverObjHandle, "C_idle");

	for (uint32 i = 0; i < DriverList->GetSize(); ++i)
	{
		uint32 IterDriverId = DriverList->GetId(i);
		GfObjHandle IterObjHandle = ModelView->FindObj(GfObjType_Driver, IterDriverId);
		GfObjAcc IterObjAcc(IterObjHandle);

		IterObjAcc.SetDisp(GfObjDispFlag_Menu, false);
	}

	ModelView->DeleteObj(GfObjType_UI, ModelView->GetMapObjId(1));
	ModelView->DeleteObj(GfObjType_UI, ModelView->GetMapObjId(2));

	if (CoreCrystalSeHandle)
	{
		GfMenuObjUtil::StopSe(CoreCrystalSeHandle, 0.0f);

		CoreCrystalSeHandle = fw::SoundHandle();
	}

	GfMenuFade::SetFade(2, 30, mm::Col4::Transparent);

	BladeControlIds.Clear();

	Sequence.Call(&GfMenuObjBladeCreate::SeqCreateSkipToResult);

	return true;
}

bool GfMenuObjBladeCreate::SeqCreateSkipToResult()
{
	if (GfMenuManager::IsFading())
	{
		return false;
	}

	NextPage(RootAcc, false);

	return true;
}

bool GfMenuObjBladeCreate::SeqCreateStart()
{
	uint32 DriverId = DriverList->GetSelectId();
	GfObjHandle DriverObjHandle = ModelView->FindObj(GfObjType_Driver, DriverId);
	GfObjHandle CoreCrystalObjHandle = ModelView->FindMapObj(1);

	ModelView->PlayEffect(6, "bc_20_030", CoreCrystalObjHandle);
	ModelView->PlayEffectCaster(0, "bc_20_000", DriverObjHandle);

	Sequence.Call(&GfMenuObjBladeCreate::SeqCreateSetup);

	for (uint32 i = 0; i < DriverList->GetSize(); ++i)
	{
		uint32 IterDriverId = DriverList->GetId(i);

		if (IterDriverId != DriverId)
		{
			GfObjHandle IterObjHandle = ModelView->FindObj(GfObjType_Driver, IterDriverId);
			GfObjAcc IterObjAcc(IterObjHandle);

			IterObjAcc.SetDisp(GfObjDispFlag_Menu, false);
		}
	}

	const char* CameraMotionName = nullptr;

	switch (DriverId)
	{
		case GfDriverId_Rex:
			CameraMotionName = "mnu_blade_create_rex_01";
			break;
		case GfDriverId_Nia:
			CameraMotionName = "mnu_blade_create_nia_01";
			break;
		case GfDriverId_Sieg:
			CameraMotionName = "mnu_blade_create_sieg_01";
			break;
		case GfDriverId_Melef:
			CameraMotionName = "mnu_blade_create_melef_01";
			break;
	}

	if (CameraMotionName)
	{
		const fw::Transform& DriverTransform = GfMenuModelView::GetTransform(DriverObjHandle);

		ModelView->PlayCameraMotion(CameraMotionName, DriverTransform.Position, mm::Quat::ToRollPitchYaw(DriverTransform.Rotation).Y);
	}

	return true;
}

bool GfMenuObjBladeCreate::SeqCreateSetup()
{
	Sequence.Call(&GfMenuObjBladeCreate::SeqCreateStartDriver);
	Sequence.Wait(120);
	Sequence.Call(&GfMenuObjBladeCreate::SeqCreateStartSe);
	Sequence.Call(&GfMenuObjBladeCreate::SeqCreateWaitDriver);
	Sequence.Call(&GfMenuObjBladeCreate::SeqCreateWaitFade);
	Sequence.Call(&GfMenuObjBladeCreate::SeqCreateBuildBlade);

	BladeControlEffectIndex = 0;

	return true;
}

bool GfMenuObjBladeCreate::SeqCreateStartDriver()
{
	uint32 DriverId = DriverList->GetSelectId();
	GfObjHandle DriverObjHandle = ModelView->FindObj(GfObjType_Driver, DriverId);

	ModelView->SendObjCommand(DriverObjHandle, "C_hold_00");

	GfMenuObjUtil::PlaySe("se_fld_allmap_711");

	return true;
}

bool GfMenuObjBladeCreate::SeqCreateStartSe()
{
	if (CoreCrystalSeHandle)
	{
		GfMenuObjUtil::StopSe(CoreCrystalSeHandle, 0.0f);

		CoreCrystalSeHandle = fw::SoundHandle();
	}

	CreateSeHandle = GfMenuObjUtil::PlaySe("se_fld_allmap_715");

	return true;
}

bool GfMenuObjBladeCreate::SeqCreateWaitDriver()
{
	uint32 DriverId = DriverList->GetSelectId();
	GfObjHandle DriverObjHandle = ModelView->FindObj(GfObjType_Driver, DriverId);

	if (not mm::String::Equals(ModelView->GetObjAnimState(DriverObjHandle), "S_hold_01"))
	{
		return false;
	}

	GfMenuFade::SetFade(2, 30, mm::Col4::Transparent);

	return true;
}

bool GfMenuObjBladeCreate::SeqCreateWaitFade()
{
	if (GfMenuManager::IsFading())
	{
		return false;
	}

	return true;
}

bool GfMenuObjBladeCreate::SeqCreateBuildBlade()
{
	fw::Transform BladeTransform = fw::Transform::Identity;
	uint32 BladeId = BladeControlIds[0];
	uint32 DriverId = DriverList->GetSelectId();
	GfObjHandle DriverObjHandle = ModelView->FindObj(GfObjType_Driver, DriverId);

	BladeTransform.Rotation = GfMenuModelView::GetTransform(DriverObjHandle).Rotation;

	if (DriverList->GetSize() != 1)
	{
		BladeTransform.Position.Z = 1.0f;
	}

	mm::Vec3 DriverOffset;

	if (GfMenuModelView::GetEffectPoint(DriverObjHandle, "EFP_SYS_050", DriverOffset))
	{
		BladeTransform.Position += DriverOffset;
	}

	BladeTransform.Position = mm::Quat::Rotate(BladeTransform.Rotation, BladeTransform.Position);

	ModelView->AddBlade(BladeId, BladeTransform);

	Sequence.Call(&GfMenuObjBladeCreate::SeqWaitLoading);
	Sequence.Call(&GfMenuObjBladeCreate::SeqCreateControlBlade1);

	return true;
}

bool GfMenuObjBladeCreate::SeqCreateControlBlade1(uint32& InOutState)
{
	uint32 BladeId = BladeControlIds[0];
	GfObjHandle BladeObjHandle = ModelView->FindObj(GfObjType_Blade, BladeId);

	if (InOutState == 0)
	{
		ModelView->SetObjVanishRatio(BladeObjHandle, 1.0f);
		ModelView->SetObjVanishParams(BladeObjHandle, GfVolumeFadeId_BladeCreate);

		GfMenuModelViewControlParams ControlParams(BladeObjHandle, 0.3f, false);

		ControlParams.SetAddPosY(0.2f);

		if (BladeControlIds.GetSize() == 1)
		{
			ControlParams.SetMoveVanish(0.5f);
		}
		else
		{
			ControlParams.SetMoveVanish(0.7f);
		}

		ModelView->StartObjControl(ControlParams);

		uint32 DriverId = DriverList->GetSelectId();
		GfObjHandle DriverObjHandle = ModelView->FindObj(GfObjType_Driver, DriverId);

		if (BladeControlEffectIndex != 0 and BladeControlIds.GetSize() < 2)
		{
			ModelView->PlayEffectCaster(5, "bc_20_020", DriverObjHandle);
			ModelView->PlayEffectCaster(7, "bc_20_040", BladeObjHandle);
		}
		else
		{
			BladeControlEffectIndex++;

			ModelView->PlayEffectCaster(BladeControlEffectIndex, "bc_20_010", DriverObjHandle);
		}

		GfMenuObjUtil::PlayVibration(fw::PadVibration_DAMPED_2);
		GfMenuObjUtil::PlaySe("se_fld_allmap_712");

		InOutState++;

		return false;
	}

	if (ModelView->IsObjControlBusy(BladeObjHandle))
	{
		return false;
	}

	Sequence.Call(&GfMenuObjBladeCreate::SeqCreateControlBlade2);

	return true;
}

bool GfMenuObjBladeCreate::SeqCreateControlBlade2(uint32& InOutState)
{
	uint32 BladeId = BladeControlIds[0];
	GfObjHandle BladeObjHandle = ModelView->FindObj(GfObjType_Blade, BladeId);

	if (InOutState == 0)
	{
		GfMenuModelViewControlParams ControlParams(BladeObjHandle, 0.4f, false);

		ControlParams.SetAddPosY(0.2f);

		ModelView->StartObjControl(ControlParams);

		InOutState++;

		return false;
	}

	if (ModelView->IsObjControlBusy(BladeObjHandle))
	{
		return false;
	}

	Sequence.Call(&GfMenuObjBladeCreate::SeqCreateControlBlade3);

	return true;
}

bool GfMenuObjBladeCreate::SeqCreateControlBlade3(uint32& InOutState)
{
	uint32 BladeId = BladeControlIds[0];
	GfObjHandle BladeObjHandle = ModelView->FindObj(GfObjType_Blade, BladeId);

	if (InOutState == 0)
	{
		GfMenuModelViewControlParams ControlParams(BladeObjHandle, 0.3f, false);

		if (BladeControlIds.GetSize() == 1)
		{
			ControlParams.SetAddPosY(-0.5f);
			ControlParams.SetMoveScaleX(0.001f);
			ControlParams.SetMoveScaleZ(0.001f);
		}
		else
		{
			ControlParams.SetAddPosY(0.2f);
			ControlParams.SetMoveVanish(1.0f);

			GfMenuObjUtil::PlaySe("se_fld_allmap_713");
		}

		ModelView->StartObjControl(ControlParams);

		InOutState++;

		return false;
	}

	if (ModelView->IsObjControlBusy(BladeObjHandle))
	{
		return false;
	}

	ModelView->DeleteObj(GfObjType_Blade, BladeId);

	BladeControlIds.RemoveAt(0);

	if (BladeControlIds.IsEmpty())
	{
		GfMenuFade::SetFade(2, 60, mm::Col4::White);
		GfMenuObjUtil::PlaySe("se_fld_allmap_714");

		Sequence.Call(&GfMenuObjBladeCreate::SeqCreateWaitFade);
		Sequence.Call(&GfMenuObjBladeCreate::SeqCreatePlayJingle);
		Sequence.Wait(30);
		Sequence.Call(&GfMenuObjBladeCreate::SeqCreatePlayBgmAfter);
		Sequence.Call(&GfMenuObjBladeCreate::SeqCreateStartEvent);
	}
	else
	{
		Sequence.Call(&GfMenuObjBladeCreate::SeqCreateBuildBlade);
	}

	return true;
}

bool GfMenuObjBladeCreate::SeqCreatePlayJingle()
{
	GfMenuObjUtil::StopBgm(BgmHandle, 1.0f);

	BgmHandle = fw::SoundHandle();

	return true;
}

bool GfMenuObjBladeCreate::SeqCreatePlayBgmAfter()
{
	return true;
}

bool GfMenuObjBladeCreate::SeqCreateStartEvent()
{
	for (uint32 i = 0; i < DriverList->GetSize(); ++i)
	{
		uint32 IterDriverId = DriverList->GetId(i);
		GfObjHandle IterObjHandle = ModelView->FindObj(GfObjType_Driver, IterDriverId);
		GfObjAcc IterObjAcc(IterObjHandle);

		IterObjAcc.SetDisp(GfObjDispFlag_Menu, false);
	}

	uint32 EventId = GfDataBlade::GetCreateEventId(CreatedBladeId);

	CreateEventSignal = mm::New<GfSequentialPlaySignal>(MM_TAG_ALLOC(GfMem_Program));

	GfPlayFactory::CreateBladeEvent(EventId, 1, CreatedBladeId, CreateEventSignal);

	Sequence.Call(&GfMenuObjBladeCreate::SeqCreateWaitEvent);

	ModelView->DeleteObj(GfObjType_UI, ModelView->GetMapObjId(1));
	ModelView->DeleteObj(GfObjType_UI, ModelView->GetMapObjId(2));
	ModelView->StopEffect(6);
	ModelView->StopEffect(7);
	ModelView->StopEffect(0);
	ModelView->StopEffect(BladeControlEffectIndex + 1);

	if (CreateSeHandle)
	{
		GfMenuObjUtil::StopSe(CreateSeHandle, 0.0f);

		CreateSeHandle = fw::SoundHandle();
	}

	return true;
}

bool GfMenuObjBladeCreate::SeqCreateWaitEvent()
{
	if (CreateEventSignal->IsSignaled())
	{
		return false;
	}

	mm::SafeDelete(GfMem_Program, CreateEventSignal);

	GfMenuObjBladeName::Close();

	NextPage(RootAcc, false);

	return true;
}

bool GfMenuObjBladeCreate::SeqResultStart()
{
	bSetBladePrompt = false;

	Sequence.Call(&GfMenuObjBladeCreate::SeqResultConfirm);

	return true;
}

bool GfMenuObjBladeCreate::SeqResultConfirm()
{
	if (not bSetBladePrompt)
	{
		if (bForced and bForcedSetBlade)
		{
			GfSmallComPartyChange::AddBlade(CreatedBladeId, DriverList->GetSelectId(), 1);
			GfMenuObjMainMenu::SetCloseKeyEnable(true);
			GfMenuObjOperationInfo::Close();

			ReturnFSLayer(RootAcc, GfMenuFullscreen::GetLayerIndex(LayerId));

			return true;
		}

		GfMenuManager::OpenCommonWindow(GfMenuCommonWindowId_SetBlade);

		bSetBladePrompt = true;
	}

	if (GfMenuManager::IsOpenCommonWindow())
	{
		return false;
	}

	if (GfMenuManager::GetCommonWindowResult())
	{
		if (bForced)
		{
			GfMenuObjMainMenu::SetCloseKeyEnable(true);
			GfMenuObjOperationInfo::Close();

			ReturnFSLayer(RootAcc, GfMenuFullscreen::GetLayerIndex(LayerId));
		}
		else
		{
			Sequence.Call(&GfMenuObjBladeCreate::SeqResultEnd);
		}

		bSetBladePrompt = false;

		return true;
	}
	else
	{
		if (bForced and ForcedCoreCrystalItemId)
		{
			GfMenuObjBladeSet::SetCloseToFSClose();
		}
		else
		{
			GfMenuObjBladeSet::SetCloseToReturn();
		}

		if (bForced)
		{
			GfMenuObjMainMenu::SetCloseKeyEnable(true);
		}

		ChangeFSLayer(RootAcc, GfMenuFullscreen::GetLayerIndex(LayerId), GetFSMenuLayerId(GfFSMenuId_EngageBlades), true);
	}

	return true;
}

bool GfMenuObjBladeCreate::SeqResultEnd()
{
	ModelView->DeleteObj(GfObjType_Blade, CreatedBladeId);
	ModelView->StopCameraMotion();

	if (bSkipAwakening)
	{
		ModelView->PopCamera(0.5f);
	}

	NextPage(RootAcc, false);

	for (uint32 i = 0; i < DriverList->GetSize(); ++i)
	{
		uint32 IterDriverId = DriverList->GetId(i);
		GfObjHandle IterObjHandle = ModelView->FindObj(GfObjType_Driver, IterDriverId);
		GfObjAcc IterObjAcc(IterObjHandle);

		IterObjAcc.SetDisp(GfObjDispFlag_Menu, true);
	}

	return true;
}

void GfMenuObjBladeCreate::MainListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MainLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			GfMenuObjOperationInfo::SetGuideDisp(false);

			MainLayAcc.SetDisp(false);

			break;
		}
		case ui::ObjEvent_Terminate::EventType:
		{
			StartControl(MainLayAcc, GfMenuControlBuilder()
				.Duration(0.5f)
				.FadeOut()
				.EndTerm());

			GfMenuObjOperationInfo::SetGuideDisp(true);
			GfMenuObjMainMenu::DispCloseButton();

			GfMenuSoundManager::FadeFieldBgm(1.0f, 0.5f);
			GfMenuObjUtil::StopBgm(This->BgmHandle, 1.0f);

			This->BgmHandle = fw::SoundHandle();

			This->StopAllSounds();

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjBladeCreate::DriverSelectListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc DriverSelectLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			DriverSelectLayAcc.SetDisp(false);

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				EnableFSInput(FS_INPUT_DRIVER_SELECT);

				GfMenuObjOperationInfo::Add(DriverSelectLayAcc);

				if (This->bForced)
				{
					SetInputActionEnable(DriverSelectLayAcc, ui::InputActionType_Cancel, false);
				}

				SetupInputSelect(DriverSelectLayAcc, This->DriverList);
			}

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();

			This->DriverList->SetIndex(Event.Index);

			uint32 DriverId = This->DriverList->GetSelectId();

			GfMenuReference::SetDriver(0, DriverId);

			if (Event.Index != NO_INDEX and Event.PrevIndex != NO_INDEX)
			{
				This->DriverCameraIndex = GetDriverCameraIndex(DriverId) * DRIVER_CAMERA_COUNT;

				if (Event.Index != Event.PrevIndex)
				{
					This->Camera->SetYaw(This->DriverCameraAngleStep * Event.Index, Event.bForward, 0.25f);

					GfMenuObjUtil::PlaySeTab();
				}
			}

			break;
		}
		case ui::ObjEvent_InputAction::EventType:
		{
			const ui::ObjEvent_InputAction& Event = InEvent.As<ui::ObjEvent_InputAction>();

			if (Event.Action == ui::InputActionType_Confirm)
			{
				This->NextPage(DriverSelectLayAcc, true);

				GfMenuObjOperationInfo::Remove(DriverSelectLayAcc);

				uint32 DriverId = This->DriverList->GetSelectId();

				This->ModelView->SendObjCommand(This->ModelView->FindObj(GfObjType_Driver, DriverId), "C_reachout_00");

				switch (DriverId)
				{
					case GfDriverId_Rex:
						GfMenuObjUtil::PlaySe("se_fld_allmap_702");
						break;
					case GfDriverId_Nia:
						GfMenuObjUtil::PlaySe("se_fld_allmap_703");
						break;
					case GfDriverId_Sieg:
						GfMenuObjUtil::PlaySe("se_fld_allmap_705");
						break;
					case GfDriverId_Melef:
						GfMenuObjUtil::PlaySe("se_fld_allmap_704");
						break;
				}

				GfMenuItemListBoxParams CoreCrystalListParams;

				CoreCrystalListParams.PageRowSize = This->CoreCrystalObjList->GetSize();
				CoreCrystalListParams.bPageScroll = true;
				CoreCrystalListParams.Type = GfItemType_CoreCrystal;
				CoreCrystalListParams.bEmptyStack = true;

				if (This->ForcedCoreCrystalItemId)
				{
					This->CoreCrystalList->Initialize(GfMem_Program, CoreCrystalListParams);
					This->CoreCrystalList->AddItem(GfMenuItemInfo(GfItemType_CoreCrystal, This->ForcedCoreCrystalItemId, 1), false);
				}
				else
				{
					This->CoreCrystalList->SetupFromBox(CoreCrystalListParams);
					This->CoreCrystalList->SetIndex(0);
				}

				GfMenuObjUtil::PlaySeConfirm();
			}
			else if (Event.Action == ui::InputActionType_Cancel)
			{
				if (not This->bForced)
				{
					GfMenuObjOperationInfo::Remove(DriverSelectLayAcc);

					ReturnFSLayer(This->RootAcc, GfMenuFullscreen::GetLayerIndex(This->LayerId));

					GfMenuObjUtil::PlaySeCancel();
				}
			}

			break;
		}
		case GfMenuObjEvent_Open::EventType:
		{
			uint32 DriverId = This->DriverList->GetSelectId();

			GfMenuReference::SetDriver(0, DriverId);
			GfMenuReference::SetBlade(0, 0);

			This->SetGuideText(GfMenuOperationGuideId_BladeCreateDriver);
			This->SetGuideDisp(true);

			StartControl(DriverSelectLayAcc, GfMenuControlBuilder()
				.Duration(0.5f)
				.FadeIn()
				.EventParam(1));

			if (This->bForced)
			{
				GfMenuObjMainMenu::SetCloseKeyEnable(true);
			}

			This->ModelView->SendObjCommand(This->ModelView->FindObj(GfObjType_Driver, DriverId), "C_idle");

			if (not This->BgmHandle)
			{
				This->BgmHandle = GfMenuObjUtil::PlayBgm(GfMenuBgmId_BladeCreate, false, fw::SoundCategory_MenuBgm);
			}

			This->bSkipAwakening = false;

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			StartControl(DriverSelectLayAcc, GfMenuControlBuilder()
				.Duration(0.25f)
				.FadeOut()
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

void GfMenuObjBladeCreate::CoreCrystalSelectListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc CoreCrystalSelectLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			CoreCrystalSelectLayAcc.SetDisp(false);

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				EnableFSInput(FS_INPUT_CORE_CRYSTAL_SELECT);

				GfMenuObjOperationInfo::Add(CoreCrystalSelectLayAcc);
			}

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();

			This->CoreCrystalList->SetIndex(Event.Index);
			This->CoreCrystalObjList->SetIndex(This->CoreCrystalList->GetIndex(true));

			This->RefreshCoreCrystalList();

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
				if (Event.SelectIndex == NO_INDEX)
				{
					GfMenuObjUtil::PlaySeCancel();

					break;
				}

				uint32 CoreCrystalItemId = This->CoreCrystalList->GetSelectId();
				GfMenuCommonWindowId InvalidCoreCrystalCommonWindowId = This->GetInvalidCoreCrystalCommonWindowId(CoreCrystalItemId);

				if (InvalidCoreCrystalCommonWindowId == GfMenuCommonWindowId_None)
				{
					This->bSkipBoosterSelect = false;

					if (ITM_CrystalList_BladeID(CoreCrystalItemId) or This->ForcedCoreCrystalItemId == GfCoreCrystalItemId_Initial)
					{
						This->bSkipBoosterSelect = true;
					}
					else
					{
						bool bEnableCreate;
						bool bInitialBladeActive = not GfDataBlade::IsActivateUnuse(GfDataBlade::GetRexDefaultCommonBladeId());

						if (CoreCrystalItemId == GfCoreCrystalItemId_Initial)
						{
							bEnableCreate = not bInitialBladeActive;
						}
						else
						{
							GfGameData& GameData = GfDataManager::GetGameData();
							uint32 ReserveMax = GfDataMercenaries::GetReserveMax();
							uint32 EnableCount = 0;

							for (uint32 i = 0; i < ReserveMax; ++i)
							{
								if (not GameData.MercCommonBladeIds[i])
								{
									EnableCount++;
								}
							}

							if (not bInitialBladeActive and EnableCount != 0)
							{
								EnableCount--;
							}

							bEnableCreate = EnableCount != 0;
						}

						if (not bEnableCreate)
						{
							GfMenuObjUtil::PlaySeCancel();
							GfMenuManager::OpenCommonWindow(GfMenuCommonWindowId_BladeCreateNoSpace);

							break;
						}
					}

					GfMenuItemListBoxParams BoosterListParams;

					BoosterListParams.PageRowSize = This->BoosterObjList->GetSize();
					BoosterListParams.Type = GfItemType_Booster;
					BoosterListParams.bEmptyStack = true;

					This->BoosterList->SetupFromBox(BoosterListParams);
					This->BoosterList->SetIndex(0);
					This->BoosterList->SortByRarity(true);

					if (This->BoosterList->IsEmpty())
					{
						This->bSkipBoosterSelect = true;
					}

					This->NextPage(CoreCrystalSelectLayAcc, true);

					GfMenuObjOperationInfo::Remove(CoreCrystalSelectLayAcc);
				}
				else
				{
					GfMenuManager::OpenCommonWindow(InvalidCoreCrystalCommonWindowId);
				}
			}
			else if (Event.Action == ui::InputActionType_Cancel)
			{
				This->ModelView->DeleteObj(GfObjType_UI, This->ModelView->GetMapObjId(1));
				This->ModelView->DeleteObj(GfObjType_UI, This->ModelView->GetMapObjId(2));

				if (This->CoreCrystalSeHandle)
				{
					GfMenuObjUtil::StopSe(This->CoreCrystalSeHandle, 0.0f);

					This->CoreCrystalSeHandle = fw::SoundHandle();
				}

				GfMenuObjOperationInfo::Remove(CoreCrystalSelectLayAcc);

				This->ReturnPage(CoreCrystalSelectLayAcc);
			}

			GfMenuObjUtil::PlaySeAction(Event.Action);

			break;
		}
		case GfMenuObjEvent_Open::EventType:
		{
			if (not This->CoreCrystalList->IsEmpty())
			{
				CoreCrystalSelectLayAcc[IMG_core_select_cursor].SetDisp(true);

				if (This->PrevPage == GfMenuBladeCreatePage_DriverSelect)
				{
					ResetInputSelect(CoreCrystalSelectLayAcc);
				}

				SetupInputSelect(CoreCrystalSelectLayAcc, This->CoreCrystalList);

				This->RefreshCoreCrystalList();

				if (not This->ModelView->CheckObj(GfObjType_UI, This->ModelView->GetMapObjId(1)))
				{
					This->ModelView->AddMapObj(1);
					This->ModelView->AddMapObj(2);

					This->Sequence.Clear();
					This->Sequence.Call(&GfMenuObjBladeCreate::SeqWaitLoading);
					This->Sequence.Call(&GfMenuObjBladeCreate::SeqSetupCoreCrystal);
				}
			}
			else
			{
				SetupInputSelect(CoreCrystalSelectLayAcc, NO_INDEX, 0);

				CoreCrystalSelectLayAcc[IMG_core_select_cursor].SetDisp(false);
			}

			StartControl(CoreCrystalSelectLayAcc, GfMenuControlBuilder()
				.Duration(0.5f)
				.FadeIn()
				.EventParam(1));

			This->SetGuideText(GfMenuOperationGuideId_BladeCreateCrystal);

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			StartControl(CoreCrystalSelectLayAcc, GfMenuControlBuilder()
				.Duration(0.25f)
				.FadeOut()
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

void GfMenuObjBladeCreate::BoosterSelectListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc BoosterSelectLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			BoosterSelectLayAcc.SetDisp(false);

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				EnableFSInput(FS_INPUT_BOOSTER_SELECT);

				GfMenuObjOperationInfo::Add(BoosterSelectLayAcc);
			}

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();

			if (Event.Index != NO_INDEX)
			{
				This->BoosterObjList->SetIndex(Event.Index);

				if (Event.Index < (int32)This->BoosterList->GetSize())
				{
					This->BoosterList->SetIndex(Event.Index);

					GfIdea Idea = This->GetIdea();

					if (Idea < GfIdea_COUNT)
					{
						if (Event.PrevIndex != NO_INDEX)
						{
							This->ModelView->RemoveEffect(9 + Event.PrevIndex);
						}

						static constexpr const char* IdeaEffects[] =
						{
							"bc_00_000",
							"bc_01_000",
							"bc_02_000",
							"bc_03_000",
						};

						GfObjHandle CoreCrystalObjHandle = This->ModelView->FindMapObj(1);

						This->ModelView->PlayEffect(9 + Event.Index, IdeaEffects[Idea], CoreCrystalObjHandle);
					}
				}
				else if (Event.PrevIndex != NO_INDEX)
				{
					This->ModelView->RemoveEffect(9 + Event.PrevIndex);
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

			if (Event.Action == ui::InputActionType_Confirm and Event.SelectIndex != NO_INDEX)
			{
				if (Event.SelectIndex < (int32)This->BoosterList->GetSize())
				{
					SendEvent(BoosterSelectLayAcc.SearchSibling(LAY_bst_select_dialog), GfMenuObjEvent_Open());
				}
				else
				{
					SendEvent(BoosterSelectLayAcc, GfMenuObjEvent_BladeCreateBoosterSelectEnd());
				}

				DisableInput(BoosterSelectLayAcc);

				GfMenuObjOperationInfo::Remove(BoosterSelectLayAcc);
			}
			else if (Event.Action == ui::InputActionType_Cancel)
			{
				if (Event.SelectIndex < (int32)This->BoosterList->GetSize())
				{
					This->ModelView->StopEffect(9 + Event.SelectIndex);
				}

				SendEvent(BoosterSelectLayAcc.SearchSibling(LAY_dr_idea), GfMenuObjEvent_Close());

				This->ReturnPage(BoosterSelectLayAcc);

				GfMenuObjOperationInfo::Remove(BoosterSelectLayAcc);
			}

			GfMenuObjUtil::PlaySeAction(Event.Action);

			break;
		}
		case GfMenuObjEvent_Open::EventType:
		{
			if (not This->BoosterList->IsEmpty())
			{
				if (This->PrevPage == GfMenuBladeCreatePage_CoreCrystalSelect)
				{
					ResetInputSelect(BoosterSelectLayAcc);
					SetupInputSelect(BoosterSelectLayAcc, 0, This->BoosterList->GetSize() + 1);
					BoosterSelectLayAcc.SetLayout(BoosterSelectLayAcc[LAY_bst_sel_item_skip], mm::Str32::Format("item_%d", This->BoosterList->GetSize() + 1));
				}
				else
				{
					ResetInputSelect(BoosterSelectLayAcc);
					SetupInputSelect(BoosterSelectLayAcc, This->BoosterList->GetIndex(), This->BoosterList->GetSize() + 1);
				}
			}
			else
			{
				SetupInputSelect(BoosterSelectLayAcc, NO_INDEX, 0);
			}

			This->CreateBoosterCount = 0;

			StartControl(BoosterSelectLayAcc, GfMenuControlBuilder()
				.Duration(0.5f)
				.FadeIn()
				.EventParam(1));

			This->SetGuideText(GfMenuOperationGuideId_BladeCreateBooster);

			SendEvent(BoosterSelectLayAcc.SearchSibling(LAY_dr_idea), GfMenuObjEvent_Open());

			This->BoosterCountRef->SetValue(0);

			This->UpdateIdea(false);

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			StartControl(BoosterSelectLayAcc, GfMenuControlBuilder()
				.Duration(0.25f)
				.FadeOut()
				.EndHide()
				.EventParam(2));

			break;
		}
		case GfMenuObjEvent_BladeCreateBoosterSelectEnd::EventType:
		{
			SendEvent(BoosterSelectLayAcc.SearchSibling(LAY_dr_idea), GfMenuObjEvent_Close());

			This->NextPage(BoosterSelectLayAcc, true);

			break;
		}
		case GfMenuObjEvent_BladeCreateBoosterSelectEffect::EventType:
		{
			This->ModelView->StopEffect(9 + This->BoosterObjList->GetIndex());

			GfMenuObjUtil::PlayVibration(fw::PadVibration_AUDIO_BU_2);

			SendEvent(BoosterSelectLayAcc, GfMenuObjEvent_BladeCreateBoosterSelectEnd(), 0.44f);

			break;
		}
		case GfMenuObjEvent_BladeCreateBoosterSelect::EventType:
		{
			const GfMenuObjEvent_BladeCreateBoosterSelect& Event = InEvent.As<GfMenuObjEvent_BladeCreateBoosterSelect>();

			if (Event.bConfirm)
			{
				GfIdea Idea = This->GetIdea();

				static constexpr const char* IdeaEffects[] =
				{
					"bc_10_000",
					"bc_11_000",
					"bc_12_000",
					"bc_13_000",
				};

				GfObjHandle CoreCrystalObjHandle = This->ModelView->FindMapObj(1);

				This->ModelView->PlayEffect(13, IdeaEffects[Idea], CoreCrystalObjHandle);

				SendEvent(BoosterSelectLayAcc, GfMenuObjEvent_BladeCreateBoosterSelectEffect(), 0.56f);
			}
			else
			{
				EnableFSInput(FS_INPUT_BOOSTER_SELECT);

				GfMenuObjOperationInfo::Add(BoosterSelectLayAcc);

				This->SetGuideText(GfMenuOperationGuideId_BladeCreateBooster);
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

void GfMenuObjBladeCreate::BoosterNumListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc BoosterNumLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			BoosterNumLayAcc.SetDisp(false);

			bOpen = false;
			bConfirm = true;

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				EnableFSInput(FS_INPUT_BOOSTER_NUM);

				GfMenuObjOperationInfo::Add(BoosterNumLayAcc);
			}
			else if (Event.Param == 2)
			{
				SendEvent(BoosterNumLayAcc.GetParentHandle(), GfMenuObjEvent_BladeCreateBoosterSelect(bConfirm));
			}

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();

			if (Event.Index != NO_INDEX)
			{
				This->BoosterCountRef->SetValue(Event.Index + 1);

				This->UpdateIdea(false);
			}

			if (Event.PrevIndex != NO_INDEX and Event.Index != Event.PrevIndex)
			{
				GfMenuObjUtil::PlaySe(GfMenuSeId_ChangeAmount);
			}

			break;
		}
		case ui::ObjEvent_InputAction::EventType:
		{
			const ui::ObjEvent_InputAction& Event = InEvent.As<ui::ObjEvent_InputAction>();

			if (Event.Action == ui::InputActionType_Confirm)
			{
				This->UpdateIdea(true);

				bConfirm = true;

				SendEvent(BoosterNumLayAcc, GfMenuObjEvent_Close());
			}
			else if (Event.Action == ui::InputActionType_Cancel)
			{
				SendEvent(BoosterNumLayAcc, GfMenuObjEvent_Close());

				This->BoosterCountRef->SetValue(0);

				This->UpdateIdea(false);
			}

			GfMenuObjUtil::PlaySeAction(Event.Action);

			break;
		}
		case GfMenuObjEvent_Open::EventType:
		{
			if (not bOpen)
			{
				StartControl(BoosterNumLayAcc, GfMenuControlBuilder()
					.Duration(0.5f)
					.FadeIn()
					.EventParam(1));

				bOpen = true;
				bConfirm = false;

				uint32 BoosterCount = mm::Math::Min(This->BoosterList->GetSelectContents().Count, 5);

				This->BoosterCountRef->SetMin(1);
				This->BoosterCountRef->SetMax(BoosterCount);
				This->BoosterCountRef->SetValue(1);

				ResetInputSelect(BoosterNumLayAcc);
				SetupInputSelect(BoosterNumLayAcc, 0, BoosterCount);
			}

			This->SetGuideText(GfMenuOperationGuideId_BladeCreateBoosterCount);

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			if (bOpen)
			{
				DisableFSInput();

				GfMenuObjOperationInfo::Remove(BoosterNumLayAcc);

				StartControl(BoosterNumLayAcc, GfMenuControlBuilder()
					.Duration(0.25f)
					.FadeOut()
					.EndHide()
					.EventParam(2));

				bOpen = false;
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

void GfMenuObjBladeCreate::IdeagramListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc IdeagramLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			IdeagramLayAcc.SetDisp(false);

			bOpen = false;

			break;
		}
		case GfMenuObjEvent_Open::EventType:
		{
			if (not bOpen)
			{
				StartControl(IdeagramLayAcc, GfMenuControlBuilder()
					.Duration(0.5f)
					.FadeIn()
					.EventParam(1));

				bOpen = true;
			}

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			if (bOpen)
			{
				StartControl(IdeagramLayAcc, GfMenuControlBuilder()
					.Duration(0.25f)
					.FadeOut()
					.EndHide()
					.EventParam(2));

				bOpen = false;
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

void GfMenuObjBladeCreate::ConfirmListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc ConfirmLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case GfMenuObjEvent_Open::EventType:
		{
			This->bSkipAwakening = false;

			This->ConfirmCallContext->Reset();

			GfMenuObjCommonText::Open(This->ConfirmCallContext, This->bForced ? GfMenuCommonWindowId_ConfirmBladeCreateForced : GfMenuCommonWindowId_ConfirmBladeCreate, false);

			SetCallContextEventHandler(This->ConfirmCallContext, ConfirmLayAcc);

			GfMenuObjOperationInfo::SetDisp(false);

			This->SetGuideDisp(false);

			if (not This->bForced)
			{
				GfMenuObjMainMenu::SetCloseKeyEnable(false);
			}

			break;
		}
		case GfMenuObjEvent_CallContextResult::EventType:
		{
			const GfMenuObjEvent_CallContextResult& Event = InEvent.As<GfMenuObjEvent_CallContextResult>();

			if (Event.Id == This->ConfirmCallContext->GetId())
			{
				if (Event.Result.Value2 == 0)
				{
					if (Event.Result.Value1 == 0)
					{
						SendEvent(ConfirmLayAcc.SearchSibling(LAY_dr_idea), GfMenuObjEvent_Close());

						This->NextPage(ConfirmLayAcc, true);
					}
					else
					{
						GfMenuObjOperationInfo::SetDisp(true);

						This->SetGuideDisp(true);
						This->ReturnPage(ConfirmLayAcc);

						if (not This->bForced)
						{
							GfMenuObjMainMenu::SetCloseKeyEnable(true);
						}
					}
				}
				else if (Event.Result.Value2 == 1)
				{
					if (Event.Result.Value1 == 1)
					{
						This->bSkipAwakening = true;
					}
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

void GfMenuObjBladeCreate::CreationListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc CreationLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			CreationLayAcc.SetDisp(false);

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			TermCallContext(CreationLayAcc);

			break;
		}
		case GfMenuObjEvent_Open::EventType:
		{
			uint32 DriverId = This->DriverList->GetSelectId();
			uint32 CoreCrystalItemId = This->CoreCrystalList->GetSelectId();

			GfBladeCreate BladeCreate(DriverId, CoreCrystalItemId);

			This->CoreCrystalList->DecItemIndex(This->CoreCrystalList->GetIndex(), 1, true);

			if (This->CreateBoosterCount > 0)
			{
				uint32 BoosterItemId = This->BoosterList->GetId(This->CreateBoosterIndex);

				BladeCreate.AddBooster(BoosterItemId, This->CreateBoosterCount);

				This->BoosterList->DecItemIndex(This->CreateBoosterIndex, This->CreateBoosterCount, true);
			}

			GfBladeData CreatedBladeData;

			BladeCreate.CreateBlade(CreatedBladeData);

			if (BladeCreate.IsRareBlade())
			{
				This->CreatedBladeId = GfGameUtil::AddRareBlade(CreatedBladeData);

				if (CreatedBladeData.Id == GfBladeId_Momo)
				{
					GfDataBlade::SetMomoImaginaryCurrent(false);
					GfDataBlade::SetCreatorDriverId(GfBladeId_Momo, CreatedBladeData.CreatorDriverId);
				}
			}
			else if (CoreCrystalItemId == GfCoreCrystalItemId_Initial and not GfDataBlade::IsActivateUnuse(GfDataBlade::GetRexDefaultCommonBladeId()))
			{
				This->CreatedBladeId = GfDataBlade::GetRexDefaultCommonBladeId();
			}
			else
			{
				This->CreatedBladeId = GfGameUtil::AddCommonBlade(CreatedBladeData, CoreCrystalItemId);
			}

			for (uint32 MissBladeId : BladeCreate.GetMissBladeIds())
			{
				This->BladeControlIds.Add(MissBladeId);
			}

			This->BladeControlIds.Add(This->CreatedBladeId);

			GfMenuReference::SetBlade(0, This->CreatedBladeId);

			if (not This->bForced)
			{
				This->Sequence.Wait(1);
				This->Sequence.Call(&GfMenuObjBladeCreate::SeqSave);
				This->Sequence.Wait(30);
				This->Sequence.Call(&GfMenuObjBladeCreate::SeqSaveWait);
			}

			if (This->bSkipAwakening)
			{
				GfMenuObjUtil::StopBgm(This->BgmHandle, 1.0f);
				GfMenuFade::SetFade(2, 30, mm::Col4::Black);

				This->Sequence.Call(&GfMenuObjBladeCreate::SeqCreateSkip);
			}
			else
			{
				This->Sequence.Call(&GfMenuObjBladeCreate::SeqCreateStart);
			}

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			CreationLayAcc.SetDisp(false);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjBladeCreate::ResultListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc ResultLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			ResultLayAcc.SetDisp(false);

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				EnableFSInput(FS_INPUT_RESULT);

				GfMenuObjOperationInfo::Open(ResultLayAcc);
				GfMenuObjOperationInfo::SetGuideDisp(false);

				GfMenuObjUtil::PlayBgm(GfMenuBgmId_BladeCreate, false, fw::SoundCategory_MenuBgm);
			}

			break;
		}
		case ui::ObjEvent_InputAction::EventType:
		{
			const ui::ObjEvent_InputAction& Event = InEvent.As<ui::ObjEvent_InputAction>();

			if (Event.Action == ui::InputActionType_Confirm)
			{
				This->Sequence.Call(&GfMenuObjBladeCreate::SeqResultStart);

				GfMenuObjOperationInfo::Remove(ResultLayAcc);

				DisableFSInput();
			}

			break;
		}
		case GfMenuObjEvent_Open::EventType:
		{
			StartControl(ResultLayAcc, GfMenuControlBuilder()
				.Duration(0.5f)
				.FadeIn()
				.EventParam(1));

			GfMenuObjCommonStatus::OpenBlade(GfMenuCommonStatusAlign_Center);

			ui::ObjAcc BladeImgAcc = ResultLayAcc[IMG_result_bl_img];

			ResultLayAcc.SetLayout(BladeImgAcc, "blade");

			GfMenuCharImageParams ImageParams;

			if (GfMenuObjUtil::GetCharImageParams(true, GfMenuReference::GetBlade(0), 1, ImageParams))
			{
				GfMenuObjUtil::Scale(BladeImgAcc, ImageParams.Scale);
				GfMenuObjUtil::AddPos(BladeImgAcc, ImageParams.Offset.X, ImageParams.Offset.Y);
			}

			StartControl(BladeImgAcc, GfMenuControlBuilder()
				.Motion("cmn_fade_motion_lr", "fade_in_r")
				.EndDefault());

			if (GfDataBlade::IsCommonBlade(GfMenuReference::GetBlade(0)))
			{
				GfMenuObjUtil::PlayJingle(GfMenuBgmId_JingleBladeCreateCommon);
			}
			else
			{
				GfMenuObjUtil::PlayJingle(GfMenuBgmId_JingleBladeCreateRare);
			}

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			GfMenuObjCommonStatus::CloseBlade();

			StartControl(ResultLayAcc, GfMenuControlBuilder()
				.Duration(0.25f)
				.FadeOut()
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
