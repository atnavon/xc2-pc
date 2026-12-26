#include "TextManager.h"

#include "Chara.h"
#include "DebugManager.h"
#include "FrameManager.h"
#include "MstxtManager.h"
#include "SkipManager.h"
#include "StatusManager.h"
#include "UIManager.h"
#include "VoiceManager.h"

#include "bdat/Sheet.h"

event::TextManager::TextManager()
{
}

event::TextManager::~TextManager()
{
}

void event::TextManager::IManager_OnMessage(event::MessageType InType)
{
	switch (InType)
	{
		case event::MessageType_InitLast:
		{
			Init();

			break;
		}
		case event::MessageType_ClearFirst:
		{
			Clear();

			break;
		}
		case event::MessageType_Update:
		{
			Update();

			break;
		}
		case event::MessageType_Tail:
		{
			Flags.Clear(event::TextManagerFlag_CutChangeFrame);

			break;
		}
	}
}

void event::TextManager::Init()
{
	Life = 0.0f;
	Delay = 0.0f;
	DelayBack = 0.0f;
	CaptionType = 0;
	EndFrame = 0.0f;
	TextSheet = nullptr;
	TextId = 0;
	TextLabel.Clear();
	Text.Clear();
	TalkerCharacter = nullptr;
	DefaultTalkerCharacter = nullptr;
	ReplaceVoice.Clear();
	Flags.Clear();
}

void event::TextManager::Clear()
{
	Caption.Clear();
	Window.Clear();

	Init();
}

void event::TextManager::Update()
{
	if (Flags.Test(event::TextManagerFlag_Play))
	{
		const event::FrameInfo& FrameInfo = event::FrameManager::Get().GetFrameInfo();

		if (not Flags.Test(event::TextManagerFlag_Write))
		{
			Delay -= FrameInfo.RenderDeltaFrame;

			if (Delay < 0.0f)
			{
				if (not event::SkipManager::Get().IsSkip())
				{
					GfObjHandle TalkerGameObjHandle;
					const char* TalkerName = "";

					if (TalkerCharacter)
					{
						TalkerGameObjHandle = TalkerCharacter->GetGameObjHandle();
						TalkerName = TalkerCharacter->GetName();
					}

					Write(Text, TextSheet, TextId, TalkerName, TalkerGameObjHandle);
				}

				Flags.Set(event::TextManagerFlag_Write);
			}
		}

		if (Flags.Test(event::TextManagerFlag_LockFrame)
			and (event::SkipManager::Get().IsSkip() or (Flags.Test(event::TextManagerFlag_Write) and not Window.IsWriting())))
		{
			event::FrameManager::Get().SetRequestFrame(EndFrame);
			event::FrameManager::Get().SetLockFrame(false, 0.0f);
			event::VoiceManager::Get().Stop();

			Flags.Clear(event::TextManagerFlag_LockFrame);
		}

		Life -= FrameInfo.DeltaFrame;

		if (not Flags.Test(event::TextManagerFlag_Wait))
		{
			if (DelayBack < 0.0f and Life < -DelayBack)
			{
				Hide();

				Flags.Set(event::TextManagerFlag_Wait);
			}
		}

		if (DelayBack <= 0.0f and Life < 0.0f)
		{
			Stop();
		}
		else if (DelayBack > 0.0f and Life < -DelayBack)
		{
			Stop();
		}

		if (event::SkipManager::Get().IsSkip())
		{
			Stop();
		}
	}

	Window.Update();
}

void event::TextManager::Setup(bool bInCaption)
{
	Hide();

	if (bInCaption)
	{
		Flags.Set(event::TextManagerFlag_Caption);
	}
	else
	{
		Flags.Clear(event::TextManagerFlag_Caption);
	}

	Update();
}

void event::TextManager::SetAutoTalkMode(bool bInEnable)
{
	if (bInEnable)
	{
		Flags.Set(event::TextManagerFlag_AutoTalk);
	}
	else
	{
		Flags.Clear(event::TextManagerFlag_AutoTalk);
	}
}

void event::TextManager::SetAutoVoiceMode(bool bInEnable)
{
	if (bInEnable)
	{
		Flags.Set(event::TextManagerFlag_AutoVoice);
	}
	else
	{
		Flags.Clear(event::TextManagerFlag_AutoVoice);
	}
}

void event::TextManager::SetBladeNameMode(bool bInEnable)
{
	if (bInEnable)
	{
		Flags.Set(event::TextManagerFlag_BladeNameMode);
	}
	else
	{
		Flags.Clear(event::TextManagerFlag_BladeNameMode);
	}
}

void event::TextManager::SetReplaceMode(bool bInEnable, const char* InVoice)
{
	if (bInEnable)
	{
		Flags.Set(event::TextManagerFlag_ReplaceMode);
		ReplaceVoice = InVoice;
	}
	else
	{
		Flags.Clear(event::TextManagerFlag_ReplaceMode);
		ReplaceVoice.Clear();
	}
}

void event::TextManager::SetCutChangeFrame()
{
	Flags.Set(event::TextManagerFlag_CutChangeFrame);
}

void event::TextManager::SetDefaultTalker(event::Chara* InCharacter)
{
	DefaultTalkerCharacter = InCharacter;
}

void event::TextManager::Play(const char* InLabel, event::Chara* InTalkerCharacter, float InDuration, float InDelay, float InDelayBack, uint32 InCaptionType)
{
	if (event::SkipManager::Get().IsSkipFast())
	{
		return;
	}

	if (event::DebugManager::Get().IsFailureSkip())
	{
		return;
	}

	if (not event::MstxtManager::Get().IsLoaded())
	{
		return;
	}

	mm::Str64 Label = InLabel;

	if (Flags.Test(event::TextManagerFlag_ReplaceMode))
	{
		mm::Str64 NewLabel = InLabel;

		NewLabel[0] = ReplaceVoice[0];
		NewLabel[1] = ReplaceVoice[1];
		NewLabel[NewLabel.GetLength() - 1] = mm::ThreadRand::Bool() ? '1' : '2';

		if (event::MstxtManager::Get().GetTextId(NewLabel))
		{
			Label = NewLabel;
		}
	}

	if (not Label.IsEmpty() and Label[Label.GetLength() - 1] == 'h')
	{
		if (event::StatusManager::Get().IsPneumaNameHikari())
		{
			Label[Label.GetLength() - 1] = 's';
		}
	}

	Flags.Clear(event::TextManagerFlag_Write);
	Flags.Clear(event::TextManagerFlag_Wait);
	Flags.Set(event::TextManagerFlag_Play);

	TextSheet = event::MstxtManager::Get().GetSheet();
	TextId = event::MstxtManager::Get().GetTextId(Label);
	TextLabel = Label;
	Text = event::MstxtManager::Get().GetText(Label);

	Life = InDuration;
	Delay = mm::Math::Max(InDelay, 0.0f);
	DelayBack = InDelayBack;
	CaptionType = InCaptionType;
	EndFrame = event::FrameManager::Get().GetFrame() + InDuration;

	if (InTalkerCharacter)
	{
		TalkerCharacter = InTalkerCharacter;
	}
	else
	{
		TalkerCharacter = DefaultTalkerCharacter;
	}

	if (not Flags.Test(event::TextManagerFlag_Caption))
	{
		if (InDuration >= 1.0f)
		{
			event::FrameManager::Get().SetLockFrame(true, EndFrame - 1.0f);

			Flags.Set(event::TextManagerFlag_LockFrame);
		}
		else
		{
			event::FrameManager::Get().SetLockFrame(false, 0.0f);

			Flags.Clear(event::TextManagerFlag_LockFrame);
		}
	}

	if (TalkerCharacter)
	{
		if (Flags.Test(event::TextManagerFlag_AutoTalk))
		{
			if (TalkerCharacter->GetActionLife() <= 0.0f)
			{
				TalkerCharacter->PlayAutoAction(Life);
			}
		}

		TalkerCharacter->PlayAutoTalk(Life);
		TalkerCharacter->PlayTalk(false, Life, true, true, -1.0f, -1.0f, -1.0f, -1.0f);
	}

	if (Flags.Test(event::TextManagerFlag_AutoVoice))
	{
		event::VoiceManager::Get().PlayAuto(TextLabel, 0.0f);
	}

	if (Flags.Test(event::TextManagerFlag_BladeNameMode))
	{
		bool bDisp = false;

		if (Flags.Test(event::TextManagerFlag_ReplaceMode))
		{
			bDisp = true;
		}
		else
		{
			bDisp = event::MstxtManager::Get().IsValidTextId(TextId);
		}

		if (bDisp)
		{
			event::UIManager::Get().OpenBladeName();

			Flags.Clear(event::TextManagerFlag_BladeNameMode);
		}
	}
}

void event::TextManager::Stop()
{
	Hide();

	Flags.Clear(event::TextManagerFlag_Play);
	Flags.Clear(event::TextManagerFlag_LockFrame);
	Flags.Clear(event::TextManagerFlag_Write);
	Flags.Clear(event::TextManagerFlag_Wait);
}

void event::TextManager::Write(const char* InText, const bdat::Sheet* InTextSheet, uint32 InTextId, const char* InTalkerName, GfObjHandle InTalkerGameObjHandle)
{
	if (Flags.Test(event::TextManagerFlag_Caption))
	{
		Caption.Write(InText, InTextSheet, InTextId, CaptionType);
	}
	else
	{
		Window.Write(InText, InTalkerName, InTextSheet, InTextId, InTalkerGameObjHandle);
	}
}

void event::TextManager::Hide()
{
	if (Flags.Test(event::TextManagerFlag_Caption))
	{
		Caption.Write("", nullptr, 0, 0);
	}
	else
	{
		Window.Write("", "", nullptr, 0, GfObjHandle());
	}
}

void event::TextManager::Reply(event::Chara* InCharacter, const bdat::Sheet* InTextSheet, uint32 InTextId)
{
	if (event::SkipManager::Get().IsSkipFast())
	{
		return;
	}

	if (event::DebugManager::Get().IsFailureSkip())
	{
		return;
	}

	if (Flags.Test(event::TextManagerFlag_Caption))
	{
		return;
	}

	Flags.Clear(event::TextManagerFlag_Write);
	Flags.Clear(event::TextManagerFlag_Wait);
	Flags.Set(event::TextManagerFlag_Play);

	TextSheet = InTextSheet;
	TextId = InTextId;
	TextLabel.Clear();
	Text = InTextSheet->GetString("name", InTextId);

	Life = 1.0f;
	Delay = 0.0f;
	CaptionType = 0;
	EndFrame = event::FrameManager::Get().GetFrame() + 1.0f;
	TalkerCharacter = InCharacter;

	if (InCharacter)
	{
		if (Flags.Test(event::TextManagerFlag_AutoTalk))
		{
			if (InCharacter->GetActionLife() <= 0.0f)
			{
				InCharacter->PlayAutoAction(Life);
			}
		}

		InCharacter->PlayAutoTalk(Life);
		InCharacter->PlayTalk(false, Life, true, true, -1.0f, -1.0f, -1.0f, -1.0f);
	}
}

void event::TextManager::ReplyEnd(event::Chara* InCharacter)
{
	if (Flags.Test(event::TextManagerFlag_AutoTalk))
	{
		InCharacter->PlayAutoAction(1.0f);
	}

	InCharacter->PlayAutoTalk(1.0f);
	InCharacter->PlayTalk(false, 1.0f, true, true, -1.0f, -1.0f, -1.0f, -1.0f);
}

event::Chara* event::TextManager::GetTalkerCharacter() const
{
	return TalkerCharacter;
}

bool event::TextManager::IsReplying() const
{
	if (not Flags.Test(event::TextManagerFlag_Play))
	{
		return false;
	}

	if (not Flags.Test(event::TextManagerFlag_Write))
	{
		return true;
	}

	return Window.IsWriting();
}

bool event::TextManager::IsCutChangeFrame() const
{
	return Flags.Test(event::TextManagerFlag_CutChangeFrame);
}
