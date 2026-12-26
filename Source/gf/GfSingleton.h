#pragma once

#include "gf.h"

#include "mm/PtrSingleton.h"

MM_NAMESPACE(gf)

template <typename TType>
class GfSingleton : public mm::PtrSingleton<TType>
{
public:
	static void Build()
	{
		mm::New<TType>(MM_TAG_ALLOC(GfMem_Initial));
	}

	static void Destroy()
	{
		mm::Delete(GfMem_Initial, mm::PtrSingleton<TType>::This);
	}
};

MM_NAMESPACE_END()
