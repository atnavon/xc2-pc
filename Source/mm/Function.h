#pragma once

#include "mm.h"

MM_NAMESPACE(mm)

template<typename TFunc>
class MemberFunction;

template <class TClass, typename TRet, typename... TArgs>
class MemberFunction<TRet(TClass::*)(TArgs...)>
{
public:
	MM_FORCEINLINE MemberFunction()
		: Function(nullptr)
	{
	}

	MM_FORCEINLINE MemberFunction(TRet(TClass::* InFunction)(TArgs...))
		: Function(InFunction)
	{
	}

	MM_FORCEINLINE TRet Invoke(TClass* InObject, TArgs... InArgs) const
	{
		MM_ASSERT(Function);

		return (*InObject.*Function)(mm::Forward<TArgs>(InArgs)...);
	}

	MM_FORCEINLINE TRet TryInvoke(TClass* InObject, TArgs... InArgs) const
	{
		if (Function)
		{
			return (*InObject.*Function)(mm::Forward<TArgs>(InArgs)...);
		}
		else
		{
			return TRet();
		}
	}

	MM_FORCEINLINE TRet operator()(TClass* InObject, TArgs... InArgs) const
	{
		MM_ASSERT(Function);

		return (*InObject.*Function)(mm::Forward<TArgs>(InArgs)...);
	}

	MM_FORCEINLINE bool operator ==(const MemberFunction& InOther) const
	{
		return Function == InOther.Function;
	}

	MM_FORCEINLINE explicit operator bool() const
	{
		return Function;
	}

private:
	TRet(TClass::* Function)(TArgs...);
};

template<typename TFunc>
class StaticFunction;

template <typename TRet, typename... TArgs>
class StaticFunction<TRet(TArgs...)>
{
public:
	MM_FORCEINLINE StaticFunction()
		: Function(nullptr)
	{
	}

	MM_FORCEINLINE StaticFunction(TRet(*InFunction)(TArgs...))
		: Function(InFunction)
	{
	}

	MM_FORCEINLINE TRet Invoke(TArgs... InArgs) const
	{
		MM_ASSERT(Function);

		return Function(mm::Forward<TArgs>(InArgs)...);
	}

	MM_FORCEINLINE TRet TryInvoke(TArgs... InArgs) const
	{
		if (Function)
		{
			return Function(mm::Forward<TArgs>(InArgs)...);
		}
		else
		{
			return TRet();
		}
	}

	MM_FORCEINLINE TRet operator()(TArgs... InArgs) const
	{
		MM_ASSERT(Function);

		return Function(mm::Forward<TArgs>(InArgs)...);
	}

	MM_FORCEINLINE bool operator ==(const StaticFunction& InOther) const
	{
		return Function == InOther.Function;
	}

	MM_FORCEINLINE explicit operator bool() const
	{
		return Function;
	}

private:
	TRet(*Function)(TArgs...);
};

enum DelegateType : uint8
{
	DelegateType_None,
	DelegateType_Static,
	DelegateType_Member,
	DelegateType_Lambda,
};

template<uint32 TSize, typename TFunc>
class InlineDelegate;

template<uint32 TSize, typename TRet, typename... TArgs>
class InlineDelegate<TSize, TRet(TArgs...)>
{
#if MM_DEBUG
	static constexpr uint32 TStorageSize = TSize + sizeof(void*);
#else
	static constexpr uint32 TStorageSize = TSize;
#endif

public:
	InlineDelegate()
	{
	}

	template <uint32 TOtherSize>
	InlineDelegate(const InlineDelegate<TOtherSize, TRet(TArgs...)>& InOther)
	{
		static_assert(TOtherSize <= TSize);

		Invoker = InOther.Invoker;
		Destructor = InOther.Destructor;
		Copier = InOther.Copier;
		ContextValue = InOther.ContextValue;

		if (Copier)
		{
			Copier(Storage, InOther.Storage);
		}
		else
		{
			mm::Mem::Copy(Storage, InOther.Storage, ContextSize);
		}
	}

	InlineDelegate(TRet(*InFunction)(TArgs...))
	{
		Bind(InFunction);
	}

	template <typename TClass, C_Derived<TClass> TClass2>
	InlineDelegate(TClass2* InObject, TRet(TClass::* InFunction)(TArgs...))
	{
		Bind(InObject, InFunction);
	}

	template <C_Invocable<TRet, TArgs...> TFunction>
	InlineDelegate(const TFunction& InFunction)
	{
		Bind(InFunction);
	}

	~InlineDelegate()
	{
		if (Destructor)
		{
			Destructor(Storage);
		}
	}

	void Bind(TRet(*InFunction)(TArgs...))
	{
		Unbind();

		if (InFunction)
		{
			Invoker = StaticInvoker;
			ContextSize = sizeof(StaticContext);
			Type = mm::DelegateType_Static;

			StaticContext* Context = mm::PtrCast<StaticContext>(Storage);

			mm::Construct(Context, InFunction);
		}
	}

	template <typename TClass, C_Derived<TClass> TClass2>
	void Bind(TClass2* InObject, TRet(TClass::* InFunction)(TArgs...))
	{
		Unbind();

		static_assert(sizeof(MemberContext<TClass>) <= TStorageSize);

		Invoker = MemberInvoker<TClass>;
		ContextSize = sizeof(MemberContext<TClass>);
		Type = mm::DelegateType_Member;

		MemberContext<TClass>* Context = mm::PtrCast<MemberContext<TClass>>(Storage);

		mm::Construct(Context, InObject, InFunction);
	}

	template <C_Invocable<TRet, TArgs...> TFunction>
	void Bind(const TFunction& InFunction)
	{
		Unbind();

		static_assert(sizeof(LambdaContext<TFunction>) <= TStorageSize);

		Invoker = LambdaInvoker<TFunction>;

		if constexpr (not C_POD<TFunction>)
		{
			Destructor = LambdaDestructor<TFunction>;
			Copier = LambdaCopier<TFunction>;
		}

		ContextSize = sizeof(LambdaContext<TFunction>);
		Type = mm::DelegateType_Lambda;

		LambdaContext<TFunction>* Context = mm::PtrCast<LambdaContext<TFunction>>(Storage);

		mm::Construct(Context, InFunction);
	}

	void Unbind()
	{
		if (Destructor)
		{
			Destructor(Storage);

			Destructor = nullptr;
		}

		Invoker = nullptr;
		Copier = nullptr;
		ContextValue = 0;
	}

	MM_FORCEINLINE TRet Invoke(TArgs... InArgs) const
	{
		MM_ASSERT(Invoker);

		return Invoker(Storage, mm::Forward<TArgs>(InArgs)...);
	}

	MM_FORCEINLINE TRet TryInvoke(TArgs... InArgs) const
	{
		if (Invoker)
		{
			return Invoker(Storage, mm::Forward<TArgs>(InArgs)...);
		}
		else
		{
			return TRet();
		}
	}

	template <typename TClass>
	bool IsBoundTo(const TClass* InObject) const
	{
		if (Type == mm::DelegateType_Member)
		{
			const MemberContext<TClass>* Context = mm::PtrCast<MemberContext<TClass>>(Storage);

			return InObject == Context->Object;
		}
		else
		{
			return false;
		}
	}

	InlineDelegate& operator =(const InlineDelegate& InOther)
	{
		if (this == &InOther)
		{
			return *this;
		}

		Unbind();

		Invoker = InOther.Invoker;
		Destructor = InOther.Destructor;
		Copier = InOther.Copier;
		ContextValue = InOther.ContextValue;

		if (Copier)
		{
			Copier(Storage, InOther.Storage);
		}
		else
		{
			mm::Mem::Copy(Storage, InOther.Storage, ContextSize);
		}

		return *this;
	}

	template <uint32 TOtherSize>
	InlineDelegate& operator =(const InlineDelegate<TOtherSize, TRet(TArgs...)>& InOther)
	{
		static_assert(TOtherSize <= TSize);

		if (this == mm::Cast<InlineDelegate>(&InOther))
		{
			return *this;
		}

		Unbind();

		Invoker = InOther.Invoker;
		Destructor = InOther.Destructor;
		Copier = InOther.Copier;
		ContextValue = InOther.ContextValue;

		if (Copier)
		{
			Copier(Storage, InOther.Storage);
		}
		else
		{
			mm::Mem::Copy(Storage, InOther.Storage, ContextSize);
		}

		return *this;
	}

	InlineDelegate& operator =(TRet(*InFunction)(TArgs...))
	{
		Bind(InFunction);

		return *this;
	}

	template <C_Invocable<TRet, TArgs...> TFunction>
	InlineDelegate& operator =(const TFunction& InFunction)
	{
		Bind(InFunction);

		return *this;
	}

	MM_FORCEINLINE TRet operator()(TArgs... InArgs) const
	{
		MM_ASSERT(Invoker);

		return Invoker(Storage, mm::Forward<TArgs>(InArgs)...);
	}

	MM_FORCEINLINE bool operator ==(const InlineDelegate& InOther) const
	{
		if (Invoker != InOther.Invoker)
		{
			return false;
		}

		if (not Invoker)
		{
			return true;
		}

		return mm::Mem::Equals(Storage, InOther.Storage, ContextSize);
	}

	MM_FORCEINLINE bool operator !=(const InlineDelegate& InOther) const
	{
		return not (*this == InOther);
	}

	MM_FORCEINLINE bool operator ==(T_Null) const
	{
		return Invoker == nullptr;
	}

	MM_FORCEINLINE bool operator !=(T_Null) const
	{
		return Invoker != nullptr;
	}

	bool operator ==(TRet(*InFunction)(TArgs...)) const
	{
		if (InFunction)
		{
			if (Type == mm::DelegateType_Static)
			{
				const StaticContext* Context = mm::PtrCast<StaticContext>(Storage);

				if (Context->Function == InFunction)
				{
					return true;
				}
			}
		}
		else
		{
			if (Type == mm::DelegateType_None)
			{
				return true;
			}
		}

		return false;
	}

	template <typename TClass>
	bool operator ==(TRet(TClass::* InFunction)(TArgs...)) const
	{
		if (InFunction)
		{
			if (Type == mm::DelegateType_Member)
			{
				const MemberContext<TClass>* Context = mm::PtrCast<MemberContext<TClass>>(Storage);

				if (Context->Function == InFunction)
				{
					return true;
				}
			}
		}
		else
		{
			if (Type == mm::DelegateType_None)
			{
				return true;
			}
		}

		return false;
	}

	MM_FORCEINLINE explicit operator bool() const
	{
		return Invoker != nullptr;
	}

private:
	struct StaticContext
	{
		StaticFunction<TRet(TArgs...)> Function;
	};

	template <class TClass>
	struct MemberContext
	{
		TClass* Object;
		MemberFunction<TRet(TClass::*)(TArgs...)> Function;

		explicit MemberContext(TClass* InObject, TRet(TClass::* InFunction)(TArgs...))
			: Object(InObject)
			, Function(InFunction)
		{
		}
	};

	template <class TFunction>
	struct LambdaContext
	{
#if MM_DEBUG
		void* DebugFunction;
#endif
		TFunction Function;

		explicit LambdaContext(const TFunction& InFunction)
			: Function(InFunction)
		{
#if MM_DEBUG
			DebugFunction = mm::BitCast<void*>(&TFunction::operator());
#endif
		}
	};

	static TRet StaticInvoker(const void* InContext, TArgs... InArgs)
	{
		const StaticContext* Context = mm::Cast<StaticContext>(InContext);

		return Context->Function(mm::Forward<TArgs>(InArgs)...);
	}

	template <typename TClass>
	static TRet MemberInvoker(const void* InContext, TArgs... InArgs)
	{
		const MemberContext<TClass>* Context = mm::Cast<MemberContext<TClass>>(InContext);

		return Context->Function(Context->Object, mm::Forward<TArgs>(InArgs)...);
	}

	template <typename TFunction>
	static TRet LambdaInvoker(const void* InContext, TArgs... InArgs)
	{
		const LambdaContext<TFunction>* Context = mm::Cast<LambdaContext<TFunction>>(InContext);

		return Context->Function(mm::Forward<TArgs>(InArgs)...);
	}

	template <typename TFunction>
	static void LambdaDestructor(void* InContext)
	{
		LambdaContext<TFunction>* Context = mm::Cast<LambdaContext<TFunction>>(InContext);

		mm::Destruct(Context);
	}

	template <typename TFunction>
	static void LambdaCopier(void* InDstContext, const void* InSrcContext)
	{
		LambdaContext<TFunction>* DstContext = mm::Cast<LambdaContext<TFunction>>(InDstContext);
		const LambdaContext<TFunction>* SrcContext = mm::Cast<LambdaContext<TFunction>>(InSrcContext);

		mm::Construct(DstContext, SrcContext->Function);
	}

	TRet(*Invoker)(const void*, TArgs...) = nullptr;
	void(*Destructor)(void*) = nullptr;
	void(*Copier)(void*, const void*) = nullptr;
	uint8 Storage[TStorageSize];
	union
	{
		struct
		{
			uint32 Type : 2;
			uint32 ContextSize : 30;
		};
		uint32 ContextValue = 0;
	};

	friend class InlineDelegate;
};

template <typename TFunc>
using Delegate = InlineDelegate<32, TFunc>;
template <typename TFunc>
using Delegate64 = InlineDelegate<64, TFunc>;
template <typename TFunc>
using Delegate128 = InlineDelegate<128, TFunc>;

MM_NAMESPACE_END()
