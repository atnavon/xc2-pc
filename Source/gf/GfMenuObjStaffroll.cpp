#include "GfMenuObjStaffroll.h"

#include "GfInfo.h"
#include "GfMenuManager.h"
#include "UIO_mnu103_staffroll.h"

#include "fw/CommonResource.h"

#include "ui/ObjAcc.h"
#include "ui/Str.h"
#include "ui/Util.h"

static constexpr ui::Name TextNames[4][4] =
{
	{ TXT_left_px20, TXT_left_px22, TXT_left_px24, TXT_left_px28 },
	{ TXT_center_px20, TXT_center_px22, TXT_center_px24, TXT_center_px28 },
	{ TXT_right_px20, TXT_right_px22, TXT_right_px24, TXT_right_px28 },
	{ TXT_right2_px20, TXT_right2_px22, TXT_right2_px24, TXT_right2_px28 },
};

void GfMenuObjStaffroll::Start(float InDuration, int32 InOffset)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_Staffroll));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_StaffrollOpen(InDuration, InOffset));
}

void GfMenuObjStaffroll::FadeOut()
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_Staffroll));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_Close());
}

GfMenuObjStaffroll::GfMenuObjStaffroll(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
{
}

GfMenuObjStaffroll::~GfMenuObjStaffroll()
{
}

void GfMenuObjStaffroll::Initialize()
{
	ui::ObjAcc MainLayAcc(RootAcc[LAY_main]);

	CreateListener<MainListener>(this, MainLayAcc);
	AttachExternalCall(GfMenuCallContextType_Staffroll, MainLayAcc);

	const char* FileName = GfMenuManager::IsRegionUS() ? "endroll_us.crt" : "endroll.crt";
	mm::Str128 Path = mm::Str128::Format("%s/credit/%s", ui::Util::GetRootFolder(), FileName);

	Resource <<= fw::CommonResource::Request(ui::Mem_Resource, Path, 10, false);

	GfMenuObj::Initialize();
}

void GfMenuObjStaffroll::Finalize()
{
	Rows.Finalize();

	GfMenuObj::Finalize();
}

void GfMenuObjStaffroll::Update()
{
	if (Resource)
	{
		if (State == GfStaffrollState_Playing)
		{
			if (GfMenuManager::IsTheaterNoTelop())
			{
				return;
			}

			Position += Speed * GfInfo::GetFrameTime();

			for (uint32 i = RowIndex; i < Rows.GetSize(); ++i)
			{
				GfStaffrollRowInfo& RowInfo = Rows[i];

				if (not RowInfo.bCreated)
				{
					if (mm::Math::Trunc(Position) <= RowInfo.Position)
					{
						break;
					}

					GfCreditRowInfo Row;

					Reader.GetRow(RowInfo.RowIndex, Row);

					if (Row.ImageIndex != 0)
					{
						ui::ObjAcc ImgAcc = RootAcc[IMG_image$(Row.ImageIndex - 1)];

						RowInfo.ObjHandles.Add(ImgAcc);

						ImgAcc.SetDisp(true);
					}
					else
					{
						for (uint32 j = 0; j < 3; ++j)
						{
							if (Row.Columns[j].Size > 0)
							{
								RowInfo.ObjHandles.Add(CreateText(j, Row.Columns[j]));
							}
						}
					}

					RowInfo.bCreated = true;
				}

				int32 RowPosition = RowInfo.Position - mm::Math::Trunc(Position) + 720;

				if (i >= Rows.GetSize() - 2 and RowPosition < 340)
				{
					for (uint32 j = i; j < Rows.GetSize(); ++j)
					{
						Rows[j].bFixed = true;
					}

					bEndRows = true;

					if (RowIndex >= Rows.GetSize() - 2)
					{
						State = GfStaffrollState_Finished;
					}
				}

				if (RowInfo.Height + RowPosition < 0)
				{
					for (uint32 j = 0; j < RowInfo.ObjHandles.GetSize(); ++j)
					{
						ui::ObjAcc ObjAcc(RowInfo.ObjHandles[j]);

						ObjAcc.SetTerm();

						RowInfo.ObjHandles[j] = ui::ObjHandle();
					}

					RowIndex = i + 1;

					if (bEndRows and RowIndex >= Rows.GetSize() - 2)
					{
						State = GfStaffrollState_Finished;
					}
				}
				else if (not RowInfo.bFixed)
				{
					for (uint32 j = 0; j < RowInfo.ObjHandles.GetSize(); ++j)
					{
						ui::ObjAcc ObjAcc(RowInfo.ObjHandles[j]);

						ObjAcc.SetPositionY(RowPosition);
					}
				}
			}
		}
		else if (State == GfStaffrollState_Loading and Resource->IsLoaded())
		{
			Reader.Setup(Resource->GetAssetData(), Resource->GetAssetSize());
			Rows.Initialize(GfMem_Program, Reader.GetRowCount());

			int32 RowPosition = 0;

			for (uint32 i = 0; i < Reader.GetRowCount(); ++i)
			{
				GfCreditRowInfo Row;

				if (not Reader.GetRow(i, Row))
				{
					continue;
				}

				if (not Row.bSpacer or Row.ImageIndex != 0)
				{
					GfStaffrollRowInfo RowInfo;

					RowInfo.Position = RowPosition;
					RowInfo.RowIndex = i;

					if (Row.ImageIndex != 0)
					{
						RowInfo.Height = RootAcc[IMG_image$(Row.ImageIndex - 1)].GetSize(false).Y;
					}

					Rows.Add(RowInfo);
				}

				if (Row.bSpacer)
				{
					RowPosition += uint32(Row.Size) <= 10 ? 8 : 24;
				}
				else
				{
					int32 Height = 0;

					for (uint32 j = 0; j < 3; ++j)
					{
						if (Row.Columns[j].Size > Height)
						{
							Height = mm::Math::Max(Row.Columns[j].Size, 24);
						}
					}

					RowPosition += Height;
				}
			}

			State = GfStaffrollState_Ready;
			TotalHeight = RowPosition + 720;
			bEndRows = false;
		}
	}

	GfMenuObj::Update();
}

ui::ObjHandle GfMenuObjStaffroll::CreateText(uint32 InColumnIndex, const GfCreditColumn& InColumn)
{
	uint32 SizeIndex = InColumn.Size >= 28 ? 3 : InColumn.Size >= 24 ? 2 : InColumn.Size >= 22 ? 1 : 0;

	if (InColumnIndex == 1 and InColumn.Align == ui::TextAlignHor_Left)
	{
		InColumnIndex = 3;
	}

	ui::ObjAcc TxtAcc(RootAcc[LAY_main].DuplicateChild(TextNames[InColumnIndex][SizeIndex]));

	if (not TxtAcc)
	{
		return ui::ObjHandle();
	}

	TxtAcc.SetTextAlignHor(InColumn.Align);

	TxtAcc.SetBorderWeight(-0.5f);
	TxtAcc.SetSlopeRotation(-12.0f);

	if (InColumn.bBold)
	{
		TxtAcc.SetBorderWeight(1.0f);
		TxtAcc.SetColorAdd("white");
	}

	TxtAcc.SetText(ui::Str(InColumn.Text, false));
	TxtAcc.SetDisp(true);

	return TxtAcc;
}

void GfMenuObjStaffroll::MainListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MainLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			MainLayAcc.SetDisp(false);

			break;
		}
		case GfMenuObjEvent_StaffrollOpen::EventType:
		{
			const GfMenuObjEvent_StaffrollOpen& Event = InEvent.As<GfMenuObjEvent_StaffrollOpen>();

			This->Speed = This->TotalHeight / Event.Duration;
			This->State = GfStaffrollState_Playing;

			MainLayAcc.SetPosition(mm::Vec2i16(Event.Offset, 0));
			MainLayAcc.SetDisp(true);

			ui::ObjAcc(MainLayAcc.SearchSibling(LAY_grade)).SetDisp(true);

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			StartControl(MainLayAcc, GfMenuControlBuilder()
				.FadeOut()
				.Duration(2.0f));

			ui::ObjAcc(MainLayAcc.SearchSibling(LAY_grade)).SetDisp(false);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}
