#include "EffectNotifyPack.h"

#include "EffectResNotify.h"

#include "anm/AsmCommon.h"
#include "anm/AsmData.h"
#include "anm/AsmStateData.h"

fw::EffectNotifyPack* fw::EffectNotifyPack::Create(const fw::EffectNotifyPackParams& InParams)
{
	fw::EffectNotifyPack* Pack = mm::New<fw::EffectNotifyPack>(MM_TAG_ALLOC(InParams.MemHandle), InParams.MemHandle);

	Pack->Notifies.Initialize(InParams.MemHandle);

	uint32 TotalCount = 0;

	for (const fw::EffectNotifyTable& Table : InParams.Tables)
	{
		if (Table.Data)
		{
			TotalCount += Table.Size / sizeof(fw::EffectResNotify);
		}
	}

	Pack->Notifies.Expand(TotalCount);

	for (const fw::EffectNotifyTable& Table : InParams.Tables)
	{
		if (Table.Data)
		{
			uint32 Count = Table.Size / sizeof(fw::EffectResNotify);

			for (uint32 i = 0; i < Count; ++i)
			{
				fw::EffectResNotify* ResNotify = mm::Mem::Offset<fw::EffectResNotify>(Table.Data, 0, i);
				fw::EffectNotify& EffectInfo = Pack->Notifies.Add();

				EffectInfo.StartStateName = ResNotify->StartStateName;
				EffectInfo.StartFrame = ResNotify->StartFrame;
				EffectInfo.EndStateName = ResNotify->EndStateName;
				EffectInfo.EndFrame = ResNotify->EndFrame;
				EffectInfo.Duration = ResNotify->Duration;
				EffectInfo.EffectName = ResNotify->EffectName;
				EffectInfo.BoneName = ResNotify->BoneName;
				EffectInfo.Position = ResNotify->Position;
				EffectInfo.Rotation.X = mm::Math::DegToRad(ResNotify->Rotation.x);
				EffectInfo.Rotation.Y = mm::Math::DegToRad(ResNotify->Rotation.y);
				EffectInfo.Rotation.Z = mm::Math::DegToRad(ResNotify->Rotation.z);
				EffectInfo.Scale = ResNotify->Scale;
				EffectInfo.bGlobalPosition = ResNotify->bGlobalPosition;
				EffectInfo.bGlobalRotation = ResNotify->bGlobalRotation;
				EffectInfo.bGlobalScale = ResNotify->bGlobalScale;
				EffectInfo.bGlobalSpeed = ResNotify->bGlobalSpeed;
				EffectInfo.bWeaponAlpha = ResNotify->bWeaponAlpha;
				EffectInfo.bCancelable = ResNotify->bCancelable;
				EffectInfo.Tag = ResNotify->Tag;
				EffectInfo.WeaponTrailIndex = ResNotify->WeaponTrailIndex;
				EffectInfo.AttachType = ResNotify->AttachType;

				if (not EffectInfo.StartStateName.IsEmpty() and EffectInfo.EndStateName.IsEmpty())
				{
					EffectInfo.EndStateName = EffectInfo.StartStateName;
				}

				if (EffectInfo.StartStateName.EndsWith("_00") or EffectInfo.StartStateName.EndsWith("_01") or EffectInfo.StartStateName.EndsWith("_02"))
				{
					EffectInfo.BaseStateName = EffectInfo.StartStateName.Substring(0, EffectInfo.StartStateName.GetLength() - 3);
				}

				if (EffectInfo.StartStateName.Contains("<SETUP>"))
				{
					EffectInfo.Type = fw::EffectNotifyType_Setup;
				}
				else if (EffectInfo.StartStateName.Contains("<COMBAT>"))
				{
					EffectInfo.Type = fw::EffectNotifyType_Combat;
				}
				else if (EffectInfo.StartStateName.Contains("<WPN_CHANGE>"))
				{
					EffectInfo.Type = fw::EffectNotifyType_WeaponChange;
				}
				else if (EffectInfo.StartStateName.Contains("<FOOTSTEP>"))
				{
					EffectInfo.Type = fw::EffectNotifyType_Footstep;
				}
				else if (EffectInfo.StartStateName.Contains("<PROG_HIT>"))
				{
					EffectInfo.Type = fw::EffectNotifyType_ProgHit;
				}
				else if (EffectInfo.StartStateName.Contains("<PROG_BUFF>"))
				{
					EffectInfo.Type = fw::EffectNotifyType_ProgBuff;
				}
				else if (not EffectInfo.StartStateName.IsEmpty() and EffectInfo.EndFrame == -1.0f)
				{
					EffectInfo.Type = fw::EffectNotifyType_EnterLeave;
				}
				else if (EffectInfo.EndStateName.Contains("<END>"))
				{
					EffectInfo.Type = fw::EffectNotifyType_FrameStartEndLeave;
					EffectInfo.EndStateName = EffectInfo.StartStateName;
				}
				else
				{
					EffectInfo.Type = fw::EffectNotifyType_FrameStartEnd;
				}
			}
		}
	}

	return Pack;
}

fw::EffectNotifyPack::EffectNotifyPack(mm::MemHandle InMemHandle)
	: mm::RefObj(InMemHandle)
{
}

fw::EffectNotifyPack::~EffectNotifyPack()
{
}

void fw::EffectNotifyPack::RegisterNotifies(anm::AsmData* InAsmData, uint32 InLayerIndex, const char* InName)
{
	for (fw::EffectNotify& EffectNotify : Notifies)
	{
		anm::AsmNotify Notify;

		Notify.Name = InName;
		Notify.DataType = anm::AsmNotifyDataType_Custom;
		Notify.Data.Custom = &EffectNotify;

		anm::AsmStateData* StartState = InAsmData->FindStateData(EffectNotify.StartStateName);
		float StartFrameCount = 3000.0f;

		if (StartState and not StartState->GetClips().IsEmpty())
		{
			StartFrameCount = StartState->GetClips()[StartState->GetClips().GetSize() - 1].GetDuration() * ml::FRAME_RATE;
		}

		StartFrameCount = mm::Math::Round(StartFrameCount) - 0.1f;

		anm::AsmStateData* EndState = InAsmData->FindStateData(EffectNotify.EndStateName);
		float EndFrameCount = 3000.0f;

		if (EndState and not EndState->GetClips().IsEmpty())
		{
			EndFrameCount = EndState->GetClips()[EndState->GetClips().GetSize() - 1].GetDuration() * ml::FRAME_RATE;
		}

		EndFrameCount = mm::Math::Round(EndFrameCount) - 0.1f;

		switch (EffectNotify.Type)
		{
			case fw::EffectNotifyType_Frame:
			{
				if (EffectNotify.StartFrame == -1.0f)
				{
					InAsmData->SetEnterNotify(InLayerIndex, EffectNotify.StartStateName, Notify);
				}
				else
				{
					InAsmData->SetFrameNotify(InLayerIndex, EffectNotify.StartStateName, EffectNotify.StartFrame, Notify);
				}

				break;
			}
			case fw::EffectNotifyType_EnterLeave:
			{
				InAsmData->SetEnterNotify(InLayerIndex, EffectNotify.StartStateName, Notify);

				if (not EffectNotify.BaseStateName.IsEmpty() and EffectNotify.BaseStateName != EffectNotify.StartStateName)
				{
					InAsmData->SetLeaveNotify(InLayerIndex, mm::Str64::Format("%s_%02d", EffectNotify.BaseStateName, 0), Notify);
					InAsmData->SetLeaveNotify(InLayerIndex, mm::Str64::Format("%s_%02d", EffectNotify.BaseStateName, 1), Notify);
					InAsmData->SetLeaveNotify(InLayerIndex, mm::Str64::Format("%s_%02d", EffectNotify.BaseStateName, 2), Notify);
				}
				else
				{
					InAsmData->SetLeaveNotify(InLayerIndex, EffectNotify.StartStateName, Notify);
				}

				break;
			}
			case fw::EffectNotifyType_FrameStartEnd:
			{
				EffectNotify.StartFrame = mm::Math::Min(EffectNotify.StartFrame, StartFrameCount);

				InAsmData->SetFrameNotify(InLayerIndex, EffectNotify.StartStateName, EffectNotify.StartFrame, Notify);

				EffectNotify.EndFrame = mm::Math::Min(EffectNotify.EndFrame, EndFrameCount);

				if (EffectNotify.StartStateName != EffectNotify.EndStateName or EffectNotify.EndFrame > 0.0f)
				{
					InAsmData->SetFrameNotify(InLayerIndex, EffectNotify.EndStateName, EffectNotify.EndFrame, Notify);
				}
				else
				{
					EffectNotify.Type = fw::EffectNotifyType_Frame;
				}

				break;
			}
			case fw::EffectNotifyType_FrameStartEndLeave:
			{
				EffectNotify.StartFrame = mm::Math::Min(EffectNotify.StartFrame, StartFrameCount);

				InAsmData->SetFrameNotify(InLayerIndex, EffectNotify.StartStateName, EffectNotify.StartFrame, Notify);

				EffectNotify.EndFrame = mm::Math::Min(EffectNotify.EndFrame, EndFrameCount);

				if (EffectNotify.StartStateName != EffectNotify.EndStateName or EffectNotify.EndFrame > 0.0f)
				{
					InAsmData->SetFrameNotify(InLayerIndex, EffectNotify.EndStateName, EffectNotify.EndFrame, Notify);
				}
				else
				{
					EffectNotify.Type = fw::EffectNotifyType_Frame;
				}

				InAsmData->SetLeaveNotify(InLayerIndex, EffectNotify.StartStateName, Notify);

				break;
			}
		}
	}

	InAsmData->SortNotifies(InLayerIndex);
}

const mm::Vector<fw::EffectNotify>& fw::EffectNotifyPack::GetNotifies() const
{
	return Notifies;
}
