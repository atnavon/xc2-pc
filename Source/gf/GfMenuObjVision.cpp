#include "GfMenuObjVision.h"

#include "GfBdat_MSG_btl_arts_bl_ms.h"
#include "GfBdat_MSG_btl_arts_blsp_ms.h"
#include "GfBdat_MSG_btl_arts_en_ms.h"
#include "GfDataBlade.h"
#include "GfMenuBattleAdapter.h"
#include "GfMenuCharDataAdapter.h"
#include "GfMenuDriverList.h"
#include "GfMenuManager.h"
#include "GfMenuObjUtil.h"
#include "GfMenuReference.h"
#include "GfObjPropertyEnemy.h"
#include "GfObjUtil.h"
#include "UIO_dlc107_vision.h"

#include "btl/ArtsData.h"

#include "ui/ObjAcc.h"
#include "ui/Str.h"

void GfMenuObjVision::Open(GfMenuCallContext* InCallContext, uint32 InGameObjId, const bdat::Sheet* InArtsNameSheet, uint32 InArtsNameId)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_Vision));

	if (MainLayAcc.IsTerm() or not CheckCallContextStart(InCallContext))
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_VisionOpen(InGameObjId, InArtsNameId, InArtsNameSheet));
	StartCallContext(InCallContext, GfMenuCallContextType_Vision, MainLayAcc);
}

void GfMenuObjVision::Close(GfMenuVisionCloseType InType)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_Vision));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_VisionClose(InType));
}

GfMenuObjVision::GfMenuObjVision(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
	, Sequence(this)
{
	DriverList <<= GfMenuDriverList::Create(MM_TAG_CALL());
	DriverList->Initialize(GfMem_Program, ui::ListInfoParams());
	DriverList->Clear();
}

GfMenuObjVision::~GfMenuObjVision()
{
}

void GfMenuObjVision::Initialize()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	AttachExternalCall(GfMenuCallContextType_Vision, MainLayAcc);
	CreateListener<MainListener>(this, MainLayAcc);

	GfMenuCharDataAdapter::CreateFromDriverList(MainLayAcc[IMG_char_face], GfMenuCharDataAdapterMode_Img_FaceIcon, DriverList, 0, false);

	ui::ObjAcc TimeGaugeAcc = MainLayAcc[IMG_time_gauge];

	GfMenuBattleAdapter::Create(TimeGaugeAcc, GfMenuBattleAdapterMode_Num_VisionTimeRatio);

	TimeGaugeAcc.StartAnimation("gauge", true);

	MainLayAcc.SetScaleAnchor(ui::ObjScaleAnchor_Top);

	GfMenuObj::Initialize();
}

void GfMenuObjVision::Update()
{
	Sequence.Update();
}

void GfMenuObjVision::UndispAll()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	MainLayAcc[LAY_en].SetDisp(false);
	MainLayAcc[LAY_arts].SetDisp(false);
	MainLayAcc[LAY_char].SetDisp(false);
	MainLayAcc[LAY_time].SetDisp(false);
	MainLayAcc[IMG_eff].SetDisp(false);
}

bool GfMenuObjVision::SeqStart()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	MainLayAcc.SetDisp(true);
	MainLayAcc.SetAlpha(1.0f);

	UndispAll();

	Sequence.Call(&GfMenuObjVision::SeqEnFadeIn);

	return true;
}

bool GfMenuObjVision::SeqEnFadeIn()
{
	ui::ObjAcc EnLayAcc = RootAcc[LAY_en];

	EnLayAcc.SetDisp(true);

	WaitControlHandle = StartControl(EnLayAcc, GfMenuControlBuilder()
		.FadeIn()
		.PosInRight()
		.Duration(GetPresetControlTime(GfMenuPresetControlMethod_Right) * 0.5f)
		.Curve(ui::CurveType_Sin90)
		.StartDefault()
		.EndDefault());

	Sequence.Wait(3);
	Sequence.Call(&GfMenuObjVision::SeqArtsFadeIn);

	return true;
}

bool GfMenuObjVision::SeqArtsFadeIn()
{
	ui::ObjAcc ArtsLayAcc = RootAcc[LAY_arts];

	ArtsLayAcc.SetDisp(true);

	WaitControlHandle = StartControl(ArtsLayAcc, GfMenuControlBuilder()
		.FadeIn()
		.PosInRight()
		.Duration(GetPresetControlTime(GfMenuPresetControlMethod_Right) * 0.5f)
		.Curve(ui::CurveType_Sin90)
		.StartDefault()
		.EndDefault());

	Sequence.Wait(3);
	Sequence.Call(&GfMenuObjVision::SeqCharFadeIn);

	return true;
}

bool GfMenuObjVision::SeqCharFadeIn()
{
	ui::ObjAcc CharLayAcc = RootAcc[LAY_char];

	CharLayAcc.SetDisp(true);

	WaitControlHandle = StartControl(CharLayAcc, GfMenuControlBuilder()
		.FadeIn()
		.PosInRight()
		.Duration(GetPresetControlTime(GfMenuPresetControlMethod_Right) * 0.5f)
		.Curve(ui::CurveType_Sin90)
		.StartDefault()
		.EndDefault());

	Sequence.Wait(3);
	Sequence.Call(&GfMenuObjVision::SeqFadeInEnd);

	return true;
}

bool GfMenuObjVision::SeqFadeInEnd()
{
	TermCallContext(RootAcc[LAY_main]);

	Result = GfMenuVisionCloseType_None;

	Sequence.Call(&GfMenuObjVision::SeqWait);

	return true;
}

bool GfMenuObjVision::SeqWait()
{
	if (Result == GfMenuVisionCloseType_None)
	{
		return false;
	}

	if (Result == GfMenuVisionCloseType_Success)
	{
		Sequence.Call(&GfMenuObjVision::SeqSuccess);
	}
	else
	{
		Sequence.Call(&GfMenuObjVision::SeqFailed);
	}

	return true;
}

bool GfMenuObjVision::SeqSuccess()
{
	ui::ObjAcc EffImgAcc = RootAcc[IMG_eff];

	EffImgAcc.SetDisp(true);
	EffImgAcc.StartAnimation("start");

	WaitAnimationObjHandle = EffImgAcc;

	Sequence.Wait(9);
	Sequence.Call(&GfMenuObjVision::SeqSuccess2);
	Sequence.Call(&GfMenuObjVision::SeqWaitAnimation);
	Sequence.Call(&GfMenuObjVision::SeqEnd);

	return true;
}

bool GfMenuObjVision::SeqSuccess2()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	MainLayAcc[LAY_en].SetDisp(false);
	MainLayAcc[LAY_arts].SetDisp(false);
	MainLayAcc[LAY_char].SetDisp(false);
	MainLayAcc[LAY_time].SetDisp(false);

	GfMenuObjUtil::PlaySe("se_btl_bl_shulk19");

	return true;
}

bool GfMenuObjVision::SeqFailed()
{
	WaitControlHandle = SetCommonFadeOut(RootAcc[LAY_main], GfMenuCommonFadeType_Alpha);

	Sequence.Call(&GfMenuObjVision::SeqWaitControl);
	Sequence.Call(&GfMenuObjVision::SeqEnd);

	return true;
}

bool GfMenuObjVision::SeqEnd()
{
	SendEvent(RootAcc[LAY_main], GfMenuObjEvent_Close());

	return true;
}

bool GfMenuObjVision::SeqWaitAnimation()
{
	if (WaitAnimationObjHandle)
	{
		ui::ObjAcc WaitAnimationObjAcc(WaitAnimationObjHandle);

		if (WaitAnimationObjAcc.IsPlayingAnimation())
		{
			return false;
		}

		WaitAnimationObjHandle = ui::ObjHandle();
	}

	return true;
}

bool GfMenuObjVision::SeqWaitControl()
{
	if (WaitControlHandle)
	{
		if (IsControlBusy(WaitControlHandle))
		{
			return false;
		}

		WaitControlHandle = ui::ControlHandle();
	}

	return true;
}

void GfMenuObjVision::MainListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MainLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			MainLayAcc.SetDisp(false);
			MainLayAcc.SetSuspend(true);

			break;
		}
		case GfMenuObjEvent_VisionOpen::EventType:
		{
			const GfMenuObjEvent_VisionOpen& Event = InEvent.As<GfMenuObjEvent_VisionOpen>();

			MainLayAcc.SetSuspend(false);

			GfMenuDriverInfo DriverInfo;

			DriverInfo.Id = Event.GameObjId;

			if (not DriverInfo.Id)
			{
				DriverInfo.Id = GfDataBlade::GetDriverId(GfBladeId_Shulk);
			}

			This->DriverList->Clear();
			This->DriverList->AddContents(DriverInfo);

			ui::Str ArtsName;

			if (Event.ArtsNameId and Event.ArtsNameSheet)
			{
				ArtsName.InitializeBdat(Event.ArtsNameSheet, Event.ArtsNameId);
			}
			else
			{
				GfObjHandle TargetObjHandle = GfMenuManager::GetTargetObjHandle();

				if (TargetObjHandle)
				{
					if (GfObjPropertyEnemy* PropertyEnemy = GfObjUtil::GetPropertyEnemy(TargetObjHandle))
					{
						const bdat::Sheet* ArtsNameSheet = nullptr;

						if (PropertyEnemy->ArtsId)
						{
							switch (PropertyEnemy->ArtsType)
							{
								case btl::ArtsDataType_Blade:
									ArtsNameSheet = btl_arts_bl_ms;
									break;
								case btl::ArtsDataType_Enemy:
									ArtsNameSheet = btl_arts_en_ms;
									break;
								case btl::ArtsDataType_SpAttack:
									ArtsNameSheet = btl_arts_blsp_ms;
									break;
							}
						}

						if (ArtsNameSheet)
						{
							ArtsName.InitializeBdat(ArtsNameSheet, PropertyEnemy->ArtsNameId ? PropertyEnemy->ArtsNameId : 1);
						}
					}
				}
			}

			ui::ObjAcc ArtsTextAcc = MainLayAcc[TXT_arts];

			if (ArtsName.IsValid())
			{
				ArtsTextAcc.SetText(ArtsName);
				ArtsTextAcc.SetDisp(true);
			}
			else
			{
				ArtsTextAcc.SetDisp(false);
			}

			GfMenuReference::SetVisionTimeRatio(1.0f);

			This->Sequence.Clear();
			This->Sequence.Call(&GfMenuObjVision::SeqStart);

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			TermCallContext(MainLayAcc);

			This->Sequence.Clear();
			This->UndispAll();

			MainLayAcc.SetSuspend(true);

			break;
		}
		case GfMenuObjEvent_VisionClose::EventType:
		{
			const GfMenuObjEvent_VisionClose& Event = InEvent.As<GfMenuObjEvent_VisionClose>();

			if (Event.Type == GfMenuVisionCloseType_Force)
			{
				SendEvent(MainLayAcc, GfMenuObjEvent_Close());
			}
			else
			{
				This->Result = Event.Type;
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
