#pragma once

#include "mm.h"

MM_NAMESPACE(mm)

MM_FORWARD_TEMPLATE template <typename TType>
class PtrSingleton : public NoCopy
{
public:
	PtrSingleton()
	{
		MM_ASSERT(not This);

		This = mm::BaseCast<TType>(this);
	}

	virtual ~PtrSingleton()
	{
		MM_ASSERT(This == this);

		This = nullptr;
	}

	static TType* GetPtr()
	{
		return This;
	}

	static TType& Get()
	{
		MM_ASSERT(This);

		return *This;
	}

protected:
	static inline TType* This = nullptr;
};

MM_NAMESPACE_END()
