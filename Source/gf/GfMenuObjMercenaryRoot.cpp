#include "GfMenuObjMercenaryRoot.h"

#include "GfDataMercenaries.h"
#include "GfMenuCommon.h"
#include "GfMenuObjMainMenu.h"
#include "GfMenuObjUtil.h"
#include "GfMenuSoundManager.h"
#include "GfSoundManager.h"
#include "UIO_mnu090_mercenary_root.h"

#include "fw/SoundCommon.h"

void GfMenuObjMercenaryRoot::OpenBg(uint32 InImageIndex)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_MercenaryRoot));

	if (MainLayAcc)
	{
		SendEvent(MainLayAcc, GfMenuObjEvent_MercenaryRootOpen(InImageIndex));
	}
}

GfMenuObjMercenaryRoot::GfMenuObjMercenaryRoot(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
	, Sequence(this)
{
}

GfMenuObjMercenaryRoot::~GfMenuObjMercenaryRoot()
{
}

void GfMenuObjMercenaryRoot::Initialize()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	AttachExternalCall(GfMenuCallContextType_MercenaryRoot, MainLayAcc);
	CreateListener<MainListener>(this, MainLayAcc);

	GfMenuObjMainMenu::SetCloseKeyEnable(false);

	GfMenuObj::Initialize();
}

void GfMenuObjMercenaryRoot::Update()
{
	Sequence.Update();
}

bool GfMenuObjMercenaryRoot::SeqWaitBgStream()
{
	if (RootAcc[IMG_bg].IsStreaming())
	{
		return false;
	}

	RootAcc[IMG_bg_front].SetDisp(false);

	return true;
}

void GfMenuObjMercenaryRoot::MainListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MainLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			uint16 ChangeLayerId = GfMenuLayerId_MercenaryTop;

			for (uint32 i = 0; i < GfDataMercenaries::GetTeamCount(); ++i)
			{
				uint32 TeamId = GfDataMercenaries::GetTeamIdByIndex(i);

				if (TeamId and GfDataMercenaries::IsTeamStateReward(TeamId))
				{
					ChangeLayerId = GfMenuLayerId_MercenaryReport;

					break;
				}
			}

			ChangeFSLayer(MainLayAcc, 2, ChangeLayerId, true);

			MainLayAcc[IMG_bg].SetDisp(false);
			MainLayAcc[IMG_bg_front].SetDisp(false);

			GfMenuSoundManager::FadeOutFieldBgm(0.5f);

			This->BgmHandle = GfMenuObjUtil::PlayBgm(GfMenuBgmId_Mercenaries, false, fw::SoundCategory_MenuBgm);

			break;
		}
		case ui::ObjEvent_Terminate::EventType:
		{
			if (GfSoundManager::GetPtr())
			{
				GfMenuSoundManager::FadeFieldBgm(1.0f, 0.5f);
				GfMenuObjUtil::StopBgm(This->BgmHandle, 1.0f);

				This->BgmHandle = fw::SoundHandle();
			}

			MainLayAcc.SetTerm();

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				MainLayAcc[IMG_bg].SetImageIndex(This->BackgroundImageIndex);

				This->Sequence.Call(&GfMenuObjMercenaryRoot::SeqWaitBgStream);
			}

			break;
		}
		case GfMenuObjEvent_MercenaryRootOpen::EventType:
		{
			const GfMenuObjEvent_MercenaryRootOpen& Event = InEvent.As<GfMenuObjEvent_MercenaryRootOpen>();

			GfMenuControlBuilder ControlBuilder;

			ControlBuilder.FadeIn();
			ControlBuilder.Duration(0.25f);
			ControlBuilder.EventParam(1);

			if (This->BackgroundImageIndex == NO_INDEX)
			{
				MainLayAcc[IMG_bg].SetImageIndex(Event.BackgroundImageIndex);

				StartControl(MainLayAcc[IMG_bg], ControlBuilder);
			}
			else
			{
				MainLayAcc[IMG_bg_front].SetImageIndex(Event.BackgroundImageIndex);

				HookControlEvent(MainLayAcc, StartControl(MainLayAcc[IMG_bg_front], ControlBuilder));
			}

			This->BackgroundImageIndex = Event.BackgroundImageIndex;
			This->Sequence.Clear();

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			HookControlEvent(MainLayAcc, StartControl(MainLayAcc[IMG_bg], GfMenuControlBuilder()
				.FadeOut()
				.Duration(0.25f)
				.EventParam(2)));

			MainLayAcc[IMG_bg_front].SetDisp(false);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}
