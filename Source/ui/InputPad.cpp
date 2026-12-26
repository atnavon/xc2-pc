#include "InputPad.h"

#include "Util.h"

#include "fw/PadManager.h"

ui::InputPad::InputPad(ui::ObjHandle InObjHandle, uint32 InPriority, const ui::InputPadParams& InParams)
	: ui::InputLayer(InObjHandle, InPriority, InParams)
{
	bRepeat = InParams.bRepeat;
	bLoop = InParams.bLoop;
	bLoopRepeat = InParams.bLoopRepeat;
	bLoopLine = InParams.bLoop;
	bShift = InParams.bShift;
	KeySort = InParams.KeySort;
	SelectType = InParams.SelectType;
	SelectTextId = InParams.SelectTextId;

	ui::InputButtonType NextButton = ui::InputButtonType_None;
	ui::InputButtonType PrevButton = ui::InputButtonType_None;
	ui::InputButtonType LineNextButton = ui::InputButtonType_None;
	ui::InputButtonType LinePrevButton = ui::InputButtonType_None;
	ui::InputButtonType PageNextButton = ui::InputButtonType_None;
	ui::InputButtonType PagePrevButton = ui::InputButtonType_None;

	switch (InParams.SelectType)
	{
		case ui::PadSelectType_UpDownPageLeftRight:
			NextButton = ui::InputButtonType_Down;
			PrevButton = ui::InputButtonType_Up;
			PageNextButton = ui::InputButtonType_Right;
			PagePrevButton = ui::InputButtonType_Left;
			break;
		case ui::PadSelectType_LeftRight:
			NextButton = ui::InputButtonType_Right;
			PrevButton = ui::InputButtonType_Left;
			break;
		case ui::PadSelectType_L1R1:
			NextButton = ui::InputButtonType_R1;
			PrevButton = ui::InputButtonType_L1;
			break;
		case ui::PadSelectType_LThumbUpDown:
			NextButton = ui::InputButtonType_LThumbDown;
			PrevButton = ui::InputButtonType_LThumbUp;
			break;
		case ui::PadSelectType_LThumbLeftRight:
			NextButton = ui::InputButtonType_LThumbRight;
			PrevButton = ui::InputButtonType_LThumbLeft;
			break;
		case ui::PadSelectType_LeftRightLineUpDown:
			NextButton = ui::InputButtonType_Right;
			PrevButton = ui::InputButtonType_Left;
			LineNextButton = ui::InputButtonType_Down;
			LinePrevButton = ui::InputButtonType_Up;
			break;
		case ui::PadSelectType_L2R2:
			NextButton = ui::InputButtonType_R2;
			PrevButton = ui::InputButtonType_L2;
			break;
		case ui::PadSelectType_RThumbUpDown:
			NextButton = ui::InputButtonType_RThumbDown;
			PrevButton = ui::InputButtonType_RThumbUp;
			break;
		case ui::PadSelectType_RThumbLeftRight:
			NextButton = ui::InputButtonType_RThumbRight;
			PrevButton = ui::InputButtonType_RThumbLeft;
			break;
	}

	NextButtonBitmap = ui::Util::GetButtonBitmap(NextButton, true);
	PrevButtonBitmap = ui::Util::GetButtonBitmap(PrevButton, true);
	LineNextButtonBitmap = ui::Util::GetButtonBitmap(LineNextButton, true);
	LinePrevButtonBitmap = ui::Util::GetButtonBitmap(LinePrevButton, true);
	PageNextButtonBitmap = ui::Util::GetButtonBitmap(PageNextButton, true);
	PagePrevButtonBitmap = ui::Util::GetButtonBitmap(PagePrevButton, true);
}

ui::InputPad::~InputPad()
{
}

bool ui::InputPad::Update()
{
	if (ui::InputLayer::Update())
	{
		return true;
	}

	if (not SelectCount)
	{
		return false;
	}

	const fw::PadData& PadData = ui::Util::GetPadData();
	uint32 MoveSize = 0;
	bool bForward = false;

	if (PadData.Down.TestAny(NextButtonBitmap) or (bRepeat and PadData.Repeat.TestAny(NextButtonBitmap)))
	{
		MoveSize = LineSize ? LineSize : SelectCount;
		bForward = true;
	}
	else if (PadData.Down.TestAny(PrevButtonBitmap) or (bRepeat and PadData.Repeat.TestAny(PrevButtonBitmap)))
	{
		MoveSize = LineSize ? LineSize : SelectCount;
	}
	else if (LineSize)
	{
		if (PadData.Down.TestAny(LineNextButtonBitmap) or (bRepeat and PadData.Repeat.TestAny(LineNextButtonBitmap)))
		{
			MoveSize = SelectCount / LineSize;
			bForward = true;
		}
		else if (PadData.Down.TestAny(LinePrevButtonBitmap) or (bRepeat and PadData.Repeat.TestAny(LinePrevButtonBitmap)))
		{
			MoveSize = SelectCount / LineSize;
		}
	}
	else if (PageSize)
	{
		if (PadData.Down.TestAny(PageNextButtonBitmap) or (bRepeat and PadData.Repeat.TestAny(PageNextButtonBitmap)))
		{
			MoveSize = (SelectCount / PageSize) + 1;
			bForward = true;
		}
		else if (PadData.Down.TestAny(PagePrevButtonBitmap) or (bRepeat and PadData.Repeat.TestAny(PagePrevButtonBitmap)))
		{
			MoveSize = (SelectCount / PageSize) + 1;
		}
	}

	if (not MoveSize)
	{
		return false;
	}

	uint32 ShiftCount;

	if (bShift and bRepeat)
	{
		if (PadData.Hold.TestAny(PrevButtonBitmap) or PadData.Hold.TestAny(NextButtonBitmap))
		{
			if (ShiftFrameCounter > 120)
			{
				ShiftCount = 100;
			}
			else if (ShiftFrameCounter > 60)
			{
				ShiftCount = 10;
			}
			else
			{
				ShiftCount = 1;
			}

			ShiftFrameCounter++;
		}
		else
		{
			ShiftFrameCounter = 0;

			ShiftCount = 1;
		}
	}
	else
	{
		ShiftCount = 1;
	}

	ShiftCount = mm::Math::Min(ShiftCount, MoveSize - 1);

	uint32 MoveCount = ShiftCount;
	int32 PrevIndex = SelectIndex;
	int32 NewIndex = NO_INDEX;

	do
	{
		if (MoveCount >= MoveSize)
		{
			return SetSelectIndex(-1, false);
		}

		NewIndex = MoveSelect(PadData, MoveCount, PrevIndex);
		MoveCount += ShiftCount;
	}
	while (not IsSelectEnabled(NewIndex));

	return SetSelectIndex(NewIndex, bForward) or CustomEvent;
}

int32 ui::InputPad::MoveSelect(const fw::PadData& InPadData, int32 InMoveCount, int32 InStartIndex)
{
	if (InPadData.Down.TestAny(NextButtonBitmap) or (bRepeat and InPadData.Repeat.TestAny(NextButtonBitmap)))
	{
		return FixSelect(InStartIndex + InMoveCount, false, InPadData.Down.TestAny(NextButtonBitmap));
	}
	else if (InPadData.Down.TestAny(PrevButtonBitmap) or (bRepeat and InPadData.Repeat.TestAny(PrevButtonBitmap)))
	{
		return FixSelect(InStartIndex - InMoveCount, false, InPadData.Down.TestAny(PrevButtonBitmap));
	}
	else if (LineSize)
	{
		if (InPadData.Down.TestAny(LineNextButtonBitmap) or (bRepeat and InPadData.Repeat.TestAny(LineNextButtonBitmap)))
		{
			return FixSelect(InStartIndex + (LineSize * InMoveCount), true, InPadData.Down.TestAny(LineNextButtonBitmap));
		}
		else if (InPadData.Down.TestAny(LinePrevButtonBitmap) or (bRepeat and InPadData.Repeat.TestAny(LinePrevButtonBitmap)))
		{
			return FixSelect(InStartIndex - (LineSize * InMoveCount), true, InPadData.Down.TestAny(LinePrevButtonBitmap));
		}
	}
	else if (PageSize)
	{
		if (InPadData.Down.TestAny(PageNextButtonBitmap) or (bRepeat and InPadData.Repeat.TestAny(PageNextButtonBitmap)))
		{
			return FixSelect(mm::Math::Min(InStartIndex + (PageSize * InMoveCount), SelectCount - 1), false, InPadData.Down.TestAny(PageNextButtonBitmap));
		}
		else if (InPadData.Down.TestAny(PagePrevButtonBitmap) or (bRepeat and InPadData.Repeat.TestAny(PagePrevButtonBitmap)))
		{
			return FixSelect(mm::Math::Max(InStartIndex - (PageSize * InMoveCount), 0), false, InPadData.Down.TestAny(PagePrevButtonBitmap));
		}
	}

	return InStartIndex;
}

int32 ui::InputPad::FixSelect(int32 InIndex, bool bInLineMove, bool bInNotRepeat)
{
	bool bCanLoop = bLoop and (bInNotRepeat or bLoopRepeat);

	if (LineSize)
	{
		int32 LineIndex;

		if (InIndex < 0)
		{
			LineIndex = NO_INDEX;
		}
		else
		{
			LineIndex = InIndex / LineSize;
		}

		if (bInLineMove)
		{
			int32 LineOffset;

			if (InIndex < 0)
			{
				LineOffset = LineSize - (-InIndex % LineSize);
			}
			else
			{
				LineOffset = InIndex % LineSize;
			}

			int32 LastLineOffset = SelectCount / LineSize;

			if (LastLineOffset * LineSize != SelectCount)
			{
				LastLineOffset++;
			}

			if (LineIndex < 0)
			{
				if (bCanLoop)
				{
					int32 NewLineIndex = LineOffset + (LastLineOffset - 1) * LineSize;

					if (NewLineIndex < SelectCount)
					{
						return NewLineIndex;
					}
					else
					{
						return NewLineIndex - LineSize;
					}
				}
				else
				{
					CustomEvent = ui::ObjEvent_InputLimit(ui::InputLimitType_RowMin);

					if (LineOffset < LineSize)
					{
						return LineOffset;
					}
					else
					{
						return LineOffset - LineSize;
					}
				}
			}
			else if (LineIndex >= LineCount)
			{
				if (bCanLoop)
				{
					return LineOffset;
				}
				else
				{
					CustomEvent = ui::ObjEvent_InputLimit(ui::InputLimitType_RowMax);

					return LineOffset + (LastLineOffset - 1) * LineSize;
				}
			}
			else if (InIndex >= SelectCount)
			{
				if (bCanLoop)
				{
					return InIndex % LineSize;
				}
				else
				{
					CustomEvent = ui::ObjEvent_InputLimit(ui::InputLimitType_RowMax);

					return InIndex - LineSize + LineOffset - (InIndex - LineSize) % LineSize;
				}
			}
		}
		else
		{
			int32 SelectLineIndex = SelectIndex / LineSize;

			if (LineIndex < SelectLineIndex)
			{
				if (bLoopLine)
				{
					return mm::Math::Min(LineSize + (SelectLineIndex * LineSize) - 1, SelectCount - 1);
				}
				else
				{
					CustomEvent = ui::ObjEvent_InputLimit(ui::InputLimitType_ColumnMin);

					return SelectLineIndex * LineSize;
				}
			}
			else if (LineIndex > SelectLineIndex)
			{
				if (bLoopLine)
				{
					return SelectLineIndex * LineSize;
				}
				else
				{
					CustomEvent = ui::ObjEvent_InputLimit(ui::InputLimitType_ColumnMax);

					return (SelectLineIndex + 1) * LineSize - 1;
				}
			}
			else if (InIndex >= SelectCount)
			{
				if (bLoopLine)
				{
					return SelectLineIndex * LineSize;
				}
				else
				{
					CustomEvent = ui::ObjEvent_InputLimit(ui::InputLimitType_ColumnMax);

					return SelectCount - 1;
				}
			}
		}
	}
	else
	{
		if (InIndex < 0)
		{
			if (bCanLoop and bLoopLine)
			{
				return SelectCount - 1;
			}
			else
			{
				CustomEvent = ui::ObjEvent_InputLimit(ui::InputLimitType_Min);

				return 0;
			}
		}
		else if (InIndex >= SelectCount)
		{
			if (bCanLoop and bLoopLine)
			{
				return 0;
			}
			else
			{
				CustomEvent = ui::ObjEvent_InputLimit(ui::InputLimitType_Max);

				return SelectCount - 1;
			}
		}
	}

	return InIndex;
}

void ui::InputPad::SetLineSize(uint32 InSize)
{
	if (not LineNextButtonBitmap or not LinePrevButtonBitmap)
	{
		return;
	}

	int32 NewLineCount;

	if (SelectCount % InSize)
	{
		NewLineCount = SelectCount / InSize + 1;
	}
	else
	{
		NewLineCount = SelectCount / InSize;
	}

	if (NewLineCount > 1)
	{
		LineSize = InSize;
		LineCount = NewLineCount;
	}
}

void ui::InputPad::SetLineSizeForce(uint32 InSize)
{
	if (not LineNextButtonBitmap or not LinePrevButtonBitmap)
	{
		return;
	}

	if (SelectCount % InSize)
	{
		LineCount = SelectCount / InSize + 1;
	}
	else
	{
		LineCount = SelectCount / InSize;
	}

	LineSize = InSize;
}

void ui::InputPad::SetLoopLine(bool bInEnable)
{
	bLoopLine = bInEnable;
}

void ui::InputPad::SetPageSize(uint32 InSize)
{
	if (not PageNextButtonBitmap or not PagePrevButtonBitmap)
	{
		return;
	}

	PageSize = InSize;
}

void ui::InputPad::SetHideSelect(bool bInEnable)
{
	bHideSelect = bInEnable;
}

uint8 ui::InputPad::GetKeySort() const
{
	return KeySort;
}

ui::PadSelectType ui::InputPad::GetSelectType() const
{
	return SelectType;
}

uint32 ui::InputPad::GetSelectTextId() const
{
	if (bHideSelect)
	{
		return 0;
	}

	return SelectTextId;
}
