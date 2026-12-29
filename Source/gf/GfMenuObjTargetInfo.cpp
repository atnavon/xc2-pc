#include "GfMenuObjTargetInfo.h"

#include "GfMenuGameObjAdapter.h"
#include "GfMenuObjUtil.h"
#include "GfMenuPositionAdapter.h"
#include "GfMenuShopAdapter.h"
#include "UIO_mnu030_fieldtarget_info.h"

#include "ui/ObjAcc.h"
#include "ui/ObjImage.h"
#include "ui/ObjPluginPosition.h"
#include "ui/ObjPluginSync.h"
#include "ui/Str.h"

void GfMenuObjTargetInfo::Disp(bool bInEnable)
{
	ui::ObjAcc RootLayAcc(GetAttachedObj(GfMenuCallContextType_TargetInfo));

	RootLayAcc.SetDisp(bInEnable);
}

void GfMenuObjTargetInfo::DispOther(bool bInEnable)
{
	ui::ObjAcc RootLayAcc(GetAttachedObj(GfMenuCallContextType_TargetInfoOther));

	RootLayAcc.SetDisp(bInEnable);
}

void GfMenuObjTargetInfo::DispSymbol(bool bInEnable)
{
	ui::ObjAcc RootLayAcc(GetAttachedObj(GfMenuCallContextType_TargetInfoSymbol));

	RootLayAcc.SetDisp(bInEnable);
}

void GfMenuObjTargetInfo::DispEnemy(bool bInEnable)
{
	ui::ObjAcc RootLayAcc(GetAttachedObj(GfMenuCallContextType_TargetInfoEnemy));

	RootLayAcc.SetDisp(bInEnable);
}

void GfMenuObjTargetInfo::OpenSymbol(GfMenuCallContext* InCallContext, const GfMenuTargetInfoOpenSymbolParams& InParams)
{
	ui::ObjAcc RootLayAcc(GetAttachedObj(GfMenuCallContextType_TargetInfoSymbol));

	if (RootLayAcc.IsTerm())
	{
		return;
	}

	ui::ObjAcc MainLayAcc(RootLayAcc.DuplicateChild(LAY_symbol_main));

	if (not MainLayAcc)
	{
		return;
	}

	if (GfMenuPositionAdapter* Adapter = GfMenuPositionAdapter::Create(MainLayAcc, InParams.ObjHandle, &InParams.Offset))
	{
		Adapter->SetFractional(true);
		Adapter->SetPositionOffsetMode(ui::ObjPositionOffsetMode_Bottom);
	}

	if (GfMenuGameObjAdapter* Adapter = GfMenuGameObjAdapter::Create(MainLayAcc, GfMenuGameObjAdapterMode_Disp_Info, InParams.ObjHandle, true))
	{
		Adapter->SetDispFadeMode(0.25f);
		Adapter->SetDispSuspendMode(true);
	}

	if (GfMenuGameObjAdapter* Adapter = GfMenuGameObjAdapter::Create(MainLayAcc[LAY_symbol_info], GfMenuGameObjAdapterMode_Disp_InfoBody, InParams.ObjHandle, true))
	{
		Adapter->SetDispFadeMode(0.25f);
	}

	if (GfMenuGameObjAdapter* Adapter = GfMenuGameObjAdapter::Create(MainLayAcc[IMG_symbol_base], GfMenuGameObjAdapterMode_Disp_InfoBody, InParams.ObjHandle, true))
	{
		Adapter->SetDispReverseMode(true);
		Adapter->SetDispFadeMode(0.25f);
	}

	if (ui::ObjAcc ActiveImgAcc = MainLayAcc[IMG_symbol_active])
	{
		if (GfMenuGameObjAdapter* Adapter = GfMenuGameObjAdapter::Create(ActiveImgAcc, GfMenuGameObjAdapterMode_Disp_Access, InParams.ObjHandle, true))
		{
			Adapter->SetDispReverseMode(true);
		}

		GfMenuObjUtil::CreateSyncPlugin(MainLayAcc[TXT_symbol_name], ActiveImgAcc, ui::ObjSyncFlag_Disp);

		if (ui::ObjAcc AccessImgAcc = MainLayAcc[IMG_symbol_access])
		{
			GfMenuGameObjAdapter::Create(AccessImgAcc, GfMenuGameObjAdapterMode_Disp_Access, InParams.ObjHandle, true);
			GfMenuObjUtil::CreateSyncPlugin(AccessImgAcc, ActiveImgAcc, ui::ObjSyncFlag_Position);
			GfMenuObjUtil::CreateSyncPlugin(MainLayAcc[TXT_symbol_name_access], AccessImgAcc, ui::ObjSyncFlag_Disp);
		}
	}

	if (InParams.Name)
	{
		ui::ObjAcc NameTxtAcc = MainLayAcc[TXT_symbol_name];
		ui::ObjAcc AccessNameTxtAcc = MainLayAcc[TXT_symbol_name_access];

		NameTxtAcc.SetText(InParams.Name);
		NameTxtAcc.SaveDefaultColor();

		AccessNameTxtAcc.SetText(InParams.Name);
		AccessNameTxtAcc.SetColorMul(mm::Col3(1.0f, 0.6902f, 0.87059f));
		AccessNameTxtAcc.SetColorAdd(mm::Col3(0.51373f, 0.18824f, 0.57255f));
	}

	if (InParams.PointName)
	{
		ui::ObjAcc PointNameTxtAcc = MainLayAcc[TXT_symbol_point_name];

		PointNameTxtAcc.SetText(InParams.PointName);
		PointNameTxtAcc.SetDisp(true);
	}

	MainLayAcc[IMG_symbol_icon].SetImageIndex(InParams.ShopId);
	MainLayAcc[IMG_symbol_eff].StartAnimationID(1);

	StartOpen(RootLayAcc, MainLayAcc, MainLayAcc.GetDuplicateIndex());
	StartCallContext(InCallContext, GfMenuCallContextType_TargetInfoSymbol, MainLayAcc);
}

void GfMenuObjTargetInfo::OpenEnemy(GfMenuCallContext* InCallContext, const GfMenuTargetInfoOpenEnemyParams& InParams)
{
	if (InCallContext->GetState() != GfMenuCallContextState_Inactive)
	{
		return;
	}

	ui::ObjAcc RootLayAcc(GetAttachedObj(GfMenuCallContextType_TargetInfoEnemy));

	if (RootLayAcc.IsTerm())
	{
		return;
	}

	ui::ObjAcc MainLayAcc(RootLayAcc.DuplicateChild(LAY_ene_main));

	if (not MainLayAcc)
	{
		return;
	}

	ui::ObjAcc EnemyLayAcc = MainLayAcc[LAY_ene];

	if (GfMenuPositionAdapter* Adapter = GfMenuPositionAdapter::Create(EnemyLayAcc, InParams.ObjHandle, &InParams.Offset))
	{
		Adapter->SetFractional(true);
		Adapter->SetPositionOffsetMode(ui::ObjPositionOffsetMode_Bottom);
	}

	if (GfMenuGameObjAdapter* Adapter = GfMenuGameObjAdapter::Create(EnemyLayAcc, GfMenuGameObjAdapterMode_Disp_InfoBody, InParams.ObjHandle, true))
	{
		Adapter->SetDispFadeMode(0.25f);
		Adapter->SetDispSuspendMode(true);
	}

	if (GfMenuGameObjAdapter* Adapter = GfMenuGameObjAdapter::Create(EnemyLayAcc[IMG_ene_bg], GfMenuGameObjAdapterMode_Disp_Target, InParams.ObjHandle, true))
	{
		Adapter->SetDispReverseMode(true);
		Adapter->SetDispAlphaMode(true);
	}

	GfMenuGameObjAdapter::Create(MainLayAcc[IMG_ene_bg], GfMenuGameObjAdapterMode_Img_EnemyTypeIcon, InParams.ObjHandle, false);
	GfMenuGameObjAdapter::Create(MainLayAcc[IMG_hpgauge], GfMenuGameObjAdapterMode_Num_Hp, InParams.ObjHandle, true);

	MainLayAcc[IMG_hpgauge].SetGaugeMode(ui::ImageGaugeMode_Right);

	GfMenuGameObjAdapter::Create(MainLayAcc[IMG_scout], GfMenuGameObjAdapterMode_Img_EnemyScout, InParams.ObjHandle, true);
	GfMenuObjUtil::CreateDockPlugin(MainLayAcc[TXT_ene_lvtitle], MainLayAcc[TXT_ene_lvnum], ui::ObjDockMode_Left, ui::ObjDockOffsetMode_Center, mm::Vec2i16(0, -2));
	GfMenuGameObjAdapter::Create(MainLayAcc[TXT_ene_lvnum], GfMenuGameObjAdapterMode_Num_EnemyLevel, InParams.ObjHandle, true);
	GfMenuObjUtil::CreateDockPlugin(MainLayAcc[LAY_infoicon], EnemyLayAcc, ui::ObjDockMode_Top, ui::ObjDockOffsetMode_Center, mm::Vec2i16(0, -2));

	if (GfMenuGameObjAdapter* Adapter = GfMenuGameObjAdapter::Create(MainLayAcc[IMG_infoicon], GfMenuGameObjAdapterMode_Img_InfoIcon, InParams.ObjHandle, true))
	{
		Adapter->SetDispFadeMode(0.25f);
	}

	StartOpen(RootLayAcc, MainLayAcc, MainLayAcc.GetDuplicateIndex());
	StartCallContext(InCallContext, GfMenuCallContextType_TargetInfoEnemy, MainLayAcc);
}

void GfMenuObjTargetInfo::OpenOther(GfMenuCallContext* InCallContext, const GfMenuTargetInfoOpenOtherParams& InParams)
{
	if (InParams.bSymbol)
	{
		OpenSymbol(InCallContext, InParams);
	}
	else
	{
		ui::ObjAcc RootLayAcc(GetAttachedObj(GfMenuCallContextType_TargetInfoOther));

		if (RootLayAcc.IsTerm())
		{
			return;
		}

		ui::ObjAcc MainLayAcc(RootLayAcc.DuplicateChild(LAY_other_main));

		if (not MainLayAcc)
		{
			return;
		}

		if (GfMenuPositionAdapter* Adapter = GfMenuPositionAdapter::Create(MainLayAcc, InParams.ObjHandle, &InParams.Offset))
		{
			Adapter->SetFractional(true);
			Adapter->SetPositionOffsetMode(ui::ObjPositionOffsetMode_Bottom);
		}

		if (GfMenuGameObjAdapter* Adapter = GfMenuGameObjAdapter::Create(MainLayAcc, GfMenuGameObjAdapterMode_Disp_Info, InParams.ObjHandle, true))
		{
			Adapter->SetDispFadeMode(0.25f);
			Adapter->SetDispSuspendMode(true);
		}

		if (GfMenuGameObjAdapter* Adapter = GfMenuGameObjAdapter::Create(MainLayAcc[LAY_other_info], GfMenuGameObjAdapterMode_Disp_InfoBody, InParams.ObjHandle, true))
		{
			Adapter->SetDispFadeMode(0.25f);
		}

		if (GfMenuGameObjAdapter* Adapter = GfMenuGameObjAdapter::Create(MainLayAcc[IMG_other_base], GfMenuGameObjAdapterMode_Disp_InfoBody, InParams.ObjHandle, true))
		{
			Adapter->SetDispReverseMode(true);
			Adapter->SetDispFadeMode(0.25f);
		}

		if (ui::ObjAcc ActiveImgAcc = MainLayAcc[IMG_other_active])
		{
			if (GfMenuGameObjAdapter* Adapter = GfMenuGameObjAdapter::Create(ActiveImgAcc, GfMenuGameObjAdapterMode_Disp_Access, InParams.ObjHandle, true))
			{
				Adapter->SetDispReverseMode(true);
			}

			GfMenuObjUtil::CreateSyncPlugin(MainLayAcc[TXT_other_name], ActiveImgAcc, ui::ObjSyncFlag_Disp);

			if (ui::ObjAcc AccessImgAcc = MainLayAcc[IMG_other_access])
			{
				GfMenuGameObjAdapter::Create(AccessImgAcc, GfMenuGameObjAdapterMode_Disp_Access, InParams.ObjHandle, true);
				GfMenuObjUtil::CreateSyncPlugin(AccessImgAcc, ActiveImgAcc, ui::ObjSyncFlag_Position);
				GfMenuObjUtil::CreateSyncPlugin(MainLayAcc[TXT_other_name_access], AccessImgAcc, ui::ObjSyncFlag_Disp);
			}
		}

		if (InParams.Name)
		{
			ui::ObjAcc NameTxtAcc = MainLayAcc[TXT_other_name];
			ui::ObjAcc AccessNameTxtAcc = MainLayAcc[TXT_other_name_access];

			NameTxtAcc.SetText(InParams.Name);
			NameTxtAcc.SaveDefaultColor();

			AccessNameTxtAcc.SetText(InParams.Name);
			AccessNameTxtAcc.SetColorMul(mm::Col3(1.0f, 0.6902f, 0.87059f));
			AccessNameTxtAcc.SetColorAdd(mm::Col3(0.51373f, 0.18824f, 0.57255f));
		}

		if (InParams.ShopId)
		{
			ui::ObjAcc ShopNameAcc = MainLayAcc[TXT_other_shop_name];
			ui::ObjAcc OwnerIconImgAcc = MainLayAcc[IMG_other_owner_icon];

			GfMenuShopAdapter::Create(ShopNameAcc, GfMenuShopAdapterMode_Text_Name, InParams.ShopId, false);
			GfMenuShopAdapter::Create(OwnerIconImgAcc, GfMenuShopAdapterMode_Disp_Owner, InParams.ShopId, true);
			GfMenuObjUtil::CreateDockPlugin(OwnerIconImgAcc, ShopNameAcc, ui::ObjDockMode_Right);
		}
		else
		{
			MainLayAcc[TXT_other_shop_name].SetDisp(false);
		}

		GfMenuGameObjAdapter::Create(MainLayAcc[IMG_other_icon], GfMenuGameObjAdapterMode_Img_InfoIcon, InParams.ObjHandle, true);

		StartOpen(RootLayAcc, MainLayAcc, MainLayAcc.GetDuplicateIndex());
		StartCallContext(InCallContext, GfMenuCallContextType_TargetInfoOther, MainLayAcc);
	}
}

void GfMenuObjTargetInfo::Close(GfMenuCallContext* InCallContext)
{
	if (InCallContext and InCallContext->IsActive())
	{
		ui::ObjHandle RootLayHandle;

		switch (InCallContext->GetType())
		{
			case GfMenuCallContextType_TargetInfoEnemy:
				RootLayHandle = GetAttachedObj(GfMenuCallContextType_TargetInfoEnemy);
				break;
			case GfMenuCallContextType_TargetInfoOther:
				RootLayHandle = GetAttachedObj(GfMenuCallContextType_TargetInfoOther);
				break;
			case GfMenuCallContextType_TargetInfoSymbol:
				RootLayHandle = GetAttachedObj(GfMenuCallContextType_TargetInfoSymbol);
				break;
			case GfMenuCallContextType_TargetInfoClose:
				return;
		}

		ui::ObjAcc RootLayAcc(RootLayHandle);

		if (not RootLayAcc.IsTerm())
		{
			ui::ObjAcc MainLayAcc(InCallContext->GetObjHandle());

			NextCallContext(InCallContext, GfMenuCallContextType_TargetInfoClose);
			SendEvent(RootLayAcc, GfMenuObjEvent_TargetInfoClose(MainLayAcc.GetDuplicateIndex()));
		}
	}
}

void GfMenuObjTargetInfo::StartOpen(ui::ObjHandle InObjHandle, ui::ObjHandle InDuplicateObjHandle, uint32 InDuplicateIndex)
{
	ui::ObjAcc MainLayAcc(InDuplicateObjHandle);

	if (MainLayAcc.IsDuplicate())
	{
		SendEvent(InObjHandle, GfMenuObjEvent_TargetInfoOpen(InDuplicateIndex));
	}
}

static mm::Vec2 GetActiveScale(int32 InInfoWidth, int32 InActiveWidth)
{
#ifdef SWITCH2_EDITION
	static constexpr float IMAGE_SCALE = 0.5f;
#else
	static constexpr float IMAGE_SCALE = 1.0f;
#endif

	return mm::Vec2(mm::Math::Max(mm::Math::FDiv(InInfoWidth, (int32)(InActiveWidth * IMAGE_SCALE)), 1.0f), 1.0f) * IMAGE_SCALE;
}

GfMenuObjTargetInfo::GfMenuObjTargetInfo(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
{
}

GfMenuObjTargetInfo::~GfMenuObjTargetInfo()
{
}

void GfMenuObjTargetInfo::Initialize()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	AttachExternalCall(GfMenuCallContextType_TargetInfo, MainLayAcc);

	ui::ObjAcc EnemyRootLayAcc = MainLayAcc[LAY_ene_root];

	CreateListener<EnemyListener>(this, EnemyRootLayAcc);
	AttachExternalCall(GfMenuCallContextType_TargetInfoEnemy, EnemyRootLayAcc);

	ui::ObjAcc OtherRootLayAcc = MainLayAcc[LAY_other_root];

	CreateListener<OtherListener>(this, OtherRootLayAcc);
	AttachExternalCall(GfMenuCallContextType_TargetInfoOther, OtherRootLayAcc);

	ui::ObjAcc SymbolRootLayAcc = MainLayAcc[LAY_symbol_root];

	CreateListener<SymbolListener>(this, SymbolRootLayAcc);
	AttachExternalCall(GfMenuCallContextType_TargetInfoSymbol, SymbolRootLayAcc);

	EnemyRootLayAcc[LAY_ene].SetScaleAnchor(ui::ObjScaleAnchor_Position);
	OtherRootLayAcc[LAY_other_main].SetScaleAnchor(ui::ObjScaleAnchor_Position);
	SymbolRootLayAcc[LAY_symbol_main].SetScaleAnchor(ui::ObjScaleAnchor_Position);

	GfMenuObj::Initialize();
}

void GfMenuObjTargetInfo::EnemyListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc OtherLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case GfMenuObjEvent_TargetInfoOpen::EventType:
		{
			const GfMenuObjEvent_TargetInfoOpen& Event = InEvent.As<GfMenuObjEvent_TargetInfoOpen>();

			if (ui::ObjAcc MainLayAcc = ui::ObjAcc(OtherLayAcc.SearchDuplicatedChild(LAY_ene_main, Event.DuplicateIndex)))
			{
				MainLayAcc.SetDisp(true);
			}

			break;
		}
		case GfMenuObjEvent_TargetInfoClose::EventType:
		{
			const GfMenuObjEvent_TargetInfoClose& Event = InEvent.As<GfMenuObjEvent_TargetInfoClose>();

			if (ui::ObjAcc MainLayAcc = ui::ObjAcc(OtherLayAcc.SearchDuplicatedChild(LAY_ene_main, Event.DuplicateIndex)))
			{
				MainLayAcc.SetTerm();

				TermCallContext(MainLayAcc);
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

void GfMenuObjTargetInfo::OtherListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc OtherLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case GfMenuObjEvent_TargetInfoOpen::EventType:
		{
			const GfMenuObjEvent_TargetInfoOpen& Event = InEvent.As<GfMenuObjEvent_TargetInfoOpen>();

			if (ui::ObjAcc MainLayAcc = ui::ObjAcc(OtherLayAcc.SearchDuplicatedChild(LAY_other_main, Event.DuplicateIndex)))
			{
				ui::ObjAcc BaseImgAcc = MainLayAcc[IMG_other_base];
				mm::Vec2i16 BaseImgSize = BaseImgAcc.GetSize(true);
				ui::ObjAcc InfoTextLayAcc = MainLayAcc[LAY_other_info_text];
				ui::ObjAcc ActiveImgAcc = MainLayAcc[IMG_other_active];
				ui::ObjAcc AccessImgAcc = MainLayAcc[IMG_other_access];

				InfoTextLayAcc.UpdateLayoutSize();

				mm::Vec2i16 InfoSize = InfoTextLayAcc.GetSize(true);
				mm::Vec2i16 ActiveImgSize = ActiveImgAcc.GetSize(false);
				mm::Vec2 Scale = GetActiveScale(InfoSize.X, ActiveImgSize.X - BaseImgSize.X);

				ActiveImgAcc.SetScale(Scale);
				AccessImgAcc.SetScale(Scale);

				GfMenuObjUtil::DockPos(ActiveImgAcc, BaseImgAcc, ui::DockMode_Right, true);
				GfMenuObjUtil::AddPos(ActiveImgAcc, -BaseImgSize.X, 0);
				GfMenuObjUtil::DockPos(AccessImgAcc, BaseImgAcc, ui::DockMode_Right, true);
				GfMenuObjUtil::AddPos(AccessImgAcc, -BaseImgSize.X, 0);

				MainLayAcc.SetDisp(true);
			}

			break;
		}
		case GfMenuObjEvent_TargetInfoClose::EventType:
		{
			const GfMenuObjEvent_TargetInfoClose& Event = InEvent.As<GfMenuObjEvent_TargetInfoClose>();

			if (ui::ObjAcc MainLayAcc = ui::ObjAcc(OtherLayAcc.SearchDuplicatedChild(LAY_other_main, Event.DuplicateIndex)))
			{
				MainLayAcc.SetTerm();

				TermCallContext(MainLayAcc);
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

void GfMenuObjTargetInfo::SymbolListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc SymbolLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case GfMenuObjEvent_TargetInfoOpen::EventType:
		{
			const GfMenuObjEvent_TargetInfoOpen& Event = InEvent.As<GfMenuObjEvent_TargetInfoOpen>();

			if (ui::ObjAcc MainLayAcc = ui::ObjAcc(SymbolLayAcc.SearchDuplicatedChild(LAY_symbol_main, Event.DuplicateIndex)))
			{
				ui::ObjAcc BaseImgAcc = MainLayAcc[IMG_symbol_base];
				mm::Vec2i16 BaseImgSize = BaseImgAcc.GetSize(true);
				ui::ObjAcc NameTxtAcc = MainLayAcc[TXT_symbol_name];
				ui::ObjAcc ActiveImgAcc = MainLayAcc[IMG_symbol_active];
				ui::ObjAcc AccessImgAcc = MainLayAcc[IMG_symbol_access];
				mm::Vec2i16 InfoSize = NameTxtAcc.GetSize(true);
				mm::Vec2i16 ActiveImgSize = ActiveImgAcc.GetSize(false);
				mm::Vec2 Scale = GetActiveScale(InfoSize.X, ActiveImgSize.X - BaseImgSize.X);

				ActiveImgAcc.SetScale(Scale);
				AccessImgAcc.SetScale(Scale);

				GfMenuObjUtil::DockPos(ActiveImgAcc, BaseImgAcc, ui::DockMode_Right, true);
				GfMenuObjUtil::AddPos(ActiveImgAcc, -BaseImgSize.X, 0);
				GfMenuObjUtil::DockPos(AccessImgAcc, BaseImgAcc, ui::DockMode_Right, true);
				GfMenuObjUtil::AddPos(AccessImgAcc, -BaseImgSize.X, 0);

				MainLayAcc.SetDisp(true);
			}

			break;
		}
		case GfMenuObjEvent_TargetInfoClose::EventType:
		{
			const GfMenuObjEvent_TargetInfoClose& Event = InEvent.As<GfMenuObjEvent_TargetInfoClose>();

			if (ui::ObjAcc MainLayAcc = ui::ObjAcc(SymbolLayAcc.SearchDuplicatedChild(LAY_symbol_main, Event.DuplicateIndex)))
			{
				MainLayAcc.SetTerm();

				TermCallContext(MainLayAcc);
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
