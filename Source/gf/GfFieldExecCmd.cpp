#include "GfFieldExecCmd.h"

#include "GfComAsm.h"
#include "GfComEventAnim.h"
#include "GfObj.h"
#include "GfObjAcc.h"

#include "mm/RTTI.h"

MM_NAMESPACE(gf)

template <typename TComponentType>
GfFieldExecCmd<TComponentType>::GfFieldExecCmd()
{
}

template <typename TComponentType>
GfFieldExecCmd<TComponentType>::~GfFieldExecCmd()
{
}

template <typename TComponentType>
void GfFieldExecCmd<TComponentType>::Setup(const GfFieldExecCmdParams& InParams)
{
	Cleanup();

	Params = InParams;
}

template <typename TComponentType>
void GfFieldExecCmd<TComponentType>::Cleanup()
{
	bEnd = false;
	bEndNow = false;
	Elapsed = 0.0f;
	Params = GfFieldExecCmdParams();
}

template <typename TComponentType>
bool GfFieldExecCmd<TComponentType>::ExecCommand(TComponentType* InAnimationComponent, const char* InCommand)
{
	const char* AsmState = InAnimationComponent->GetState();

	if (not AsmState)
	{
		return false;
	}

	if (mm::String::Equals(AsmState + 1, InCommand + 1))
	{
		return true;
	}

	return InAnimationComponent->ExecCommand(InCommand);
}

template <typename TComponentType>
void GfFieldExecCmd<TComponentType>::Update(float InDeltaTime)
{
	bEndNow = false;

	if (IsEnd())
	{
		return;
	}

	if (GfObj* Obj = GfObjAcc(Params.ObjHandle).GetObj())
	{
		TComponentType* AnimationComponent = mm::RTTI::Cast<TComponentType>(Obj->GetAnimationComponent());

		if (Obj->GetModelComponent() and AnimationComponent)
		{
			bEnd = ExecCommand(AnimationComponent, Params.Command);
		}
		else
		{
			bEnd = true;
		}

		Elapsed += InDeltaTime;

		if (Elapsed > Params.Duration)
		{
			mm::Str32 State = Params.Command;

			State[0] = 'S';

			if (AnimationComponent)
			{
				AnimationComponent->SetState(State);
			}

			bEnd = true;
		}

		bEndNow = bEnd;
	}
	else
	{
		bEnd = false;
		bEndNow = false;
		Elapsed = 0.0f;
		Params = GfFieldExecCmdParams();
	}
}

template <typename TComponentType>
bool GfFieldExecCmd<TComponentType>::IsValid() const
{
	if (not Params.ObjHandle)
	{
		return false;
	}

	if (Params.Command.IsEmpty())
	{
		return false;
	}

	return true;
}

template <typename TComponentType>
bool GfFieldExecCmd<TComponentType>::IsEnd() const
{
	return not IsValid() or bEnd;
}

template <typename TComponentType>
bool GfFieldExecCmd<TComponentType>::IsEndNow() const
{
	return bEndNow;
}

template class GfFieldExecCmd<GfComAsm>;
template class GfFieldExecCmd<GfComEventAnim>;

MM_NAMESPACE_END()
