#pragma once

#include "ai.h"

MM_NAMESPACE(ai)

template <typename TBaseType, C_Enum TEnumType, typename TContextType, typename TUpdateContextType, typename TEventContextType>
class State : public mm::NoCopy
{
public:
	using BaseType = TBaseType;
	using EnumType = TEnumType;
	using ContextType = TContextType;
	using UpdateContextType = TUpdateContextType;
	using EventContextType = TEventContextType;

	virtual ~State() = default;

	virtual void OnEnter(TContextType InContext, TBaseType* InPrevState)
	{
	}

	virtual void OnLeave(TContextType InContext, TBaseType* InNextState)
	{
	}

	virtual void OnUpdate(TContextType InContext, TUpdateContextType InUpdateContext)
	{
	}

	virtual bool OnEvent(TContextType InContext, TEventContextType InEventContext)
	{
		return false;
	}

	void SwitchState(TEnumType InType)
	{
		MM_ASSERT(SwitchType == -1);

		SwitchType = InType;
	}

	MM_FORCEINLINE TEnumType GetType()
	{
		return Type;
	}

	MM_FORCEINLINE bool Is(TEnumType InType) const
	{
		return Type == InType;
	}

	MM_FORCEINLINE bool IsChild(TEnumType InType) const
	{
		if (Is(InType))
		{
			return true;
		}

		const TBaseType* IterState = Parent;

		while (IterState)
		{
			if (IterState->Is(InType))
			{
				return true;
			}

			IterState = IterState->Parent;
		}

		return false;
	}

	MM_FORCEINLINE bool IsSwitch() const
	{
		return SwitchType != -1;
	}

protected:
	TEnumType Type = TEnumType(-1);
	TEnumType SwitchType = TEnumType(-1);
	TBaseType* Parent = nullptr;

	friend class Fsm<TBaseType>;
	friend class Hfsm<TBaseType>;
};

MM_NAMESPACE_END()
