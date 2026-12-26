#include "ObjActDef.h"

#include "Manager.h"
#include "ObjBinary.h"

#include "mm/PackedBufferBuilder.h"

void layer::ObjActDef::ReserveActWork(mm::PackedBufferBuilder& InBuilder, const layer::bin::ActionData* BinData)
{
	InBuilder.Reserve<layer::ObjActWork>();
}

layer::ObjActDef::ObjActDef()
{
}

layer::ObjActDef::~ObjActDef()
{
}

void layer::ObjActDef::CreateActWork(mm::PackedBufferBuilder& InBuilder, const layer::bin::ActionData* InBinData)
{
	ActWork = InBuilder.Add<layer::ObjActWork>();
	ActWork->BinData = InBinData;
	ActWork->BinActions = mm::Mem::Offset<const layer::bin::Action>(InBinData, InBinData->ActionsOffset);
	ActWork->ActionCount = InBinData->ActionCount;

	if (InBinData->Flags & layer::bin::ActionDataFlag_AutoStart)
	{
		ActWork->ActionIndex = InBinData->StartActionIndex;

		UpdateActionStart();

		ObjFlags.Set(layer::ObjFlag_Action);
	}
}

void layer::ObjActDef::UpdateAction()
{
	if (not ActWork)
	{
		return;
	}

	if (UpdateFlags_Dbl[layer::DblNow].Test(layer::ObjUpdateFlag_ActionEnable))
	{
		ActWork->ActionIndex = PendingActionIndex_Dbl[layer::DblNow];

		if (ActWork->ActionIndex >= ActWork->ActionCount)
		{
			ObjFlags.Clear(layer::ObjFlag_Action);
		}
		else
		{
			UpdateActionStart();

			ObjFlags.Set(layer::ObjFlag_Action);
		}
	}
	else if (UpdateFlags_Dbl[layer::DblNow].Test(layer::ObjUpdateFlag_ActionDisable))
	{
		ObjFlags.Clear(layer::ObjFlag_Action);
	}

	if (ObjFlags.Test(layer::ObjFlag_Action))
	{
		float ElapsedTime;

		if (ObjFlags.Test(layer::ObjFlag_ActionPause))
		{
			ElapsedTime = 0.0f;
		}
		else
		{
			ElapsedTime = layer::Manager::Get().GetFrameTime() * ControlSpeed;
		}

		ActWork->DeltaTime = ElapsedTime;

		if (ElapsedTime <= 0.0001f)
		{
			ActWork->FramesPerSecond = 0.0f;
		}
		else
		{
			ActWork->FramesPerSecond = 1.0f / ElapsedTime;
		}

		static mm::MemberFunction<bool(layer::ObjActDef::*)(const void*&)> FunctionTable[] =
		{
			&layer::ObjActDef::ActionCommand_None,
			&layer::ObjActDef::ActionCommand_Icon,
			&layer::ObjActDef::ActionCommand_IconAnim,
			&layer::ObjActDef::ActionCommand_Position,
			&layer::ObjActDef::ActionCommand_Rotation,
			&layer::ObjActDef::ActionCommand_Scale,
			&layer::ObjActDef::ActionCommand_RotationAdd,
			&layer::ObjActDef::ActionCommand_ColorMul,
			&layer::ObjActDef::ActionCommand_ColorAdd,
			&layer::ObjActDef::ActionCommand_Priority,
			&layer::ObjActDef::ActionCommand_Wait,
			&layer::ObjActDef::ActionCommand_TimerSet,
			&layer::ObjActDef::ActionCommand_TimerReset,
			&layer::ObjActDef::ActionCommand_ControlSpeed,
		};

		const layer::bin::Action* BinAction = &ActWork->BinActions[ActWork->ActionIndex];
		bool bMoreCommands = false;
		const void* BinCommandStream = mm::Mem::Offset(ActWork->BinData, BinAction->DataOffset);

		for (uint32 i = 0; i < BinAction->CommandCount; ++i)
		{
			const layer::bin::ActionCommand* BinCommand = mm::Cast<layer::bin::ActionCommand>(BinCommandStream);

			bMoreCommands |= FunctionTable[BinCommand->Type](this, BinCommandStream);
		}

		UpdateActionEnd(bMoreCommands);

		if (ActWork->ElapsedTime > BinAction->Duration)
		{
			ActWork->ElapsedTime = BinAction->Duration;
		}

		if (ControlSpeed != 0.0f)
		{
			ActWork->ElapsedTime += ElapsedTime;
		}

		ActWork->Flags.Clear(layer::ObjActFlag_FirstUpdate);
	}
}

void layer::ObjActDef::UpdateActionStart()
{
	ActWork->Flags.Set(layer::ObjActFlag_FirstUpdate);
	ActWork->ElapsedTime = 0.0f;

	const layer::bin::Action* BinAction = &ActWork->BinActions[ActWork->ActionIndex];

	if (BinAction->Flags & layer::bin::ActionFlag_LoopEnable)
	{
		ObjFlags.Set(layer::ObjFlag_ActionLoop);
	}
	else if (BinAction->Flags & layer::bin::ActionFlag_LoopDisable)
	{
		ObjFlags.Clear(layer::ObjFlag_ActionLoop);
	}

	if (BinAction->Flags & layer::bin::ActionFlag_DispEnable)
	{
		ObjFlags.Set(layer::ObjFlag_Disp);
	}
	else if (BinAction->Flags & layer::bin::ActionFlag_DispDisable)
	{
		ObjFlags.Clear(layer::ObjFlag_Disp);
	}

	if (BinAction->Flags & layer::bin::ActionFlag_PauseEnable)
	{
		ObjFlags.Set(layer::ObjFlag_ActionPause);
	}
	else if (BinAction->Flags & layer::bin::ActionFlag_PauseDisable)
	{
		ObjFlags.Clear(layer::ObjFlag_ActionPause);
	}
}

void layer::ObjActDef::UpdateActionEnd(bool bInMoreCommands)
{
	if (ActWork->DeltaTime == 0.0f)
	{
		return;
	}

	const layer::bin::Action* BinAction = &ActWork->BinActions[ActWork->ActionIndex];

	static mm::MemberFunction<bool (layer::ObjActDef::*)(const layer::bin::Action*, bool)> FunctionTable[] =
	{
		&layer::ObjActDef::ActionEnd_Never,
		&layer::ObjActDef::ActionEnd_Command,
		&layer::ObjActDef::ActionEnd_Always,
	};

	if (FunctionTable[BinAction->EndType](this, BinAction, bInMoreCommands))
	{
		if (BinAction->Flags & layer::bin::ActionFlag_NextAction)
		{
			ActWork->ActionIndex = BinAction->NextActionIndex;

			UpdateActionStart();
		}
		else
		{
			ObjFlags.Clear(layer::ObjFlag_Action);
		}
	}
}

void layer::ObjActDef::StartAction(uint32 InActionIndex)
{
	UpdateFlags_Dbl[layer::DblNext].Set(layer::ObjUpdateFlag_ActionEnable);
	PendingActionIndex_Dbl[layer::DblNext] = InActionIndex;
}

void layer::ObjActDef::EndAction()
{
	UpdateFlags_Dbl[layer::DblNext].Set(layer::ObjUpdateFlag_ActionDisable);
}

void layer::ObjActDef::SetActionElapsedTime(float InTime)
{
	if (not IsRunning())
	{
		return;
	}

	ActWork->ElapsedTime = InTime;
}

bool layer::ObjActDef::ActionEnd_Never(const layer::bin::Action* InBinAction, bool bInMoreCommands)
{
	return false;
}

bool layer::ObjActDef::ActionEnd_Command(const layer::bin::Action* InBinAction, bool bInMoreCommands)
{
	return not bInMoreCommands;
}

bool layer::ObjActDef::ActionEnd_Always(const layer::bin::Action* InBinAction, bool bInMoreCommands)
{
	return true;
}

template <typename TType>
const TType* CommandStreamTake(const void*& InOutBinCommandStream, uint32 InCount = 1)
{
	const TType* Item = mm::Cast<TType>(InOutBinCommandStream);

	InOutBinCommandStream = mm::Mem::Offset(InOutBinCommandStream, InCount * sizeof(TType));

	return Item;
}

bool layer::ObjActDef::ActionCommand_None(const void*& InOutBinCommandStream)
{
	CommandStreamTake<layer::bin::ActionCommandNone>(InOutBinCommandStream);

	return false;
}

bool layer::ObjActDef::ActionCommand_Icon(const void*& InOutBinCommandStream)
{
	const layer::bin::ActionCommandIcon* Command = CommandStreamTake<layer::bin::ActionCommandIcon>(InOutBinCommandStream);

	IconIndex = Command->IconIndex;

	return false;
}

bool layer::ObjActDef::ActionCommand_IconAnim(const void*& InOutBinCommandStream)
{
	const layer::bin::ActionCommandIconAnim* Command = CommandStreamTake<layer::bin::ActionCommandIconAnim>(InOutBinCommandStream);
	const uint16* IconIndices = CommandStreamTake<uint16>(InOutBinCommandStream, Command->IconCount);

	if (ActWork->ElapsedTime < Command->EndTime)
	{
		IconIndex = IconIndices[mm::Math::Trunc(ActWork->ElapsedTime * Command->Speed)];

		return true;
	}
	else
	{
		IconIndex = IconIndices[Command->IconCount - 1];

		return false;
	}
}

bool layer::ObjActDef::ActionCommand_Position(const void*& InOutBinCommandStream)
{
	const layer::bin::ActionCommandPosition* Command = CommandStreamTake<layer::bin::ActionCommandPosition>(InOutBinCommandStream);

	if (ActWork->DeltaTime == 0.0f)
	{
		return true;
	}

	if (ActWork->ElapsedTime < Command->EndTime)
	{
		Transform.Position += (mm::Vec2(Command->Position) - Transform.Position) * mm::Math::Min(1.0f / ((Command->EndTime - ActWork->ElapsedTime) * ActWork->FramesPerSecond), 1.0f);
		PendingTransform_Dbl[0].Position = Transform.Position;
		PendingTransform_Dbl[1].Position = Transform.Position;

		return true;
	}
	else
	{
		Transform.Position = mm::Vec2(Command->Position);
		PendingTransform_Dbl[0].Position = Transform.Position;
		PendingTransform_Dbl[1].Position = Transform.Position;

		return false;
	}
}

bool layer::ObjActDef::ActionCommand_Rotation(const void*& InOutBinCommandStream)
{
	const layer::bin::ActionCommandRotation* Command = CommandStreamTake<layer::bin::ActionCommandRotation>(InOutBinCommandStream);

	if (ActWork->DeltaTime == 0.0f)
	{
		return true;
	}

	if (ActWork->ElapsedTime < Command->EndTime)
	{
		Transform.Rotation += (Command->Rotation - Transform.Rotation) * mm::Math::Min(1.0f / ((Command->EndTime - ActWork->ElapsedTime) * ActWork->FramesPerSecond), 1.0f);
		PendingTransform_Dbl[0].Rotation = Transform.Rotation;
		PendingTransform_Dbl[1].Rotation = Transform.Rotation;

		return true;
	}
	else
	{
		Transform.Rotation = Command->Rotation;
		PendingTransform_Dbl[0].Rotation = Transform.Rotation;
		PendingTransform_Dbl[1].Rotation = Transform.Rotation;

		return false;
	}
}

bool layer::ObjActDef::ActionCommand_Scale(const void*& InOutBinCommandStream)
{
	const layer::bin::ActionCommandScale* Command = CommandStreamTake<layer::bin::ActionCommandScale>(InOutBinCommandStream);

	if (ActWork->DeltaTime == 0.0f)
	{
		return true;
	}

	if (ActWork->ElapsedTime < Command->EndTime)
	{
		Transform.Scale += (mm::Vec2(Command->Scale) - Transform.Scale) * mm::Math::Min(1.0f / ((Command->EndTime - ActWork->ElapsedTime) * ActWork->FramesPerSecond), 1.0f);
		PendingTransform_Dbl[0].Scale = Transform.Scale;
		PendingTransform_Dbl[1].Scale = Transform.Scale;

		return true;
	}
	else
	{
		Transform.Scale = Command->Scale;
		PendingTransform_Dbl[0].Scale = Transform.Scale;
		PendingTransform_Dbl[1].Scale = Transform.Scale;

		return false;
	}
}

bool layer::ObjActDef::ActionCommand_RotationAdd(const void*& InOutBinCommandStream)
{
	const layer::bin::ActionCommandRotationAdd* Command = CommandStreamTake<layer::bin::ActionCommandRotationAdd>(InOutBinCommandStream);

	if (ActWork->DeltaTime == 0.0f)
	{
		return true;
	}

	Transform.Rotation = mm::Math::Fmod(Transform.Rotation + (Command->Speed * ActWork->DeltaTime), MM_PI2);
	PendingTransform_Dbl[0].Rotation = Transform.Rotation;
	PendingTransform_Dbl[1].Rotation = Transform.Rotation;

	return ActWork->ElapsedTime < Command->EndTime;
}

bool layer::ObjActDef::ActionCommand_ColorMul(const void*& InOutBinCommandStream)
{
	const layer::bin::ActionCommandColorMul* Command = CommandStreamTake<layer::bin::ActionCommandColorMul>(InOutBinCommandStream);

	if (ActWork->DeltaTime == 0.0f)
	{
		return true;
	}

	if (ActWork->ElapsedTime < Command->EndTime)
	{
		Color.Mul += (mm::Col4(Command->Color) - Color.Mul) * mm::Col4(mm::Math::Min(1.0f / ((Command->EndTime - ActWork->ElapsedTime) * ActWork->FramesPerSecond), 1.0f));
		PendingColor_Dbl[0].Mul = Color.Mul;
		PendingColor_Dbl[1].Mul = Color.Mul;

		return true;
	}
	else
	{
		Color.Mul = Command->Color;
		PendingColor_Dbl[0].Mul = Color.Mul;
		PendingColor_Dbl[1].Mul = Color.Mul;

		return false;
	}
}

bool layer::ObjActDef::ActionCommand_ColorAdd(const void*& InOutBinCommandStream)
{
	const layer::bin::ActionCommandColorAdd* Command = CommandStreamTake<layer::bin::ActionCommandColorAdd>(InOutBinCommandStream);

	if (ActWork->DeltaTime == 0.0f)
	{
		return true;
	}

	if (ActWork->ElapsedTime < Command->EndTime)
	{
		Color.Add += (mm::Col3(Command->Color) - Color.Add) * mm::Col3(mm::Math::Min(1.0f / ((Command->EndTime - ActWork->ElapsedTime) * ActWork->FramesPerSecond), 1.0f));
		PendingColor_Dbl[0].Add = Color.Add;
		PendingColor_Dbl[1].Add = Color.Add;

		return true;
	}
	else
	{
		Color.Add = Command->Color;
		PendingColor_Dbl[0].Add = Color.Add;
		PendingColor_Dbl[1].Add = Color.Add;

		return false;
	}
}

bool layer::ObjActDef::ActionCommand_Priority(const void*& InOutBinCommandStream)
{
	const layer::bin::ActionCommandPriority* Command = CommandStreamTake<layer::bin::ActionCommandPriority>(InOutBinCommandStream);

	Priority = Command->Priority;

	return false;
}

bool layer::ObjActDef::ActionCommand_Wait(const void*& InOutBinCommandStream)
{
	const layer::bin::ActionCommandWait* Command = CommandStreamTake<layer::bin::ActionCommandWait>(InOutBinCommandStream);

	return ActWork->ElapsedTime < Command->EndTime;
}

bool layer::ObjActDef::ActionCommand_TimerSet(const void*& InOutBinCommandStream)
{
	const layer::bin::ActionCommandTimerSet* Command = CommandStreamTake<layer::bin::ActionCommandTimerSet>(InOutBinCommandStream);

	layer::Timer& Timer = Timers[0];

	if (ActWork->Flags.Test(layer::ObjActFlag_FirstUpdate))
	{
		DefWork->ActionStartTime = Command->StartTime;
		DefWork->ActionEndTime = Command->EndTime;
	}

	Timer.Time = DefWork->ActionStartTime + (ActWork->ElapsedTime * DefWork->BinInfoData->FramesPerSecond);
	Timer.Frame = mm::Math::Trunc(Timer.Time);

	return Timer.Time < DefWork->ActionEndTime;
}

bool layer::ObjActDef::ActionCommand_TimerReset(const void*& InOutBinCommandStream)
{
	CommandStreamTake<layer::bin::ActionCommandTimerReset>(InOutBinCommandStream);

	for (uint32 i = 0; i < BinDefData->TimerCount; ++i)
	{
		Timers[i].Time = 0.0f;
		Timers[i].Frame = 0;
	}

	DefWork->ActionStartTime = 0.0f;
	DefWork->ActionEndTime = DefWork->BinInfoData->FrameCount;
	PrevActionTime = 0.0f;

	return false;
}

bool layer::ObjActDef::ActionCommand_ControlSpeed(const void*& InOutBinCommandStream)
{
	const layer::bin::ActionCommandControlSpeed* Command = CommandStreamTake<layer::bin::ActionCommandControlSpeed>(InOutBinCommandStream);

	PendingControlSpeed = Command->ControlSpeed;

	return false;
}

uint32 layer::ObjActDef::GetActionCount() const
{
	return ActWork->ActionCount;
}

uint32 layer::ObjActDef::GetActionID(uint32 InIndex)
{
	return ActWork->BinActions[InIndex].ID;
}

const char* layer::ObjActDef::GetActionName(uint32 InIndex) const
{
	const layer::bin::Action* BinAction = &ActWork->BinActions[InIndex];

	return mm::Mem::Offset<char>(ActWork->BinData, BinAction->DataOffset + BinAction->NameOffset);
}

float layer::ObjActDef::GetActionDuration(uint32 InIndex) const
{
	const layer::bin::Action* BinAction = &ActWork->BinActions[InIndex];

	return BinAction->Duration;
}

uint32 layer::ObjActDef::GetActionIndex() const
{
	if (ObjFlags.Test(layer::ObjFlag_Action))
	{
		return ActWork->ActionIndex;
	}
	else if (UpdateFlags_Dbl[layer::DblNow].Test(layer::ObjUpdateFlag_ActionEnable))
	{
		return PendingActionIndex_Dbl[layer::DblNow];
	}
	else
	{
		return NO_INDEX;
	}
}

float layer::ObjActDef::GetActionElapsedTime() const
{
	if (not IsRunning())
	{
		return 0.0f;
	}

	return ActWork->ElapsedTime;
}

bool layer::ObjActDef::IsActionData() const
{
	return ActWork != nullptr;
}

bool layer::ObjActDef::IsRunning() const
{
	if (ObjFlags.Test(layer::ObjFlag_Action))
	{
		return true;
	}

	return UpdateFlags_Dbl[layer::DblNow].Test(layer::ObjUpdateFlag_ActionEnable);
}
