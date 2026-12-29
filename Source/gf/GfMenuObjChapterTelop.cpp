#include "GfMenuObjChapterTelop.h"

#include "GfBdat_MNU_MsgChapterEnd.h"
#include "GfBdat_MSG_menu_chapter_end_ms.h"
#include "GfMenuObjUtil.h"
#include "GfMenuTelopOrder.h"
#include "UIO_mnu050_chapter_telop.h"

#include "fw/Language.h"

#include "ui/Obj.h"
#include "ui/ObjAcc.h"
#include "ui/ObjText.h"
#include "ui/Str.h"
#include "ui/TagParser.h"
#include "ui/Util.h"

void GfMenuObjChapterTelop::OpenAvantTitle(GfMenuCallContext* InCallContext, uint32 InChapter)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_ChapterTelop));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	StartCallContext(InCallContext, GfMenuCallContextType_ChapterTelop, MainLayAcc);

	if (not mm::Math::IsWithin(InChapter, GF_CHAPTER_MIN, GF_CHAPTER_MAX))
	{
		InChapter = GF_CHAPTER_MIN;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_ChapterTelopOpen(InChapter, 2));
}

void GfMenuObjChapterTelop::OpenBeginTelop(GfMenuCallContext* InCallContext, uint32 InChapter)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_ChapterTelop));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	StartCallContext(InCallContext, GfMenuCallContextType_ChapterTelop, MainLayAcc);

	if (not mm::Math::IsWithin(InChapter, GF_CHAPTER_MIN, GF_CHAPTER_MAX))
	{
		InChapter = GF_CHAPTER_MIN;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_ChapterTelopOpen(InChapter, 0));
}

void GfMenuObjChapterTelop::OpenEndTelop(GfMenuCallContext* InCallContext, uint32 InChapter)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_ChapterTelop));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	StartCallContext(InCallContext, GfMenuCallContextType_ChapterTelop, MainLayAcc);

	if (not mm::Math::IsWithin(InChapter, GF_CHAPTER_MIN, GF_CHAPTER_MAX))
	{
		InChapter = GF_CHAPTER_MIN;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_ChapterTelopOpen(InChapter, 1));
}

void GfMenuObjChapterTelop::Close(float InFadeDuration)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_ChapterTelop));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_ChapterTelopClose(InFadeDuration));
}

GfMenuObjChapterTelop::GfMenuObjChapterTelop(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
	, Sequence(this)
{
}

GfMenuObjChapterTelop::~GfMenuObjChapterTelop()
{
}

void GfMenuObjChapterTelop::Initialize()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	CreateListener<MainListener>(this, MainLayAcc);
	AttachExternalCall(GfMenuCallContextType_ChapterTelop, MainLayAcc);
	HookAnimationEvent(MainLayAcc, MainLayAcc[IMG_begin_track], 0);
	HookAnimationEvent(MainLayAcc, MainLayAcc[IMG_begin_title], 0);

	GfMenuObj::Initialize();
}

void GfMenuObjChapterTelop::Update()
{
	Sequence.Update();
}

bool GfMenuObjChapterTelop::SeqWaitStreamBegin()
{
	ui::ObjAcc TrackImgAcc = RootAcc[IMG_begin_track];
	ui::ObjAcc TitleImgAcc = RootAcc[IMG_begin_title];

	if (TrackImgAcc.IsStreamImage() and TrackImgAcc.IsStreaming())
	{
		return false;
	}

	if (TitleImgAcc.IsStreamImage() and TitleImgAcc.IsStreaming())
	{
		return false;
	}

	TrackImgAcc.SetDisp(true);
	TrackImgAcc.StartAnimation("start");

	TitleImgAcc.SetDisp(true);
	TitleImgAcc.StartAnimation("start");

	return true;
}

bool GfMenuObjChapterTelop::SeqOutChapterEnd()
{
	StartControl(RootAcc[LAY_end_telop], GfMenuControlBuilder()
		.FadeOut()
		.Duration(1.0f)
		.EndDefault()
		.EndHide());

	Sequence.Call(&GfMenuObjChapterTelop::SeqWaitChapterEnd);

	return true;
}

bool GfMenuObjChapterTelop::SeqWaitChapterEnd()
{
	if (IsControlBusy(RootAcc[LAY_end_telop]))
	{
		return false;
	}

	TermCallContext(RootAcc[LAY_main]);

	return true;
}

void GfMenuObjChapterTelop::MainListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MainLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			MainLayAcc.SetDisp(false);

			break;
		}
		case ui::ObjEvent_Terminate::EventType:
		{
			TermCallContext(MainLayAcc);

			MainLayAcc.SetTerm();

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			MainLayAcc.SetDisp(false);

			TermCallContext(MainLayAcc);

			break;
		}
		case ui::ObjEvent_AnimationEnd::EventType:
		{
			MainLayAcc.SetDisp(false);

			TermCallContext(MainLayAcc);

			break;
		}
		case GfMenuObjEvent_ChapterTelopOpen::EventType:
		{
			const GfMenuObjEvent_ChapterTelopOpen& Event = InEvent.As<GfMenuObjEvent_ChapterTelopOpen>();

			MainLayAcc.SetDisp(true);
			MainLayAcc[LAY_begin_telop].SetDisp(Event.TelopType == 0);
			MainLayAcc[LAY_end_telop].SetDisp(Event.TelopType == 1);
			MainLayAcc[LAY_avan_title].SetDisp(Event.TelopType == 2);

			if (Event.TelopType == 0)
			{
				MainLayAcc[IMG_begin_track].SetImageIndex(Event.Chapter);
				MainLayAcc[IMG_begin_title].SetImageIndex(Event.Chapter);

				This->Sequence.Call(&GfMenuObjChapterTelop::SeqWaitStreamBegin);
			}
			else if (Event.TelopType == 1)
			{
				ui::ObjAcc IndexTxtAcc = MainLayAcc[TXT_end_index];
				ui::ObjAcc TitleTxtAcc = MainLayAcc[TXT_end_title];
				uint32 IndexId = MNU_MsgChapterEnd_index(Event.Chapter);

				if (not IndexId)
				{
					break;
				}

				ui::Str IndexText(menu_chapter_end_ms, IndexId);
				bool bVertical = ui::TagParser::Get().ParseTag(IndexText.GetStr(), "ML:Vertical");
				bool bCJK = mm::OneOf(fw::Language::GetTextLanguage(),
					fw::LanguageType_JP,
					fw::LanguageType_CN,
					fw::LanguageType_KO,
					fw::LanguageType_TW);

				if (bVertical)
				{
					IndexTxtAcc.SetTextDirection(ui::TextDirection_VerticalRightToLeft);
				}

				if (not bCJK)
				{
					IndexTxtAcc.SetTextAlignHor(ui::TextAlignHor_Center);
				}

				IndexTxtAcc.SetSlopeRotation(-12.0f);
				IndexTxtAcc.SetText(IndexText);

				uint32 TitleId = MNU_MsgChapterEnd_title(Event.Chapter);

				if (not TitleId)
				{
					break;
				}

				if (bVertical)
				{
					TitleTxtAcc.SetTextDirection(ui::TextDirection_VerticalRightToLeft);
				}

				TitleTxtAcc.SetSlopeRotation(-12.0f);
				TitleTxtAcc.SetText(ui::Str(menu_chapter_end_ms, TitleId));

				if (bCJK)
				{
					GfMenuObjUtil::DockPos(TitleTxtAcc, IndexTxtAcc, ui::DockMode_Top, true);
					GfMenuObjUtil::AddPos(TitleTxtAcc, 0, 16);

					mm::Recti16 IndexRect = IndexTxtAcc.GetRect(false, true);
					mm::Recti16 TitleRect = TitleTxtAcc.GetRect(false, true);
					int16 OffsetY = 360 - IndexRect.Y - (IndexRect.Height + TitleRect.Height + 16) / 2;

					GfMenuObjUtil::AddPos(IndexTxtAcc, 0, OffsetY);
					GfMenuObjUtil::AddPos(TitleTxtAcc, 0, OffsetY);
				}

				This->Sequence.Clear();
				This->Sequence.Wait(225);
				This->Sequence.Call(&GfMenuObjChapterTelop::SeqOutChapterEnd);
			}
			else if (Event.TelopType == 2)
			{
				ui::ObjAcc IndexTxtAcc = MainLayAcc[TXT_avan_title_index];
				ui::ObjAcc NameTxtAcc = MainLayAcc[TXT_avan_title_name];
				uint32 ChapterId = Event.Chapter;

				if (ChapterId == 10)
				{
					ChapterId = 11;
				}

				IndexTxtAcc.SetText(ui::Str(menu_chapter_end_ms, MNU_MsgChapterEnd_index(ChapterId)));
				IndexTxtAcc.SetSlopeRotation(-12.0f);

				NameTxtAcc.SetText(ui::Str(menu_chapter_end_ms, MNU_MsgChapterEnd_title(ChapterId)));
				NameTxtAcc.SetSlopeRotation(-12.0f);

				GfMenuObjUtil::DockPos(NameTxtAcc, IndexTxtAcc, ui::DockMode_Right, true);
				GfMenuObjUtil::AddPos(NameTxtAcc, 32, 0);
			}

			break;
		}
		case GfMenuObjEvent_ChapterTelopClose::EventType:
		{
			const GfMenuObjEvent_ChapterTelopClose& Event = InEvent.As<GfMenuObjEvent_ChapterTelopClose>();

			if (Event.FadeDuration == 0.0f)
			{
				MainLayAcc.SetDisp(false);
				TermCallContext(MainLayAcc);
			}
			else
			{
				StartControl(MainLayAcc, GfMenuControlBuilder()
					.Duration(Event.FadeDuration)
					.FadeOut()
					.EndDefault()
					.EndHide());
			}

			TermCallContext(MainLayAcc);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}
