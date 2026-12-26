#pragma once

#include "mm.h"

MM_NAMESPACE(mm)

MM_FORWARD_TEMPLATE template <typename TType>
class Singleton : public NoCopy
{
public:
	Singleton()
	{
	}

	virtual ~Singleton()
	{
	}

	static TType* GetPtr()
	{
		return &This;
	}

	static TType& Get()
	{
		return This;
	}

protected:
	static TType This;
};

template<typename T>
T mm::Singleton<T>::This;

MM_NAMESPACE_END()
