#pragma once
#pragma once

#include "mm.h"

MM_NAMESPACE(mm)

struct RTTI
{
	const char* Name;
	const RTTI* Parent;
	const RTTI* Parent2;

	MM_FORCEINLINE static bool IsA(const RTTI* InRTTI1, const RTTI* InRTTI2)
	{
		if (InRTTI1 == InRTTI2)
		{
			return true;
		}

		if (InRTTI1->Parent2)
		{
			return IsA(InRTTI1->Parent2, InRTTI2);
		}

		if (InRTTI1->Parent)
		{
			return IsA(InRTTI1->Parent, InRTTI2);
		}

		return false;
	}

	template <typename TType, typename TObjType>
	static bool IsA(const TObjType* InObject)
	{
		if (not InObject)
		{
			return false;
		}

		return IsA(InObject->GetRTTI(), &TType::RTTI);
	}

	template <typename TType, typename TObjType>
	static TType* Cast(TObjType* InObject)
	{
		if constexpr (C_Same<TType, TObjType>)
		{
			return InObject;
		}

		if (not InObject)
		{
			return nullptr;
		}

		if (IsA(InObject->GetRTTI(), &TType::RTTI))
		{
			return mm::BaseCast<TType>(InObject);
		}
		else
		{
			return nullptr;
		}
	}

	template <typename TType, typename TObjType>
	static const TType* Cast(const TObjType* InObject)
	{
		if constexpr (C_Same<TType, TObjType>)
		{
			return InObject;
		}

		if (not InObject)
		{
			return nullptr;
		}

		if (IsA(InObject->GetRTTI(), &TType::RTTI))
		{
			return mm::BaseCast<TType>(InObject);
		}
		else
		{
			return nullptr;
		}
	}

	template <typename TType, typename TObjType>
	static TType* CastCheck(TObjType* InObject)
	{
		TType* Obj = Cast<TType, TObjType>(InObject);

		MM_ASSERT(Obj);

		return Obj;
	}

	template <typename TType, typename TObjType>
	static const TType* CastCheck(const TObjType* InObject)
	{
		const TType* Obj = Cast<TType, TObjType>(InObject);

		MM_ASSERT(Obj);

		return Obj;
	}

	template <typename TType, typename TObjType>
	static TType& CastCheck(TObjType& InObject)
	{
		if constexpr (C_Same<TType, TObjType>)
		{
			return InObject;
		}

		MM_ASSERT(IsA(InObject.GetRTTI(), &TType::RTTI));

		return *mm::BaseCast<TType>(&InObject);
	}

	template <typename TType, typename TObjType>
	static const TType& CastCheck(const TObjType& InObject)
	{
		if constexpr (C_Same<TType, TObjType>)
		{
			return InObject;
		}

		MM_ASSERT(IsA(InObject.GetRTTI(), &TType::RTTI));

		return *mm::BaseCast<TType>(&InObject);
	}

	template <typename TType>
	static const char* GetName()
	{
		return TType::RTTI.Name;
	}

	template <typename TObjType>
	static const char* GetName(const TObjType* InObject)
	{
		if (not InObject)
		{
			return nullptr;
		}

		return InObject->GetRTTI()->Name;
	}
};

#define MM_RTTI(Type) \
	static inline mm::RTTI RTTI { #Type, nullptr, nullptr }; \
	virtual const mm::RTTI* GetRTTI() const \
	{ \
		return &RTTI; \
	};

#define MM_RTTI_CHILD(Type, ParentType) \
	Type* __type_check() { return this; }; \
	static inline mm::RTTI RTTI { #Type, &ParentType::RTTI, nullptr }; \
	virtual const mm::RTTI* GetRTTI() const override \
	{ \
		return &RTTI; \
	};

#define MM_RTTI_CHILD2(Type, ParentType, ParentType2) \
	static inline mm::RTTI RTTI { #Type, &ParentType::RTTI, &ParentType2::RTTI }; \
	virtual const mm::RTTI* GetRTTI() const override \
	{ \
		return &RTTI; \
	};

MM_NAMESPACE_END()
