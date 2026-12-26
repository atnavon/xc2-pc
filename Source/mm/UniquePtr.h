#pragma once

#include "mm.h"

MM_NAMESPACE(mm)

MM_FORWARD_TEMPLATE template <typename TType>
class UniquePtr
{
public:
	template <typename... TArgs>
	MM_FORCEINLINE static UniquePtr New(const mm::AllocHandle& InAllocHandle, TArgs&&... InArgs)
	{
		return UniquePtr(InAllocHandle.MemHandle, mm::New<TType>(InAllocHandle, mm::Forward<TArgs>(InArgs)...));
	}

	UniquePtr()
	{
	}

	explicit UniquePtr(mm::MemHandle InMemHandle, TType* InPtr)
		: Ptr(InPtr)
		, MemHandle(InMemHandle)
	{
	}

	UniquePtr(nullptr_t)
	{
	}

	UniquePtr(const UniquePtr&) = delete;

	template <C_Derived<TType> TOtherType>
	UniquePtr(UniquePtr<TOtherType>&& InOther)
	{
		Ptr = InOther.Ptr;
		MemHandle = InOther.MemHandle;

		InOther.Ptr = nullptr;
		InOther.MemHandle = nullptr;
	}

	~UniquePtr()
	{
		mm::Delete(MemHandle, Ptr);

#if MM_DEBUG
		Ptr = mm::BitCast<TType*>(0xDEADDEADDEADDEAD);
#endif
	}

	TType* Get() const
	{
		return Ptr;
	}

	UniquePtr& operator =(const UniquePtr&) = delete;

	UniquePtr& operator =(nullptr_t)
	{
		if (Ptr)
		{
			mm::SafeDelete(MemHandle, Ptr);

			MemHandle = nullptr;
		}

		return *this;
	}

	template <C_Derived<TType> TOtherType>
	UniquePtr& operator =(UniquePtr<TOtherType>&& InOther)
	{
		if (Ptr == InOther.Ptr)
		{
			return *this;
		}

		mm::Delete(MemHandle, Ptr);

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

	template<typename> friend class UniquePtr;
};

MM_NAMESPACE_END()
