#pragma once

#include "fw.h"

#include "mm/Function.h"
#include "mm/InlineString.h"
#include "mm/Map.h"

MM_NAMESPACE(fw)

class PadRelay
{
public:
	using ActionDelegate = mm::Delegate<void()>;
	using AxisDelegate = mm::Delegate<void(float)>;

	PadRelay();
	~PadRelay();
	void Update();
	void Bind(uint32 InResourceIndex, mm::MemHandle InMemHandle);
	void Unbind();
	void BindAction(const char* InName, const ActionDelegate& InDelegate);
	void BindAxis(const char* InName, const AxisDelegate& InDelegate);
	bool CheckAction(const fw::PadResEventAction& InAction) const;
	void InvokeAction(const fw::PadResEventActionInfo& InActionInfo);
	void InvokeAxis(const fw::PadResEventAxisInfo& InAxisInfo);

	template <typename TClass>
	void BindAction(const char* InName, TClass* InObject, void(TClass::* InFunction)())
	{
		BindAction(InName, ActionDelegate(InObject, InFunction));
	}

	template <typename TClass>
	void BindAxis(const char* InName, TClass* InObject, void(TClass::* InFunction)(float))
	{
		BindAxis(InName, AxisDelegate(InObject, InFunction));
	}

private:
	uint32 ResourceIndex = NO_INDEX;
	mm::Map<mm::Str32, ActionDelegate> ActionBindings;
	mm::Map<mm::Str32, AxisDelegate> AxisBindings;
};

MM_NAMESPACE_END()
