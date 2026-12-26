#include "TextWindow.h"

#include "TextManager.h"

#include "gf/GfDataBlade.h"
#include "gf/GfDataDriver.h"
#include "gf/GfDataEnemy.h"
#include "gf/GfDataMenu.h"
#include "gf/GfDataNpc.h"
#include "gf/GfDataObjAcc.h"
#include "gf/GfInfo.h"
#include "gf/GfMenuCallContext.h"
#include "gf/GfMenuObjBalloon.h"
#include "gf/GfObjCommon.h"

event::TextWindow::TextWindow()
{
}

event::TextWindow::~TextWindow()
{
}

void event::TextWindow::Clear()
{
	if (CallContext)
	{
		GfMenuObjBalloon::Close(CallContext, true);

		mm::SafeRelease(CallContext);
	}

	Text.Clear();
	TalkerName.Clear();
	TalkerGameObjHandle = GfObjHandle();
	Flags.Clear();
}

void event::TextWindow::Update()
{
	if (Flags.Test(event::TextWindowFlag_Active))
	{
		if (not Flags.Test(event::TextWindowFlag_End))
		{
			GfMenuCallContextResult CallResult;

			if (CallContext->PopResult(CallResult) and CallResult.Value1 == 1)
			{
				Flags.Set(event::TextWindowFlag_End);
				EndRemaining = 4.0f;
			}
		}

		if (Flags.Test(event::TextWindowFlag_End))
		{
			if (EndRemaining <= 0.0f or event::TextManager::Get().IsCutChangeFrame())
			{
				Erase();

				Flags.Clear(event::TextWindowFlag_Active);
			}
			else
			{
				EndRemaining -= ml::TimeToFrame(GfInfo::GetFrameTime());
			}
		}
	}
}

void event::TextWindow::Write(const char* InText, const char* InTalkerName, const bdat::Sheet* InTextSheet, uint32 InTextId, GfObjHandle InTalkerGameObjHandle)
{
	if (InTextSheet and InTextId and not mm::String::IsEmpty(InText))
	{
		if (CallContext and TalkerGameObjHandle == InTalkerGameObjHandle)
		{
			GfMenuBalloonEventTalkNextParams Params;

			Params.TextSheet = InTextSheet;
			Params.TextId = InTextId;

			GfMenuObjBalloon::NextEventTalk(CallContext, Params);
		}
		else
		{
			Erase();

			CallContext = GfMenuCallContext::Create(MM_TAG_CALL());

			GfMenuBalloonEventTalkParams Params;

			Params.Text = ui::Str(InTextSheet, InTextId);
			Params.TalkerObjHandle = InTalkerGameObjHandle;

			if (InTalkerGameObjHandle)
			{
				GfDataObjAcc TalkerDataAcc(InTalkerGameObjHandle);

				switch (TalkerDataAcc.GetType())
				{
					case GfObjType_Driver:
						Params.TalkerName = GfDataDriver::GetName(TalkerDataAcc.GetId());
						break;
					case GfObjType_Blade:
						Params.TalkerName = GfDataBlade::GetName(TalkerDataAcc.GetId());
						break;
					case GfObjType_Enemy:
						Params.TalkerName = GfDataEnemy::GetName(TalkerDataAcc.GetId());
						break;
					case GfObjType_Npc:
						Params.TalkerName = GfDataNpc::GetName(TalkerDataAcc.GetId());
						break;
				}

				Params.TalkerOffset = GfDataMenu::GetMenuOffset(TalkerDataAcc.GetMenuOffsetId());
			}

			GfMenuObjBalloon::OpenEventTalk(CallContext, Params);
		}

		Text = InText;
		TalkerName = InTalkerName;
		TalkerGameObjHandle = InTalkerGameObjHandle;
		Flags.Clear(event::TextWindowFlag_End);
		Flags.Set(event::TextWindowFlag_Active);
	}
	else
	{
		Erase();

		Text.Clear();
		TalkerName.Clear();
		TalkerGameObjHandle = GfObjHandle();
		Flags.Clear(event::TextWindowFlag_Active);
		Flags.Clear(event::TextWindowFlag_End);
	}
}

void event::TextWindow::Erase()
{
	if (CallContext)
	{
		GfMenuObjBalloon::Close(CallContext, not event::TextManager::Get().IsCutChangeFrame());

		mm::SafeRelease(CallContext);
	}
}

bool event::TextWindow::IsWriting() const
{
	return Flags.Test(event::TextWindowFlag_Active) and not Flags.Test(event::TextWindowFlag_End);
}
