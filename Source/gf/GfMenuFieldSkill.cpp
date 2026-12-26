#include "GfMenuFieldSkill.h"

#include "GfMenuCallContext.h"
#include "GfMenuObjFieldSkill.h"
#include "GfMenuObjUtil.h"

void GfMenuFieldSkill::PostUpdate(const fw::UpdateInfo& InUpdateInfo)
{
	if (not This)
	{
		return;
	}

	if (This->SkipCallContext and This->SkipCallContext->IsActive())
	{
		GfMenuCallContextResult CallResult;

		if (This->SkipCallContext->PopResult(CallResult) and CallResult.Value1 == 2)
		{
			This->bSkip = true;
		}
	}

	This->StateMachine.Update(InUpdateInfo);
}

void GfMenuFieldSkill::Start(const GfMenuFieldSkillParams& InParams)
{
	if (not IsRunning())
	{
		if (InParams.bTotal or not InParams.BladeSkills.IsEmpty())
		{
			This->Params = InParams;
			This->bSkip = false;

			This->StateMachine.SetState(GfMenuFieldSkillStateType_Start);

			GfMenuObjFieldSkill::SetReferenceBladeId(0);
		}
	}
}

bool GfMenuFieldSkill::IsRunning()
{
	return This->StateMachine.GetState() != GfMenuFieldSkillStateType_Idle;
}

GfMenuFieldSkill::GfMenuFieldSkill()
	: StateMachine(GfMem_Program)
{
	SkipCallContext <<= GfMenuCallContext::Create(MM_TAG_CALL());

	StateMachine.BeginSetup(This, GfMenuFieldSkillStateType_COUNT);
	StateMachine.AddState<StateIdle>(GfMenuFieldSkillStateType_Idle);
	StateMachine.AddState<StateStart>(GfMenuFieldSkillStateType_Start);
	StateMachine.AddState<StateDispInfo>(GfMenuFieldSkillStateType_DispInfo);
	StateMachine.AddState<StateDispTotal>(GfMenuFieldSkillStateType_DispTotal);
	StateMachine.AddState<StateWait>(GfMenuFieldSkillStateType_Wait);
	StateMachine.AddState<StateTotalNext>(GfMenuFieldSkillStateType_TotalNext);
	StateMachine.AddState<StateDispResult>(GfMenuFieldSkillStateType_DispResult);
	StateMachine.AddState<StateSkip>(GfMenuFieldSkillStateType_Skip);
	StateMachine.AddState<StateQuit>(GfMenuFieldSkillStateType_Quit);
	StateMachine.EndSetup();
	StateMachine.SetState(GfMenuFieldSkillStateType_Idle);
}

GfMenuFieldSkill::~GfMenuFieldSkill()
{
}

void GfMenuFieldSkill::StateStart::OnEnter(GfMenuFieldSkill* InContext, GfMenuFieldSkillStateBase* InPrevState)
{
	InContext->SkipCallContext->Reset();

	GfMenuObjFieldSkill::AttachSkip(InContext->SkipCallContext);

	InContext->RequiredSkillIndex = 0;
}

void GfMenuFieldSkill::StateStart::OnUpdate(GfMenuFieldSkill* InContext, const fw::UpdateInfo& InUpdateContext)
{
	if (InContext->Params.bTotal)
	{
		SwitchState(GfMenuFieldSkillStateType_DispTotal);
	}
	else
	{
		SwitchState(GfMenuFieldSkillStateType_DispInfo);
	}
}

void GfMenuFieldSkill::StateDispInfo::OnEnter(GfMenuFieldSkill* InContext, GfMenuFieldSkillStateBase* InPrevState)
{
	if (not InContext->bSkip)
	{
		InContext->DispSkillInfos.Clear();

		const GfMenuFieldSkillBladeSkillInfo& BladeSkillInfo = InContext->Params.BladeSkills[0];
		GfMenuCallContext* CallContext = GfMenuCallContext::Create(MM_TAG_CALL());
		GfMenuFieldSkillSingleParams OpenParams;

		OpenParams.FieldSkillInfo.Id = BladeSkillInfo.FieldSkillId;
		OpenParams.FieldSkillInfo.Level = BladeSkillInfo.FieldSkillLevel;
		OpenParams.BladeId = BladeSkillInfo.BladeId;

		GfMenuObjFieldSkill::OpenSingle(CallContext, OpenParams);

		uint8 Index = NO_INDEX;

		if (InContext->Params.bTotal)
		{
			for (uint32 i = 0; i < InContext->Params.RequiredSkills.GetSize(); ++i)
			{
				if (InContext->Params.RequiredSkills[i].FieldSkillId == BladeSkillInfo.FieldSkillId)
				{
					Index = i;

					break;
				}
			}

			This->RequiredSkillIndex = Index;
		}

		GfMenuFieldSkillDispSkillInfo& DispSkillInfo = InContext->DispSkillInfos.Add();

		DispSkillInfo.RequiredSkillIndex = Index;
		DispSkillInfo.SkillLevel = BladeSkillInfo.FieldSkillLevel;
		DispSkillInfo.CallContext <<= CallContext;

		InContext->Params.BladeSkills.RemoveAt(0);
	}

	bSkip = InContext->bSkip;
}

void GfMenuFieldSkill::StateDispInfo::OnUpdate(GfMenuFieldSkill* InContext, const fw::UpdateInfo& InUpdateContext)
{
	if (bSkip)
	{
		InContext->DispSkillInfos.Clear();

		SwitchState(GfMenuFieldSkillStateType_Skip);

		return;
	}

	for (auto Iter = InContext->DispSkillInfos.Iter(); Iter; ++Iter)
	{
		GfMenuFieldSkillDispSkillInfo& DispSkillInfo = *Iter;

		if (DispSkillInfo.RequiredSkillIndex != NO_INDEX)
		{
			GfMenuCallContextResult CallResult;

			if (DispSkillInfo.CallContext->PopResult(CallResult) and CallResult.Value1 == 1)
			{
				GfMenuObjFieldSkill::AddTotalSkillLevel(DispSkillInfo.RequiredSkillIndex, DispSkillInfo.SkillLevel);
			}
		}

		if (DispSkillInfo.CallContext->IsTerm())
		{
			bool bNext = false;

			if (not InContext->Params.BladeSkills.IsEmpty())
			{
				if (InContext->Params.bTotal)
				{
					uint8 Index = NO_INDEX;
					const GfMenuFieldSkillBladeSkillInfo& BladeSkillInfo = InContext->Params.BladeSkills[0];

					for (uint32 i = 0; i < InContext->Params.RequiredSkills.GetSize(); ++i)
					{
						if (InContext->Params.RequiredSkills[i].FieldSkillId == BladeSkillInfo.FieldSkillId)
						{
							Index = i;

							break;
						}
					}

					if (Index == This->RequiredSkillIndex)
					{
						bNext = true;
					}
				}
				else
				{
					bNext = true;
				}
			}

			if (bNext)
			{
				if (InContext->bSkip)
				{
					InContext->DispSkillInfos.Clear();

					SwitchState(GfMenuFieldSkillStateType_Skip);

					return;
				}

				const GfMenuFieldSkillBladeSkillInfo& BladeSkillInfo = InContext->Params.BladeSkills[0];

				DispSkillInfo.CallContext->Reset();
				DispSkillInfo.SkillLevel = BladeSkillInfo.FieldSkillLevel;

				if (InContext->Params.bTotal)
				{
					uint8 Index = NO_INDEX;

					for (uint32 i = 0; i < InContext->Params.RequiredSkills.GetSize(); ++i)
					{
						if (InContext->Params.RequiredSkills[i].FieldSkillId == BladeSkillInfo.FieldSkillId)
						{
							Index = i;

							break;
						}
					}

					DispSkillInfo.RequiredSkillIndex = Index;
				}

				GfMenuFieldSkillSingleParams OpenParams;

				OpenParams.FieldSkillInfo.Id = BladeSkillInfo.FieldSkillId;
				OpenParams.FieldSkillInfo.Level = BladeSkillInfo.FieldSkillLevel;
				OpenParams.BladeId = BladeSkillInfo.BladeId;

				GfMenuObjFieldSkill::OpenSingle(DispSkillInfo.CallContext, OpenParams);

				InContext->Params.BladeSkills.RemoveAt(0);
			}
			else
			{
				Iter.RemoveCurrent();
			}
		}
	}

	if (InContext->DispSkillInfos.IsEmpty())
	{
		if (InContext->Params.bTotal)
		{
			InContext->RequiredSkillIndex++;
			InContext->WaitRemaining = ml::TimeToFrame(GfMenuObjUtil::GetMenuParams()->FadeTimeFS);
			InContext->WaitStateType = GfMenuFieldSkillStateType_TotalNext;

			SwitchState(GfMenuFieldSkillStateType_Wait);
		}
		else
		{
			SwitchState(GfMenuFieldSkillStateType_Quit);
		}
	}
}

void GfMenuFieldSkill::StateDispTotal::OnEnter(GfMenuFieldSkill* InContext, GfMenuFieldSkillStateBase* InPrevState)
{
	InContext->TotalCallContext <<= GfMenuCallContext::Create(MM_TAG_CALL());

	GfMenuFieldSkillTotalParams OpenParams;

	OpenParams.FieldSkillSettingId = InContext->Params.FieldSkillSettingId;
	OpenParams.bEmpty = InContext->Params.BladeSkills.IsEmpty();

	for (const GfMenuFieldSkillSkillInfo& SkillInfo : InContext->Params.RequiredSkills)
	{
		OpenParams.FieldSkillInfos.Add(GfMenuFieldSkillInfo(SkillInfo.FieldSkillId, SkillInfo.FieldSkillLevel));
	}

	GfMenuObjFieldSkill::OpenTotal(InContext->TotalCallContext, OpenParams);
}

void GfMenuFieldSkill::StateDispTotal::OnUpdate(GfMenuFieldSkill* InContext, const fw::UpdateInfo& InUpdateContext)
{
	if (not InContext->TotalCallContext)
	{
		SwitchState(GfMenuFieldSkillStateType_DispInfo);

		return;
	}

	GfMenuCallContextResult CallResult;

	if (InContext->TotalCallContext->PopResult(CallResult) and CallResult.Value1 == 1)
	{
		if (InContext->Params.BladeSkills.IsEmpty())
		{
			SwitchState(GfMenuFieldSkillStateType_DispResult);
		}
		else
		{
			GfMenuObjFieldSkill::SetSkipInput(InContext->SkipCallContext, true);

			SwitchState(GfMenuFieldSkillStateType_DispInfo);
		}
	}
}

void GfMenuFieldSkill::StateWait::OnLeave(GfMenuFieldSkill* InContext, GfMenuFieldSkillStateBase* InNextState)
{
	InContext->WaitRemaining = 0.0f;
}

void GfMenuFieldSkill::StateWait::OnUpdate(GfMenuFieldSkill* InContext, const fw::UpdateInfo& InUpdateContext)
{
	if (InContext->WaitRemaining > 0.0f)
	{
		InContext->WaitRemaining -= ml::TimeToFrame(InUpdateContext.ElapsedRealTime);
	}

	if (InContext->WaitRemaining <= 0.0f or InContext->bSkip)
	{
		if (InContext->bSkip and InContext->WaitStateType != GfMenuFieldSkillStateType_TotalNext)
		{
			SwitchState(GfMenuFieldSkillStateType_Skip);
		}
		else
		{
			SwitchState(InContext->WaitStateType);
		}
	}
}

void GfMenuFieldSkill::StateTotalNext::OnUpdate(GfMenuFieldSkill* InContext, const fw::UpdateInfo& InUpdateContext)
{
	if (not InContext->Params.BladeSkills.IsEmpty() and InContext->RequiredSkillIndex < 2)
	{
		InContext->WaitRemaining = ml::TimeToFrame(GfMenuObjUtil::GetMenuParams()->FadeTimeFS);
		InContext->WaitStateType = GfMenuFieldSkillStateType_DispInfo;

		SwitchState(GfMenuFieldSkillStateType_Wait);
	}
	else
	{
		SwitchState(GfMenuFieldSkillStateType_DispResult);
	}
}

void GfMenuFieldSkill::StateDispResult::OnEnter(GfMenuFieldSkill* InContext, GfMenuFieldSkillStateBase* InPrevState)
{
	InContext->ResultCallContext <<= GfMenuCallContext::Create(MM_TAG_CALL());

	GfMenuFieldSkillResultParams OpenParams;

	if (InContext->Params.bFailed)
	{
		OpenParams.bFailed = true;
	}
	else
	{
		OpenParams.bFailed = false;
	}

	OpenParams.FieldSkillSettingId = InContext->Params.FieldSkillSettingId;

	GfMenuObjFieldSkill::OpenResult(InContext->ResultCallContext, OpenParams);

	bWaitTerm = false;
	Elapsed = 0.0f;
}

void GfMenuFieldSkill::StateDispResult::OnLeave(GfMenuFieldSkill* InContext, GfMenuFieldSkillStateBase* InNextState)
{
	mm::SafeRelease(InContext->TotalCallContext);
	mm::SafeRelease(InContext->ResultCallContext);
}

void GfMenuFieldSkill::StateDispResult::OnUpdate(GfMenuFieldSkill* InContext, const fw::UpdateInfo& InUpdateContext)
{
	if (bWaitTerm)
	{
		if (InContext->ResultCallContext->IsTerm())
		{
			mm::SafeRelease(InContext->ResultCallContext);

			SwitchState(GfMenuFieldSkillStateType_Quit);
		}
	}
	else
	{
		Elapsed += InUpdateContext.ElapsedGameTime;

		if (Elapsed > 2.0f)
		{
			GfMenuObjFieldSkill::CloseResult(InContext->ResultCallContext);

			if (InContext->TotalCallContext)
			{
				GfMenuObjFieldSkill::CloseTotal(InContext->TotalCallContext);
			}

			if (InContext->Params.bFailed)
			{
				GfMenuObjFieldSkill::UndoTotalSkillLevel(0);
				GfMenuObjFieldSkill::UndoTotalSkillLevel(1);
			}

			bWaitTerm = true;
		}
	}
}

void GfMenuFieldSkill::StateSkip::OnEnter(GfMenuFieldSkill* InContext, GfMenuFieldSkillStateBase* InPrevState)
{
	WaitRemaining = 0.0f;
}

void GfMenuFieldSkill::StateSkip::OnUpdate(GfMenuFieldSkill* InContext, const fw::UpdateInfo& InUpdateContext)
{
	if (WaitRemaining > 0.0f)
	{
		WaitRemaining -= ml::TimeToFrame(InUpdateContext.ElapsedRealTime);

		if (WaitRemaining <= 0.0f)
		{
			InContext->RequiredSkillIndex++;
		}
	}
	else if (InContext->Params.bTotal and InContext->RequiredSkillIndex < 2)
	{
		uint32 SkilLevel = 0;

		for (uint32 i = 0; i < InContext->Params.BladeSkills.GetSize(); ++i)
		{
			const GfMenuFieldSkillBladeSkillInfo& BladeSkillInfo = InContext->Params.BladeSkills[i];
			uint8 Index = NO_INDEX;

			for (uint32 j = 0; j < InContext->Params.RequiredSkills.GetSize(); ++j)
			{
				if (InContext->Params.RequiredSkills[j].FieldSkillId == BladeSkillInfo.FieldSkillId)
				{
					Index = j;

					break;
				}
			}

			if (Index == InContext->RequiredSkillIndex)
			{
				SkilLevel += BladeSkillInfo.FieldSkillLevel;
			}
		}

		if (SkilLevel > 0)
		{
			GfMenuObjFieldSkill::AddTotalSkillLevel(InContext->RequiredSkillIndex, SkilLevel);

			WaitRemaining = 15.0f;
		}
		else
		{
			InContext->RequiredSkillIndex++;
		}
	}
	else
	{
		SwitchState(GfMenuFieldSkillStateType_DispResult);
	}
}

void GfMenuFieldSkill::StateQuit::OnEnter(GfMenuFieldSkill* InContext, GfMenuFieldSkillStateBase* InPrevState)
{
	InContext->ResultCallContext <<= GfMenuCallContext::Create(MM_TAG_CALL());

	GfMenuObjFieldSkill::Close(InContext->ResultCallContext);
}

void GfMenuFieldSkill::StateQuit::OnLeave(GfMenuFieldSkill* InContext, GfMenuFieldSkillStateBase* InNextState)
{
	mm::SafeRelease(InContext->ResultCallContext);
}

void GfMenuFieldSkill::StateQuit::OnUpdate(GfMenuFieldSkill* InContext, const fw::UpdateInfo& InUpdateContext)
{
	if (not InContext->ResultCallContext or InContext->ResultCallContext->IsTerm())
	{
		SwitchState(GfMenuFieldSkillStateType_Idle);
	}
}
