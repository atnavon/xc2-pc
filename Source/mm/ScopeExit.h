#pragma once

#include "mm.h"

MM_NAMESPACE(mm)

template <C_Invocable<void> TFunction>
class ScopeExit
{
public:
	explicit ScopeExit(TFunction&& InFunction)
		: Function(mm::Forward<TFunction>(InFunction))
	{
	}

	~ScopeExit()
	{
		if (bArmed)
		{
			Function();
		}
	}

	void Disarm()
	{
		bArmed = false;
	}

	ScopeExit(const ScopeExit&) = delete;
	ScopeExit& operator=(const ScopeExit&) = delete;

private:
	TFunction Function;
	bool bArmed = true;
};

#define MM_SCOPE_EXIT(function) auto _ = mm::ScopeExit(function);

MM_NAMESPACE_END()
