#pragma once

#include "event.h"

MM_NAMESPACE(event)

enum VarType : uint8
{
	VarType_None,
	VarType_Int,
	VarType_Float,
	VarType_Bool,
	VarType_String,
	VarType_Ptr,
};

struct Var
{
	event::VarType Type = event::VarType_None;
	union
	{
		int32 Int;
		float Float;
		bool Bool;
		const char* String;
		void* Ptr;
	};

	void SetInt(int32 InValue)
	{
		Type = event::VarType_Int;
		Int = InValue;
	}

	void SetFloat(float InValue)
	{
		Type = event::VarType_Float;
		Float = InValue;
	}

	void SetBool(bool bInValue)
	{
		Type = event::VarType_Bool;
		Bool = bInValue;
	}

	void SetString(const char* InValue)
	{
		Type = event::VarType_String;
		String = InValue;
	}

	void SetPtr(void* InValue)
	{
		Type = event::VarType_Ptr;
		Ptr = InValue;
	}

	MM_FORCEINLINE int32 GetInt() const
	{
		switch (Type)
		{
			case event::VarType_Int:
			{
				return Int;
			}
			case event::VarType_Float:
			{
				return Float;
			}
		}

		MM_UNREACHABLE();
	}

	MM_FORCEINLINE float GetFloat() const
	{
		switch (Type)
		{
			case event::VarType_Float:
			{
				return Float;
			}
			case event::VarType_Int:
			{
				return Int;
			}
		}

		MM_UNREACHABLE();
	}

	MM_FORCEINLINE bool GetBool() const
	{
		MM_ASSERT(Type == event::VarType_Bool);

		return Bool;
	}

	MM_FORCEINLINE const char* GetString() const
	{
		MM_ASSERT(Type == event::VarType_String);

		return String;
	}

	template <typename TType>
	MM_FORCEINLINE TType* GetPtr() const
	{
		MM_ASSERT(Type == event::VarType_Ptr);

		return mm::Cast<TType>(Ptr);
	}
};

MM_NAMESPACE_END()
