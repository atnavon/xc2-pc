#include "GfMenuObjFade.h"

#include "GfMenuFade.h"
#include "GfMenuObjUtil.h"
#include "UIO_mnu025_fade.h"

#include "ui/ObjAcc.h"

#include "layer/Obj.h"

static constexpr ui::Name FadeImgNames[] =
{
	IMG_fade00,
	IMG_fade01,
	IMG_fade02,
};

void GfMenuObjFade::Start(const GfMenuFadeParams& InParams)
{
	ui::ObjAcc RootAcc(GetAttachedObj(GfMenuCallContextType_Fade));

	if (RootAcc.IsTerm())
	{
		return;
	}

	if (InParams.Priority >= GF_FADE_PRIO_MAX)
	{
		return;
	}

	SendEvent(RootAcc[FadeImgNames[InParams.Priority]], GfMenuObjEvent_FadeStart(InParams.Priority, InParams.Duration, mm::Col4b(InParams.Color)));
}

void GfMenuObjFade::DispLoading(bool bInEnable, uint16 InFadeDuration)
{
	ui::ObjAcc RootAcc(GetAttachedObj(GfMenuCallContextType_Fade));

	if (RootAcc.IsTerm())
	{
		return;
	}

	if (bInEnable)
	{
		SendEvent(RootAcc[LAY_loading], GfMenuObjEvent_FadeOpen(InFadeDuration));
	}
	else
	{
		SendEvent(RootAcc[LAY_loading], GfMenuObjEvent_FadeClose(InFadeDuration));
	}

	RootAcc[IMG_loading].SetAlpha(1.0f);
}

void GfMenuObjFade::DispSaving(bool bInEnable, uint16 InFadeDuration)
{
	ui::ObjAcc RootAcc(GetAttachedObj(GfMenuCallContextType_Fade));

	if (RootAcc.IsTerm())
	{
		return;
	}

	if (bInEnable)
	{
		SendEvent(RootAcc[LAY_saving], GfMenuObjEvent_FadeOpen(InFadeDuration));
	}
	else
	{
		SendEvent(RootAcc[LAY_saving], GfMenuObjEvent_FadeClose(InFadeDuration));
	}

	RootAcc[IMG_saving].SetAlpha(1.0f);
}

mm::Col4 GfMenuObjFade::GetFadeColor(uint8 InPriority)
{
	ui::ObjAcc RootAcc(GetAttachedObj(GfMenuCallContextType_Fade));

	if (RootAcc.IsTerm())
	{
		return mm::Col4::Transparent;
	}

	if (InPriority >= GF_FADE_PRIO_MAX)
	{
		return mm::Col4::Transparent;
	}

	if (ui::ObjAcc FadeImgAcc = RootAcc[FadeImgNames[InPriority]])
	{
		return mm::Col4(FadeImgAcc.GetColorAdd(), FadeImgAcc.GetAlpha());
	}
	else
	{
		return mm::Col4::Transparent;
	}
}

GfMenuObjFade::GfMenuObjFade(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
{
}

GfMenuObjFade::~GfMenuObjFade()
{
}

void GfMenuObjFade::Initialize()
{
	for (uint32 i = 0; i < GF_FADE_PRIO_MAX; ++i)
	{
		CreateListener<FadeListener>(this, RootAcc[FadeImgNames[i]]);

		RootAcc[FadeImgNames[i]].SetRenderGroup(layer::RenderGroup_Fade);
	}

	CreateListener<LoadSaveListener>(this, RootAcc[LAY_loading]);
	CreateListener<LoadSaveListener>(this, RootAcc[LAY_saving]);

	AttachExternalCall(GfMenuCallContextType_Fade, RootAcc);

	GfMenuObj::Initialize();
}

void GfMenuObjFade::FadeListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc FadeImgAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			mm::Vec2i16 ScreenSize = ui::Util::GetScreenSize();

			FadeImgAcc.SetScale(mm::Vec2(ScreenSize) / mm::Vec2(FadeImgAcc.GetSize(false)));
			FadeImgAcc.SetPositionCenter(ScreenSize / 2);
			FadeImgAcc.SetAlpha(0.0f);

			ControlHandle = ui::ControlHandle();

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			ui::EventManager::Get().PushGameEvent(GfMenuGameEvent_FadeEnd(Priority), FadeImgAcc);

			ControlHandle = ui::ControlHandle();

			break;
		}
		case GfMenuObjEvent_FadeStart::EventType:
		{
			const GfMenuObjEvent_FadeStart& Event = InEvent.As<GfMenuObjEvent_FadeStart>();

			Priority = Event.Priority;

			float Duration = mm::Math::FDiv(Event.Duration, ml::FRAME_RATE);
			mm::Col4 Color = mm::Col4(Event.Color);

			FadeImgAcc.SetColorAdd(Color.RGB);

			if (ControlHandle)
			{
				StopControl(ControlHandle);

				ControlHandle = ui::ControlHandle();
			}

			if (Duration == 0.0f)
			{
				FadeImgAcc.SetAlpha(Color.A);

				ui::EventManager::Get().PushGameEvent(GfMenuGameEvent_FadeEnd(Priority), FadeImgAcc);
			}
			else if (FadeImgAcc.GetAlpha() == Color.A)
			{
				ui::EventManager::Get().PushGameEvent(GfMenuGameEvent_FadeEnd(Priority), FadeImgAcc);
			}
			else
			{
				ControlHandle = StartControl(FadeImgAcc, GfMenuControlBuilder()
					.Duration(Duration)
					.Alpha(Color.A));

				ui::EventManager::Get().PushGameEvent(GfMenuGameEvent_FadeStart(Priority), FadeImgAcc);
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

void GfMenuObjFade::LoadSaveListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc LayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			LayAcc.SetDisp(false);

			break;
		}
		case GfMenuObjEvent_FadeOpen::EventType:
		{
			const GfMenuObjEvent_FadeOpen& Event = InEvent.As<GfMenuObjEvent_FadeOpen>();

			if (This->LoadSaveCount++ == 0)
			{
				float Duration = Event.Duration / ml::FRAME_RATE;

				if (Duration == 0.0f)
				{
					LayAcc.SetDisp(true);
				}
				else
				{
					StartControl(LayAcc, GfMenuControlBuilder()
						.Duration(Duration)
						.FadeIn());
				}
			}

			break;
		}
		case GfMenuObjEvent_FadeClose::EventType:
		{
			const GfMenuObjEvent_FadeClose& Event = InEvent.As<GfMenuObjEvent_FadeClose>();

			if (--This->LoadSaveCount == 0)
			{
				float Duration = Event.Duration / ml::FRAME_RATE;

				if (Duration == 0.0f)
				{
					LayAcc.SetDisp(false);
				}
				else
				{
					StartControl(LayAcc, GfMenuControlBuilder()
						.Duration(Duration)
						.FadeOut());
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
