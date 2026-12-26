#include "InputPointer.h"

#include "ObjAcc.h"
#include "SelectObjList.h"
#include "Util.h"

#include "fw/PadManager.h"

#include "ml/WorkCpu.h"

ui::InputPointer::InputPointer(ui::ObjHandle InObjHandle, uint32 InPriority, const ui::InputPointerParams& InParams)
	: ui::InputLayer(InObjHandle, InPriority, InParams)
{
	bSnap = InParams.bSnap;
	Speed = InParams.Speed;
	KeySort = InParams.KeySort;
	SelectTextId = InParams.SelectTextId;
}

ui::InputPointer::~InputPointer()
{
}

bool ui::InputPointer::Update()
{
	if (ui::InputLayer::Update())
	{
		return true;
	}

	const fw::PadData& PadData = ui::Util::GetPadData();
	mm::Vec2i16 PrevPosition = Position;
	bool bAnyEvent = false;

	if (bPendingRegionRect)
	{
		RegionRect = PendingRegionRect;
		bPendingRegionRect = false;
	}

	if (bPendingPosition)
	{
		bAnyEvent = UpdatePosition(PendingPosition, false, true);

		Direction = mm::Vec2::Zero;
		bPendingPosition = false;
	}
	else if (bPendingRegionScale)
	{
		mm::Vec2i16 NewPosition = RegionRect.Pos + mm::Vec2i16(mm::Vec2(PrevPosition - RegionRect.Pos) * (PendingRegionScale / RegionScale));

		RegionScale = PendingRegionScale;

		bAnyEvent = UpdatePosition(NewPosition, false, false);

		bPendingRegionScale = false;
	}
	else
	{
		float Distance = mm::Vec2::Length(mm::Vec2(PadData.ARX, PadData.ARY));

		if (Distance == 0.0f)
		{
			PendingMove = mm::Vec2::Zero;

			if (SelectObjList and bSnap and not bSnapped)
			{
				if (SelectIndex != NO_INDEX and mm::Vec2::Length(Direction) != 0.0f)
				{
					ui::ObjAcc SelectObjAcc(SelectObjList->GetObj(SelectIndex));

					if (SelectObjAcc.IsDisp())
					{
						mm::Recti16 SelectObjRect = SelectObjAcc.GetRect(false, true);
						mm::Vec2i16 NewPosition = mm::Recti16::GetCenter(SelectObjRect);

						bAnyEvent = UpdatePosition(NewPosition, true, true);

						bSnapped = true;
					}
				}
			}
		}
		else
		{
			float DeltaFrame = ml::TimeToFrame(ml::WorkCpu::GetFrameElapsedTime());

			PendingMove += mm::Vec2(PadData.ARX, -PadData.ARY) / Distance * (mm::Math::Max(Speed * SpeedRate, 1.0f) * DeltaFrame);

			mm::Vec2i16 Move = mm::Vec2i16(PendingMove);

			if (Move != mm::Vec2i16::Zero)
			{
				PendingMove -= mm::Vec2(Move);

				bAnyEvent = UpdatePosition(PrevPosition + Move, false, true);
			}
		}
	}

	return bAnyEvent;
}

void ui::InputPointer::SetPosition(const mm::Vec2i16& InPosition)
{
	if (Position != InPosition)
	{
		PendingPosition = InPosition;
		bPendingPosition = true;
	}
}

void ui::InputPointer::SetRegionRect(const mm::Recti16& InRect)
{
	if (RegionRect != InRect)
	{
		PendingRegionRect = InRect;
		bPendingRegionRect = true;
	}
}

void ui::InputPointer::SetRegionScale(float InScale)
{
	if (RegionScale != InScale)
	{
		PendingRegionScale = InScale;
		bPendingRegionScale = true;
	}
}

void ui::InputPointer::SetSpeedRate(float InRate)
{
	SpeedRate = InRate;
}

void ui::InputPointer::SetupSelect(const ui::InputPointerSelectParams& InParams)
{
	SelectObjList = InParams.SelectObjList;
	Border = InParams.Border;
	Position = mm::Vec2i16::Zero;
	RegionRect = InParams.RegionRect;
	RegionScale = 1.0f;
	bPickClosest = InParams.bPickClosest;
}

bool ui::InputPointer::UpdatePosition(const mm::Vec2i16& InNewPosition, bool bInSnapped, bool bInMoved)
{
	bool bAnyEvent = false;
	mm::Vec2i16 NewPosition = mm::Vec2i16::Clamp(InNewPosition, RegionRect.Pos + (Border / 2), RegionRect.Pos + mm::Vec2i16(mm::Vec2(RegionRect.Size) * RegionScale) - (Border / 2));

	if (SelectObjList and bInMoved)
	{
		int32 BestIndex = NO_INDEX;
		float BestDistance = 10000.0f;

		for (uint32 i = 0; i < SelectObjList->GetSize(); ++i)
		{
			ui::ObjAcc ObjAcc(SelectObjList->GetObj(i));
			ui::ObjAcc ParentObjAcc(ObjAcc.GetParentHandle());

			if (ObjAcc.IsDisp() and not ObjAcc.IsNoInputTarget() and ParentObjAcc.IsDisp())
			{
				mm::Recti16 ObjRect = ObjAcc.GetRect(false, true);

				if (mm::Vec2i16::IsWithin(NewPosition, ObjRect.Pos, ObjRect.Pos + ObjRect.Size))
				{
					if (bPickClosest)
					{
						float Distance = mm::Vec2::Distance(mm::Recti16::GetCenter(ObjRect), NewPosition);

						if (Distance < BestDistance)
						{
							BestDistance = Distance;
							BestIndex = i;
						}
					}
					else
					{
						BestIndex = i;

						break;
					}
				}
			}
		}

		if (SetSelectIndex(BestIndex, false))
		{
			bSnapped = false;

			bAnyEvent = true;
		}
	}

	if (Position == NewPosition)
	{
		Direction = mm::Vec2::Zero;
	}
	else
	{
		CustomEvent = ui::ObjEvent_InputPointer(NewPosition, bInSnapped, RegionScale);

		if (bInSnapped)
		{
			Direction = mm::Vec2::Zero;
		}
		else
		{
			Direction = mm::Vec2::Normalize(NewPosition - Position);
		}

		Position = NewPosition;

		bAnyEvent = true;
	}

	return bAnyEvent;
}

uint8 ui::InputPointer::GetKeySort() const
{
	return KeySort;
}

uint32 ui::InputPointer::GetSelectTextId() const
{
	return SelectTextId;
}
