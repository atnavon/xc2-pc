#pragma once

#include "fw.h"

MM_NAMESPACE(fw)

struct Message
{
	Message(const fw::Message&) = delete;
	Message(const fw::Message&&) = delete;
	void operator =(const fw::Message&) = delete;
	void operator =(const fw::Message&&) = delete;

	explicit Message(uint32 InId)
		: Id(InId)
	{
	}

	template <C_Derived<fw::Message> TType>
	TType& As()
	{
		MM_ASSERT(Id == TType::MessageId);

		return *mm::BaseCast<TType>(this);
	}

	template <C_Derived<fw::Message> TType>
	const TType& As() const
	{
		MM_ASSERT(Id == TType::MessageId);

		return *mm::BaseCast<TType>(this);
	}

	template <C_Derived<fw::Message> TType>
	TType* TryAs()
	{
		if (not this or Id != TType::MessageId)
		{
			return nullptr;
		}

		return *mm::BaseCast<TType>(this);
	}

	template <C_Derived<fw::Message> TType>
	const TType* TryAs() const
	{
		if (not this or Id != TType::MessageId)
		{
			return nullptr;
		}

		return mm::BaseCast<TType>(this);
	}

	uint32 Id = 0;
};

#define FW_MSG_ID_DEF(value) static constexpr uint32 MessageId = value;

MM_NAMESPACE_END()
