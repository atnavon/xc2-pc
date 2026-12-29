#include "GfMenuObjEventSubtitle.h"

#include "GfDataManager.h"
#include "GfMenuObjUtil.h"
#include "GfSaveData.h"
#include "UIO_mnu036_eventsubtitle.h"

#include "fw/Language.h"

#include "layer/AccFontObj.h"
#include "layer/ObjFont.h"

#include "ui/Obj.h"
#include "ui/ObjAcc.h"
#include "ui/Str.h"
#include "ui/TagParser.h"

void GfMenuObjEventSubtitle::DispText(const bdat::Sheet* InTextSheet, uint32 InTextId, uint32 InType)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_EventSubtitle));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	GfMenuStrHandle TextStrHandle = RegisterString(ui::Str(InTextSheet, InTextId));

	SendEvent(MainLayAcc, GfMenuObjEvent_EventSubtitleDispText(TextStrHandle, InType));
}

void GfMenuObjEventSubtitle::HideText()
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_EventSubtitle));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_EventSubtitleHideText());
}

void GfMenuObjEventSubtitle::ClearText()
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_EventSubtitle));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_EventSubtitleClearText());
}

GfMenuObjEventSubtitle::GfMenuObjEventSubtitle(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
{
}

GfMenuObjEventSubtitle::~GfMenuObjEventSubtitle()
{
}

void GfMenuObjEventSubtitle::Initialize()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	CreateListener<MainListener>(this, MainLayAcc);
	AttachExternalCall(GfMenuCallContextType_EventSubtitle, MainLayAcc);

	if (mm::OneOf(fw::Language::GetTextLanguage(), fw::LanguageType_JP, fw::LanguageType_KO))
	{
		if (ui::ObjAcc StrVTxtAcc = MainLayAcc[TXT_str_v])
		{
			layer::AccFontObj FontObjAcc(StrVTxtAcc.GetObj()->GetLayerObj());

			FontObjAcc.SetDirection(layer::FontDirection_VerticalRightToLeft);
			GfMenuObjUtil::AddPos(StrVTxtAcc, 92, 0);
		}
	}

	RootAcc.SetTerm();

	GfMenuObj::Initialize();
}

void GfMenuObjEventSubtitle::Finalize()
{
	DetachExternalCall(GfMenuCallContextType_EventSubtitle);

	GfMenuObj::Finalize();
}

void GfMenuObjEventSubtitle::MainListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MainLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case GfMenuObjEvent_EventSubtitleClearText::EventType:
		{
			ui::ObjAcc Str0TxtAcc = MainLayAcc[TXT_str00];
			ui::ObjAcc StrVTxtAcc = MainLayAcc[TXT_str_v];

			Str0TxtAcc.SetDisp(false);
			Str0TxtAcc.SetText(ui::Str(" ", false));

			StrVTxtAcc.SetDisp(false);
			StrVTxtAcc.SetText(ui::Str(" ", false));

			break;
		}
		case GfMenuObjEvent_EventSubtitleDispText::EventType:
		{
			const GfMenuObjEvent_EventSubtitleDispText& Event = InEvent.As<GfMenuObjEvent_EventSubtitleDispText>();
			const char* Text = GetString(Event.StrHandle).GetStr();

			if (ui::TagParser::Get().ParseTag(Text, "ML:undisp"))
			{
				ReleaseString(Event.StrHandle);
				SendEvent(MainLayAcc, GfMenuObjEvent_EventSubtitleHideText());

				break;
			}

			bool bVertical = ui::TagParser::Get().ParseTag(Text, "ML:Vertical");
			ui::ObjAcc StrTxtAcc;

			if (Event.DispType == 0)
			{
				if (bVertical)
				{
					StrTxtAcc = MainLayAcc[TXT_str_v];
				}
				else
				{
					if (GfDataManager::GetOptionsData().Subtitles == 0)
					{
						ReleaseString(Event.StrHandle);

						break;
					}

					StrTxtAcc = MainLayAcc[TXT_str00];
				}
			}
			else if (Event.DispType == 1)
			{
				StrTxtAcc = MainLayAcc[TXT_str01];
			}
			else if (Event.DispType == 2)
			{
				StrTxtAcc = MainLayAcc[TXT_str02];
			}

			if (bVertical)
			{
				StrTxtAcc.SetSlopeRotation(-12.0f);
			}

			StrTxtAcc.SetDisp(true);
			SetText(StrTxtAcc, Event.StrHandle);

			break;
		}
		case GfMenuObjEvent_EventSubtitleHideText::EventType:
		{
			MainLayAcc[TXT_str00].SetDisp(false);
			MainLayAcc[TXT_str01].SetDisp(false);
			MainLayAcc[TXT_str02].SetDisp(false);
			MainLayAcc[TXT_str_v].SetDisp(false);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}
