#pragma once

#include "mm.h"

MM_NAMESPACE(mm)

MM_FORWARD_TEMPLATE template <typename TType>
class Ref
{
public:
	MM_FORCEINLINE Ref()
	{
		Ptr = nullptr;
	}

	MM_FORCEINLINE Ref(nullptr_t)
	{
		Ptr = nullptr;
	}

	MM_FORCEINLINE Ref(TType* InPtr)
	{
		Ptr = InPtr;

		if (Ptr)
		{
			Ptr->AddRef();
		}
	}

	MM_FORCEINLINE Ref(const Ref& InRef)
	{
		Ptr = InRef.Ptr;

		if (Ptr)
		{
			Ptr->AddRef();
		}
	}

	template <C_Derived<TType> TOtherType>
	MM_FORCEINLINE Ref(const Ref<TOtherType>& InRef)
	{
		Ptr = InRef.Ptr;

		if (Ptr)
		{
			Ptr->AddRef();
		}
	}

	MM_FORCEINLINE Ref(Ref&& InRef)
	{
		Ptr = InRef.Ptr;

		InRef.Ptr = nullptr;
	}

	template <C_Derived<TType> TOtherType>
	MM_FORCEINLINE Ref(Ref<TOtherType>&& InRef)
	{
		Ptr = InRef.Ptr;

		InRef.Ptr = nullptr;
	}

	MM_FORCEINLINE ~Ref()
	{
		if (Ptr)
		{
			Ptr->Release();
		}

#if MM_DEBUG
		Ptr = mm::BitCast<TType*>(0xDEADDEADDEADDEAD);
#endif
	}

	MM_FORCEINLINE TType* Get() const
	{
		return Ptr;
	}

	MM_FORCEINLINE Ref& operator =(nullptr_t)
	{
		if (Ptr)
		{
			Ptr->Release();
		}

		Ptr = nullptr;

		return *this;
	}

	MM_FORCEINLINE Ref& operator =(TType* InPtr)
	{
		if (InPtr)
		{
			InPtr->AddRef();
		}

		if (Ptr)
		{
			Ptr->Release();
		}

		Ptr = InPtr;

		return *this;
	}

	MM_FORCEINLINE Ref& operator =(const Ref& InRef)
	{
		if (InRef.Ptr)
		{
			InRef.Ptr->AddRef();
		}

		if (Ptr)
		{
			Ptr->Release();
		}

		Ptr = InRef.Ptr;

		return *this;
	}

	template <C_Derived<TType> TOtherType>
	MM_FORCEINLINE Ref& operator =(const Ref<TOtherType>& InRef)
	{
		if (InRef.Ptr)
		{
			InRef.Ptr->AddRef();
		}

		if (Ptr)
		{
			Ptr->Release();
		}

		Ptr = InRef.Ptr;

		return *this;
	}

	MM_FORCEINLINE Ref& operator =(Ref&& InRef)
	{
		if (Ptr)
		{
			Ptr->Release();
		}

		Ptr = InRef.Ptr;

		InRef.Ptr = nullptr;

		return *this;
	}

	template <C_Derived<TType> TOtherType>
	MM_FORCEINLINE Ref& operator =(Ref<TOtherType>&& InRef)
	{
		if (Ptr)
		{
			Ptr->Release();
		}

		Ptr = InRef.Ptr;

		InRef.Ptr = nullptr;

		return *this;
	}

	void operator <<=(TType* InPtr)
	{
		if (Ptr)
		{
			Ptr->Release();
		}

		Ptr = InPtr;
	}

	void operator <<=(Ref& InRef)
	{
		if (Ptr)
		{
			Ptr->Release();
		}

		Ptr = InRef.Ptr;

		InRef.Ptr = nullptr;
	}

	MM_FORCEINLINE TType* operator ->() const
	{
		return Ptr;
	}

	MM_FORCEINLINE operator TType* () const
	{
		return Ptr;
	}

private:
	TType* Ptr;

	friend class Ref;
};

MM_NAMESPACE_END()
