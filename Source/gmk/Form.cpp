#include "Form.h"

#include "Binary.h"
#include "IObjList.h"
#include "Obj.h"
#include "Set.h"

#include "fw/ColiQuery.h"

#include "gf/GfBdat_SYS_BasicFormation.h"
#include "gf/GfBdat_SYS_BladeOffset.h"
#include "gf/GfGameParty.h"
#include "gf/GfObjSetup.h"
#include "gf/GfObjUtil.h"
#include "gf/GfSmallComObjWarp.h"

gmk::Form::Form()
{
}

gmk::Form::~Form()
{
}

bool gmk::Form::Create(const gmk::FormParams& InParams)
{
	if (gmk::IObjList* FormPcList = InParams.Set->GetList(InParams.bEvent ? gmk::Type_FormPcEvent : gmk::Type_FormPc))
	{
		if (InParams.FormPcIndex < FormPcList->GetObjCount())
		{
			if (gmk::Obj* FormPcObj = FormPcList->GetObj(InParams.FormPcIndex))
			{
				return Create(FormPcObj, InParams.bEvent ? gmk::Type_FormNpcEvent : gmk::Type_FormNpc);
			}
		}
	}

	return false;
}

bool gmk::Form::Create(const mm::Vec3& InPosition, float InRotation)
{
	Dispose();

	Size = 1;
	Positions[0] = InPosition;
	Rotations[0] = InRotation;

	Fill();

	return true;
}

bool gmk::Form::Create(gmk::Obj* InFormPcObj, gmk::Type InNpcListType)
{
	Dispose();

	const gmk::bin::ObjFormPc& BinFormPc = InFormPcObj->GetTypedBinData<gmk::bin::ObjFormPc>();

	Size = mm::Math::Min((BinFormPc.FormNpcIndexEnd - BinFormPc.FormNpcIndexStart) + 1, FORM_MAX);

	if (not Size)
	{
		return false;
	}

	Positions[0] = BinFormPc.Position;
	Rotations[0] = BinFormPc.Rotation;

	for (uint32 i = 1; i < Size; ++i)
	{
		gmk::Obj* FormNpcObj = InFormPcObj->GetSet()->GetList(InNpcListType)->GetObj(BinFormPc.FormNpcIndexStart + i - 1);
		const gmk::bin::ObjFormNpc& BinFormNpc = FormNpcObj->GetTypedBinData<gmk::bin::ObjFormNpc>();

		Positions[i] = BinFormNpc.Position;
		Rotations[i] = BinFormNpc.Rotation;
	}

	Fill();

	return true;
}

void gmk::Form::Dispose()
{
	Size = 0;
}

void gmk::Form::Fill()
{
	if (Size < 3)
	{
		mm::Vec3 DriverPosOffsets[] =
		{
			mm::Vec3(SYS_BasicFormation_OffsetDr1X(1), 0.0f, SYS_BasicFormation_OffsetDr1Z(1)),
			mm::Vec3(SYS_BasicFormation_OffsetDr2X(1), 0.0f, SYS_BasicFormation_OffsetDr2Z(1)),
		};
		float DriverRotOffsets[] =
		{
			mm::Math::DegToRad(SYS_BasicFormation_OffsetDr1RotY(1)),
			mm::Math::DegToRad(SYS_BasicFormation_OffsetDr2RotY(1)),
		};

		uint32 Index = 0;

		while (Size < 3)
		{
			Positions[Size] = Positions[0] + mm::Quat::Rotate(mm::Quat::Yaw(Rotations[0]), DriverPosOffsets[Index]);
			Rotations[Size] = Rotations[0] + DriverRotOffsets[Index];

			Index++;
			Size++;
		}
	}

	if (Size < 6)
	{
		mm::Vec3 BladePosOffset = mm::Vec3(SYS_BladeOffset_OffsetBlX(1), 0.0f, SYS_BladeOffset_OffsetBlZ(1));
		float BladeRotOffset = mm::Math::DegToRad(SYS_BladeOffset_OffsetBlRotY(1));

		while (Size < 6)
		{
			float RotSign = 1.0f;

			if (Size > 3)
			{
				mm::Vec3 Vector = Positions[Size - 3] - Positions[0];
				float Distance = mm::Vec3::Length(Vector);

				if (not mm::Math::IsNearlyZero(Distance))
				{
					RotSign = mm::Math::Sign(mm::Math::NormalizeRotation(mm::Math::ATan2(Vector.X / Distance, Vector.Z / Distance) - Rotations[0]));
				}
			}

			Positions[Size] = Positions[Size - 3] + mm::Quat::Rotate(mm::Quat::Yaw(Rotations[0]), BladePosOffset);
			Rotations[Size] = Rotations[Size - 3] + BladeRotOffset * RotSign;

			Size++;
		}
	}
}

void gmk::Form::Apply(float InSnapRange)
{
	for (uint32 i = 0; i < 3; ++i)
	{
		if (GfObjHandle DriverGameObjHandle = GfGameParty::GetHandleDriver(i))
		{
			GfObjSetup* GameObjSetup = GfObjUtil::GetSetup(DriverGameObjHandle);

			GameObjSetup->Position = Positions[i] + mm::Vec3(0.0f, InSnapRange * 0.5f, 0.0f);
			GameObjSetup->Rotation = mm::Vec3(0.0f, Rotations[i], 0.0f);

			mm::Vec3 SnapPos;

			if (fw::ColiQuery::GetSnapPos(GameObjSetup->Position, GameObjSetup->Position, InSnapRange))
			{
				GfSmallComObjWarp::Create(DriverGameObjHandle, GameObjSetup->Position, GameObjSetup->Rotation, false);
			}
		}

		if (GfObjHandle BladeGameObjHandle = GfGameParty::GetHandleBlade(i))
		{
			GfObjSetup* GameObjSetup = GfObjUtil::GetSetup(BladeGameObjHandle);

			GameObjSetup->Position = Positions[i + 3] + mm::Vec3(0.0f, InSnapRange * 0.5f, 0.0f);
			GameObjSetup->Rotation = mm::Vec3(0.0f, Rotations[i + 3], 0.0f);

			mm::Vec3 SnapPos;

			if (fw::ColiQuery::GetSnapPos(GameObjSetup->Position, GameObjSetup->Position, InSnapRange))
			{
				GfSmallComObjWarp::Create(BladeGameObjHandle, GameObjSetup->Position, GameObjSetup->Rotation, false);
			}
		}
	}
}

mm::Vec3 gmk::Form::GetPosition(uint32 InIndex) const
{
	return Positions[InIndex];
}

float gmk::Form::GetRotation(uint32 InIndex) const
{
	return Rotations[InIndex];
}

uint32 gmk::Form::GetSize() const
{
	return Size;
}
