#pragma once

#include "mm.h"

MM_NAMESPACE(mm)

MM_FORWARD_TEMPLATE template <typename TType>
class AutoFreePtr
{
public:
	AutoFreePtr()
	{
	}

	explicit AutoFreePtr(mm::MemHandle InMemHandle, TType* InPtr)
		: Ptr(InPtr)
		, MemHandle(InMemHandle)
	{
	}

	AutoFreePtr(nullptr_t)
	{
	}

	AutoFreePtr(const AutoFreePtr&) = delete;

	template <C_Convertible<TType> TOtherType>
	AutoFreePtr(AutoFreePtr<TOtherType>&& InOther)
	{
		Ptr = InOther.Ptr;
		MemHandle = InOther.MemHandle;

		InOther.Ptr = nullptr;
		InOther.MemHandle = nullptr;
	}

	~AutoFreePtr()
	{
		mm::Free(MemHandle, Ptr);

#if MM_DEBUG
		Ptr = mm::BitCast<TType*>(0xDEADDEADDEADDEAD);
#endif
	}

	TType* Get() const
	{
		return Ptr;
	}

	AutoFreePtr& operator =(const AutoFreePtr&) = delete;

	AutoFreePtr& operator =(nullptr_t)
	{
		if (Ptr)
		{
			mm::Free(MemHandle, Ptr);

			Ptr = nullptr;
			MemHandle = nullptr;
		}

		return *this;
	}

	template <typename TOtherType> requires (C_Convertible<TType*, TOtherType*>)
	AutoFreePtr& operator =(AutoFreePtr<TOtherType>&& InOther)
	{
		if (Ptr == InOther.Ptr)
		{
			return *this;
		}

		mm::Free(MemHandle, Ptr);

		Ptr = InOther.Ptr;
		MemHandle = InOther.MemHandle;

		InOther.Ptr = nullptr;
		InOther.MemHandle = nullptr;

		return *this;
	}

	TType* operator ->() const
	{
		return Ptr;
	}

	operator TType* () const
	{
		return Ptr;
	}

private:
	TType* Ptr = nullptr;
	mm::MemHandle MemHandle;

	template <typename> friend class AutoFreePtr;
};

MM_NAMESPACE_END()
