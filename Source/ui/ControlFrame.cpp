#include "ControlFrame.h"

#include "ObjAcc.h"
#include "ObjEventListener.h"
#include "SelectObjList.h"

ui::ControlFrame* ui::ControlFrame::Create(ui::ObjHandle InObjHandle, const ui::ControlFrameParams& InParams)
{
	ui::ControlFrame* Frame = mm::New<ui::ControlFrame>(MM_TAG_ALLOC(ui::Mem_Proc), InObjHandle);

	if (not Frame)
	{
		return nullptr;
	}

	ui::ObjAcc ControlObjAcc(InObjHandle);

	if (InParams.FrameObjName)
	{
		if (ui::ObjAcc FrameObjAcc = ControlObjAcc[InParams.FrameObjName])
		{
			Frame->FrameObjHandle = FrameObjAcc;

			ControlObjAcc.SetLayoutViewport(FrameObjAcc.GetRect(false, true));
		}
	}

	if (InParams.BackgroundObjName)
	{
		if (ui::ObjAcc BackgroundObjAcc = ControlObjAcc[InParams.BackgroundObjName])
		{
			Frame->BackgroundObjHandle = BackgroundObjAcc;
			Frame->BackgroundScale = BackgroundObjAcc.GetScale();
			Frame->BackgroundRect = BackgroundObjAcc.GetRect(false, true);
		}
	}

	if (InParams.PointerObjName)
	{
		Frame->PointerObjHandle = ControlObjAcc[InParams.PointerObjName];
	}

	if (InParams.ContentsObjName)
	{
		if (ui::ObjAcc ContentsObjAcc = ControlObjAcc[InParams.ContentsObjName])
		{
			Frame->ContentsObjHandle = ContentsObjAcc;
			Frame->ContentsOffset = ContentsObjAcc.GetRect(false, true).Pos - Frame->BackgroundRect.Pos;
		}
	}

	Frame->PointerAnimDuration = InParams.PointerAnimDuration;
	Frame->ScaleAnimDuration = InParams.ScaleAnimDuration;
	Frame->SelectObjList = InParams.ObjList;

	if (Frame->SelectObjList)
	{
		uint32 ObjCount = Frame->SelectObjList->GetSize();

		Frame->ObjInfos.Initialize(ui::Mem_Proc, ObjCount ? ObjCount : 4);
	}

	return Frame;
}

ui::ControlFrame::ControlFrame(ui::ObjHandle InObjHandle)
	: ui::ControlObj(InObjHandle)
{
}

ui::ControlFrame::~ControlFrame()
{
}

void ui::ControlFrame::Update(float InDeltaTime)
{
	ui::ObjAcc FrameObjAcc(FrameObjHandle);
	ui::ObjAcc BackgroundObjAcc(BackgroundObjHandle);

	if (not FrameObjAcc or not BackgroundObjAcc)
	{
		return;
	}

	if (PointerAnim.IsBusy())
	{
		PointerAnim.Update(InDeltaTime);

		if (not PointerAnim.IsBusy())
		{
			SendEvent(ui::ObjEvent_ControlFrameMoveEnd(EventControlId));
		}

		PointerPosition.X = PointerAnim.GetValue(0);
		PointerPosition.Y = PointerAnim.GetValue(1);
	}

	if (ScaleAnim.IsBusy())
	{
		ScaleAnim.Update(InDeltaTime);

		if (not ScaleAnim.IsBusy())
		{
			SendEvent(ui::ObjEvent_ControlFrameScaleEnd(EventControlId));
		}

		Scale = ScaleAnim.GetValue(0);
	}

	BackgroundObjAcc.SetScale(BackgroundScale * Scale);

	mm::Vec2i16 BackgroundOffset = mm::Vec2i16::Zero;
	mm::Recti16 ScaledBackgroundRect = BackgroundObjAcc.GetRect(false, true);
	mm::Vec2i16 BackgroundScaleAmount = ScaledBackgroundRect.Size - BackgroundRect.Size;
	mm::Vec2i16 BackgroundCenter = mm::Recti16::GetCenter(BackgroundRect);

	ScaledPointerPosition = PointerPosition;

	if (BackgroundScaleAmount.X > 0)
	{
		if (ScaledPointerPosition.X < BackgroundRect.Pos.X)
		{
			ScaledPointerPosition.X = BackgroundRect.Pos.X;
		}
		else if (ScaledPointerPosition.X > BackgroundCenter.X)
		{
			if (ScaledPointerPosition.X < BackgroundCenter.X + BackgroundScaleAmount.X)
			{
				ScaledPointerPosition.X = BackgroundCenter.X;
			}
			else
			{
				ScaledPointerPosition.X = ScaledPointerPosition.X - BackgroundScaleAmount.X;
			}

			if ((PointerPosition.X - BackgroundCenter.X) > BackgroundScaleAmount.X)
			{
				BackgroundOffset.X = BackgroundScaleAmount.X;
			}
			else
			{
				BackgroundOffset.X = PointerPosition.X - BackgroundCenter.X;
			}
		}
	}

	if (BackgroundScaleAmount.Y > 0)
	{
		if (ScaledPointerPosition.Y < BackgroundRect.Pos.Y)
		{
			ScaledPointerPosition.Y = BackgroundRect.Pos.Y;
		}
		else if (ScaledPointerPosition.Y > BackgroundCenter.Y)
		{
			if (ScaledPointerPosition.Y < BackgroundCenter.Y + BackgroundScaleAmount.Y)
			{
				ScaledPointerPosition.Y = BackgroundCenter.Y;
			}
			else
			{
				ScaledPointerPosition.Y = ScaledPointerPosition.Y - BackgroundScaleAmount.Y;
			}

			if ((PointerPosition.Y - BackgroundCenter.Y) > BackgroundScaleAmount.Y)
			{
				BackgroundOffset.Y = BackgroundScaleAmount.Y;
			}
			else
			{
				BackgroundOffset.Y = PointerPosition.Y - BackgroundCenter.Y;
			}
		}
	}

	if (PointerObjHandle)
	{
		ui::ObjAcc PointerObjAcc(PointerObjHandle);

		PointerObjAcc.SetPositionCenter(ScaledPointerPosition);
	}

	BackgroundObjAcc.SetPosition(BackgroundRect.Pos - BackgroundOffset);

	if (ContentsObjHandle)
	{
		ui::ObjAcc ContentsObjAcc(ContentsObjHandle);

		ContentsObjAcc.SetPosition(ContentsObjAcc.GetDisplayOffset() - BackgroundOffset);
	}

	if (SelectObjList)
	{
		for (uint32 i = 0; i < SelectObjList->GetSize(); ++i)
		{
			ui::ObjHandle SelectObjHandle = SelectObjList->GetObj(i);

			if (not ObjInfos.ContainsWhere([SelectObjHandle](const ui::ControlFrameObjInfo& IterObjInfo)
			{
				return IterObjInfo.ObjHandle == SelectObjHandle;
			}))
			{
				ui::ObjAcc ObjAcc(SelectObjHandle);
				mm::Vec2i16 ObjCenter = ObjAcc.GetPositionCenter();

				ui::ControlFrameObjInfo& ObjInfo = ObjInfos.Add();

				ObjInfo.ObjHandle = SelectObjHandle;
				ObjInfo.Offset = ObjCenter - BackgroundRect.Pos;
			}
		}

		for (const ui::ControlFrameObjInfo& ObjInfo : ObjInfos)
		{
			ui::ObjAcc ObjAcc(ObjInfo.ObjHandle);

			ObjAcc.SetPositionCenter(BackgroundRect.Pos + mm::Vec2i16(mm::Vec2(ObjInfo.Offset) * Scale));
		}
	}
}

void ui::ControlFrame::MovePointer(const mm::Vec2i16& InPosition, bool bInAnimate)
{
	if (bInAnimate and PointerAnimDuration != 0.0f)
	{
		if (PointerPosition != InPosition)
		{
			PointerAnim.SetRange(0, PointerPosition.X, InPosition.X);
			PointerAnim.SetRange(1, PointerPosition.Y, InPosition.Y);
			PointerAnim.Start(PointerAnimDuration, 1.0f, false, PointerAnimCurve);

			SendEvent(ui::ObjEvent_ControlFrameMoveStart(EventControlId, PointerPosition, InPosition));
		}
	}
	else
	{
		PointerPosition = InPosition;
	}
}

void ui::ControlFrame::SetScale(float InScale, bool bInAnimate)
{
	if (bInAnimate and ScaleAnimDuration != 0.0f)
	{
		if (Scale != InScale)
		{
			ScaleAnim.SetRange(0, Scale, InScale);
			ScaleAnim.Start(ScaleAnimDuration, 1.0f, false, ScaleAnimCurve);

			SendEvent(ui::ObjEvent_ControlFrameScaleStart(EventControlId, Scale, InScale));
		}
	}
	else
	{
		Scale = InScale;
	}
}

float ui::ControlFrame::GetScale() const
{
	return Scale;
}
