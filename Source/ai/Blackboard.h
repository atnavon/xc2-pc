#pragma once

#include "ai.h"

#include "mm/RTTI.h"

MM_NAMESPACE(ai)

class Blackboard : public mm::NoCopy
{
public:
	MM_RTTI(ai::Blackboard);

	virtual ~Blackboard()
	{
	}

	template <typename TType>
	TType& As()
	{
		return *mm::RTTI::CastCheck<TType>(this);
	}

	template <typename TType>
	const TType& As() const
	{
		return *mm::RTTI::CastCheck<TType>(this);
	}
};

MM_NAMESPACE_END()
