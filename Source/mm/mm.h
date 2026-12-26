#pragma once

using int8 = signed char;
using uint8 = unsigned char;
using int16 = short;
using uint16 = unsigned short;
using int32 = int;
using uint32 = unsigned int;
using int64 = long long;
using uint64 = unsigned long long;

using DWORD = unsigned long;
using HANDLE = void*;
using HINSTANCE = struct HINSTANCE__*;
using HWND = struct HWND__*;
using HDC = struct HDC__*;
using HGLRC = struct HGLRC__*;
using HMONITOR = struct HMONITOR__*;

#include <algorithm>
#include <bit>
#include <cmath>
#include <concepts>
#include <cstdarg>
#include <cstring>
#include <DirectXMath.h>

#ifdef _DEBUG
#define MM_DEBUG 1
#else
#define MM_DEBUG 0
#endif

#define MM_MEM_DEBUG MM_DEBUG
#define MM_MEM_DEBUG_CALLSTACK 0

#define MM_FORWARD_TEMPLATE

#define MM_DEFAULT_ALIGNMENT 16

#define MM_NAMESPACE(x) namespace x {
#define MM_NAMESPACE_END() }

#if defined(__INTELLISENSE__) or defined(__RSCPP_VERSION)
#define MM_FORWARD_DECL(...) __VA_ARGS__
#else
#define MM_FORWARD_DECL(...)
#endif

#define MM_CONCAT_INNER(x, y) x##y
#define MM_CONCAT(x, y) MM_CONCAT_INNER(x, y)

#define MM_FORCEINLINE __forceinline
#define MM_NORETURN __declspec(noreturn)
#define MM_NOINLINE __declspec(noinline)
#define MM_NODISCARD [[nodiscard]]
#define MM_UNUSED_FIELD(type) [[maybe_unused]] type MM_CONCAT(__unused_, __LINE__);
#define MM_UNUSED_FIELDS(type, count) [[maybe_unused]] type MM_CONCAT(__pad, __LINE__)[count];

#if MM_DEBUG
#define MM_FORCEINLINE_DEBUG
#else
#define MM_FORCEINLINE_DEBUG __forceinline
#endif

#if MM_DEBUG
#define MM_ASSERT(x) do { if (not (x)) __debugbreak(); } while (0)
#define MM_ASSERT_DEBUG(x) do { if (not (x)) __debugbreak(); } while (0)
#else
#define MM_ASSERT(x) ((void)(x))
#define MM_ASSERT_DEBUG(x)
#endif

[[noreturn]] MM_FORCEINLINE void Unreachable()
{
#if MM_DEBUG
	__debugbreak();
#endif

	std::abort();
}

#define MM_UNREACHABLE() Unreachable();

template <typename T>
concept C_Void = std::is_void_v<T>;

template <typename T1, typename T2>
concept C_Same = std::is_same_v<T1, T2>;

template <typename TFrom, typename TTo>
concept C_Convertible = not C_Void<TFrom> and not C_Void<TTo> and std::is_convertible_v<TFrom, TTo>;

template <typename T>
concept C_Scalar = std::is_scalar_v<T>;

template <typename T>
concept C_Integer = std::is_integral_v<T> and not C_Same<T, bool>;

template <typename T>
concept C_Floating = std::is_floating_point_v<T>;

template <typename T>
concept C_Numeric = C_Integer<T> or C_Floating<T>;

template <typename T>
concept C_Signed = std::is_signed_v<T>;

template <typename T>
concept C_Unsigned = std::is_unsigned_v<T>;

template <typename T>
concept C_Enum = std::is_enum_v<T>;

template <typename T>
concept C_IntegerOrEnum = C_Integer<T> or C_Enum<T>;

template <typename T>
concept C_Array = std::is_array_v<T>;

template <typename T>
concept C_Pointer = std::is_pointer_v<T>;

template <typename T>
concept C_Comparable = std::totally_ordered<T>;

template <typename T>
concept C_POD = std::is_trivially_copyable_v<T>;

template <typename TBase, typename TDerived>
concept C_Base = std::is_base_of_v<TBase, TDerived>;

template <typename TDerived, typename TBase>
concept C_Derived = std::is_base_of_v<TBase, TDerived>;

template <typename TFunction, typename TRet, typename ...TArgs>
concept C_Invocable = std::is_invocable_r_v<TRet, const TFunction&, TArgs...>;

template <typename T1, typename T2>
concept C_Equatable = requires(T1 A, T2 B)
{
	{ A == B } -> C_Convertible<bool>;
};

template <typename T>
concept C_Iterator = requires(T X, T Y)
{
	++X;
	*X;
	{ static_cast<bool>(X) } -> C_Same<bool>;
	{ X != Y } -> C_Convertible<bool>;
	X.RemoveCurrent();
};

template <typename T>
concept C_ConstIterator = requires(T X, T Y)
{
	++X;
	*X;
	{ static_cast<bool>(X) } -> C_Same<bool>;
	{ X != Y } -> C_Convertible<bool>;
};

template <typename T, bool = C_Enum<T>>
struct Integral
{
	using Type = std::underlying_type_t<T>;
};

template <typename T>
struct Integral<T, false>
{
	using Type = T;
};

using T_Null = std::nullptr_t;

template <typename T>
using T_Integral = Integral<T>::Type;

template <typename T>
using T_Signed = std::make_signed_t<T>;

template <typename T>
using T_Unsigned = std::make_unsigned_t<T>;

template <typename T>
using T_NoConst = std::remove_const_t<T>;

template <typename T>
using T_NoPointer = std::remove_pointer_t<T>;

template <typename T>
using T_NoReference = std::remove_reference_t<T>;

template <typename T>
using T_NoVolatile = std::remove_volatile_t<T>;

template <typename T>
using T_Dereference = T_NoReference<decltype(*std::declval<T>())>;

template <bool TCond, typename TTrue, typename TFalse>
using T_Cond = std::conditional_t<TCond, TTrue, TFalse>;

template <typename T>
inline constexpr T V_Min = std::numeric_limits<T>::min();

template <typename T>
inline constexpr T V_Max = std::numeric_limits<T>::max();

template <C_Enum T>
MM_NODISCARD MM_FORCEINLINE constexpr T operator |(T A, T B)
{
	return T(T_Integral<T>(A) | T_Integral<T>(B));
}

template <C_Enum T>
MM_NODISCARD MM_FORCEINLINE constexpr T operator &(T A, T B)
{
	return T(T_Integral<T>(A) & T_Integral<T>(B));
}

template <C_Enum T>
MM_NODISCARD MM_FORCEINLINE constexpr T operator ^(T A, T B)
{
	return T(T_Integral<T>(A) ^ T_Integral<T>(B));
}

template <C_Enum T>
MM_NODISCARD MM_FORCEINLINE constexpr T operator ~(T A)
{
	return T(~T_Integral<T>(A));
}

template <C_Enum T, typename U>
MM_NODISCARD MM_FORCEINLINE constexpr T operator |(T A, U B) = delete;

template <C_Enum T, typename U>
MM_NODISCARD MM_FORCEINLINE constexpr T operator &(T A, U B) = delete;

template <C_Enum T, typename U>
MM_NODISCARD MM_FORCEINLINE constexpr T operator ^(T A, U B) = delete;

template <C_Enum T>
MM_FORCEINLINE void operator +=(T& A, T B)
{
	A = T(A + B);
}

template <C_Enum T>
MM_FORCEINLINE void operator -=(T& A, T B)
{
	A = T(A - B);
}

template <C_Enum T>
MM_FORCEINLINE void operator |=(T& A, T B)
{
	A = T(A | B);
}

template <C_Enum T>
MM_FORCEINLINE void operator &=(T& A, T B)
{
	A = T(A & B);
}

template <C_Enum T>
MM_FORCEINLINE void operator ^=(T& A, T B)
{
	A = T(A ^ B);
}

template <C_Enum T, C_Integer U>
MM_NODISCARD MM_FORCEINLINE constexpr T operator <<(T A, U B)
{
	return T(T_Integral<T>(A) << B);
}

template <C_Enum T, C_Integer U>
MM_NODISCARD MM_FORCEINLINE constexpr T operator >>(T A, U B)
{
	return T(T_Integral<T>(A) >> B);
}

template <C_Enum T, C_Integer U>
MM_NODISCARD MM_FORCEINLINE constexpr T operator +(T A, U B)
{
	return T(T_Integral<T>(A) + B);
}

template <C_Enum T, C_Integer U>
MM_NODISCARD MM_FORCEINLINE constexpr T operator -(T A, U B)
{
	return T(T_Integral<T>(A) - B);
}

template <C_Enum T>
T& operator ++(T& A)
{
	A = A + 1;

	return A;
}

template <C_Enum T>
T operator ++(T& A, int32)
{
	T B = A;

	A = A + 1;

	return B;
}

template <C_Enum T>
T& operator --(T& A)
{
	A = A - 1;

	return A;
}

template <C_Enum T>
T operator --(T& A, int32)
{
	T B = A;

	A = A - 1;

	return B;
}

#define MM_HANDLE_TYPE_COND(type_name, type, empty, prop1, prop2, prop3, cond) struct type_name \
{ \
	union \
	{ \
		type Value; \
		struct \
		{ \
			prop1; \
			prop2; \
			prop3; \
		}; \
	}; \
	constexpr type_name() \
		: Value(empty) \
	{ \
	} \
	MM_FORCEINLINE bool operator ==(type_name InOther) const \
	{ \
		return Value == InOther.Value; \
	} \
	MM_FORCEINLINE bool operator !=(type_name InOther) const \
	{ \
		return Value != InOther.Value; \
	} \
	MM_FORCEINLINE bool operator <(type_name InOther) const \
	{ \
		return Value < InOther.Value; \
	} \
	MM_FORCEINLINE bool operator >(type_name InOther) const \
	{ \
		return Value > InOther.Value; \
	} \
	MM_FORCEINLINE explicit operator bool() const \
	{ \
		return cond; \
	} \
}; \
static_assert(sizeof(type_name) == sizeof(type));
#define MM_HANDLE_TYPE(type_name, type, empty, prop1, prop2, prop3) MM_HANDLE_TYPE_COND(type_name, type, empty, prop1, prop2, prop3, Value != (empty))

MM_NAMESPACE(mm)

MM_HANDLE_TYPE(THREADID, uint32, 0, , , );
MM_HANDLE_TYPE(CPU, uint32, 0, , , );

void Initialize();

template <typename T>
MM_NODISCARD MM_FORCEINLINE constexpr T_NoReference<T>&& Transfer(T&& A) noexcept
{
	return std::move<T>(A);
}

template <typename T>
MM_NODISCARD MM_FORCEINLINE constexpr T&& Forward(T_NoReference<T>& A) noexcept
{
	return std::forward<T>(A);
}

template <typename T>
MM_NODISCARD MM_FORCEINLINE constexpr T&& Forward(T_NoReference<T>&& A) noexcept
{
	return std::forward<T>(std::move(A));
}

template <typename T>
MM_FORCEINLINE constexpr void Swap(T& A, T& B)
{
	std::swap(A, B);
}

template <typename T, uint32 TCount>
MM_NODISCARD MM_FORCEINLINE constexpr uint32 CountOf(T(&)[TCount])
{
	return TCount;
}

template <typename TType, typename... TValues> requires (C_Convertible<TValues, TType> and ...)
constexpr bool OneOf(TType value, TValues... values)
{
	return ((value == values) or ...);
}

template <typename TToType, C_Void TFromType>
MM_NODISCARD MM_FORCEINLINE constexpr const TToType* Cast(const TFromType* InBase)
{
	return static_cast<const TToType*>(InBase);
}

template <typename TToType, C_Void TFromType>
MM_NODISCARD MM_FORCEINLINE constexpr TToType* Cast(TFromType* InBase)
{
	return static_cast<TToType*>(InBase);
}

template <typename TToType, typename TFromType> requires (C_Convertible<TFromType*, TToType*>)
MM_NODISCARD MM_FORCEINLINE constexpr const TToType* Cast(const TFromType* InBase)
{
	return static_cast<const TToType*>(InBase);
}

template <typename TToType, typename TFromType> requires (C_Convertible<TFromType*, TToType*>)
MM_NODISCARD MM_FORCEINLINE constexpr TToType* Cast(TFromType* InBase)
{
	return static_cast<TToType*>(InBase);
}

template <typename TToType, typename TFromType> requires (C_Derived<TToType, TFromType>)
MM_NODISCARD MM_FORCEINLINE constexpr const TToType* BaseCast(const TFromType* InBase)
{
	return static_cast<const TToType*>(InBase);
}

template <typename TToType, typename TFromType> requires (C_Derived<TToType, TFromType>)
MM_NODISCARD MM_FORCEINLINE constexpr TToType* BaseCast(TFromType* InBase)
{
	return static_cast<TToType*>(InBase);
}

template <typename TToType, typename TFromType>
MM_NODISCARD MM_FORCEINLINE constexpr const TToType* PtrCast(const TFromType* InBase)
{
	return reinterpret_cast<const TToType*>(InBase);
}

template <typename TToType, typename TFromType>
MM_NODISCARD MM_FORCEINLINE constexpr TToType* PtrCast(TFromType* InBase)
{
	return reinterpret_cast<TToType*>(InBase);
}

template <C_POD TToType, C_POD TFromType> requires (sizeof(TToType) == sizeof(TFromType))
MM_NODISCARD MM_FORCEINLINE constexpr TToType BitCast(const TFromType& InFrom)
{
	return std::bit_cast<TToType>(InFrom);
}

template <C_POD TToType, C_POD TFromType> requires (sizeof(TToType) != sizeof(TFromType))
MM_NODISCARD MM_FORCEINLINE constexpr TToType BitCast(const TFromType& InFrom)
{
	union UnionCast
	{
		TFromType From;
		TToType To;
	};

	UnionCast Cast;

	Cast.From = InFrom;

	return Cast.To;
}

#define NO_INDEX_X \
	NO_INDEX_OP(int8, -1) \
	NO_INDEX_OP(int16, -1) \
	NO_INDEX_OP(int32, -1) \
	NO_INDEX_OP(int64, -1) \
	NO_INDEX_OP(uint8, UINT8_MAX) \
	NO_INDEX_OP(uint16, UINT16_MAX) \
	NO_INDEX_OP(uint32, UINT32_MAX) \
	NO_INDEX_OP(uint64, UINT64_MAX)

struct NoIndex
{
#define NO_INDEX_OP(type, value) MM_FORCEINLINE constexpr operator type() const { return value; }
	NO_INDEX_X;
#undef NO_INDEX_OP
};
#define NO_INDEX_OP(type, value) \
	MM_FORCEINLINE bool operator ==(type InValue, mm::NoIndex) { MM_ASSERT(InValue == value or InValue >= 0); return InValue == value; } \
	MM_FORCEINLINE bool operator !=(type InValue, mm::NoIndex) { MM_ASSERT(InValue == value or InValue >= 0); return InValue != value; }
NO_INDEX_X;
#undef NO_INDEX_OP

#undef NO_INDEX_X
#define NO_INDEX mm::NoIndex()

template <C_Unsigned TTo, C_Unsigned TFrom>
TTo IndexCast(TFrom InValue)
{
	return (TTo)((T_Signed<TTo>)((T_Signed<TFrom>)InValue));
}

MM_NAMESPACE_END()

// FWDECL_START
MM_NAMESPACE(mm)
enum BinarySerialize : uint32;
enum DelegateType : uint8;
enum MemSectionFlags : uint8;
enum ThreadPoolState : uint32;
enum ThreadPriority : uint8;
enum ThreadState : uint32;
struct AllocHandle;
struct BlockAllocatorChunk;
struct CallInfo;
struct CallStack;
struct Col3;
struct Col3b;
struct Col4;
struct Col4b;
struct DateTime;
struct DlAllocHeader;
struct JobEntry;
struct Mat44;
struct MemAllocInfo;
struct MemHandle;
struct MemInfo;
struct Plane;
struct Quat;
struct RTTI;
struct ThreadPoolParams;
struct TypeInfo;
struct Vec2;
struct Vec3;
struct Vec4;
class AutoResetEvent;
class BinaryImporter;
class BinaryRefObj;
class BlockAllocator;
class CallStackManager;
class ConditionLock;
class DlAllocator;
class IAllocator;
class IMemAllocator;
class JobQueue;
class Lock;
class ManualResetEvent;
class MemManager;
class NoCopy;
class NoInstance;
class NullAllocator;
class PackedBufferBuilder;
class Rand;
class RefObj;
class RWLock;
class ScopedLock;
class ScopedSpinLock;
class Semaphore;
class SpinLock;
class Thread;
class ThreadPool;
class ThreadRand;
template <typename TEnumType, TEnumType TCapacity> class EnumBitmap;
template <typename TItemType, uint32 TCapacity, uint32 TReservedCapacity> class InlinePool;
template <typename TItemType, uint32 TCapacity> class InlineList;
template <typename TItemType, uint32 TCapacity> class InlineQueue;
template <typename TItemType, uint32 TCapacity> class InlineVector;
template <typename TItemType, uint32 TSize> class InlineArray;
template <typename TItemType> class BinaryArray;
template <typename TItemType> class FixedArray;
template <typename TItemType> class FixedList;
template <typename TItemType> class FixedPool;
template <typename TItemType> class FixedVector;
template <typename TItemType> class List;
template <typename TItemType> class Queue;
template <typename TItemType> class Vector;
template <typename TItemType> requires (not C_Pointer<TItemType>) class IntrusiveList;
template <typename TItemType> requires (not C_Pointer<TItemType>) class IntrusivePool;
template <typename TKeyType, typename TValueType> class HashMap;
template <typename TKeyType, typename TValueType> class Map;
template <typename TKeyType, typename TValueType> struct Pair;
template <typename TType> class AutoFreePtr;
template <typename TType> class PtrSingleton;
template <typename TType> class Range;
template <typename TType> class Ref;
template <typename TType> class Singleton;
template <typename TType> class UniquePtr;
template <typename TType> struct TRect;
template <typename TType> struct TVec2;
template <typename TWordType> class Bitmap;
template <uint32 TCapacity> class InlineBitmap;
template <uint32 TSize> class InlineString;
using Bitmap16 = Bitmap<uint16>;
using Bitmap32 = Bitmap<uint32>;
using Bitmap64 = Bitmap<uint64>;
using Bitmap8 = Bitmap<uint8>;
using Rectf = TRect<float>;
using Recti16 = TRect<int16>;
using Recti32 = TRect<int32>;
using Recti64 = TRect<int64>;
using Recti8 = TRect<int8>;
using Rectui16 = TRect<uint16>;
using Rectui32 = TRect<uint32>;
using Rectui64 = TRect<uint64>;
using Rectui8 = TRect<uint8>;
using Str128 = InlineString<128>;
using Str16 = InlineString<16>;
using Str256 = InlineString<256>;
using Str32 = InlineString<32>;
using Str512 = InlineString<512>;
using Str64 = InlineString<64>;
using Vec2i16 = TVec2<int16>;
using Vec2i32 = TVec2<int32>;
using Vec2i64 = TVec2<int64>;
using Vec2i8 = TVec2<int8>;
using Vec2ui16 = TVec2<uint16>;
using Vec2ui32 = TVec2<uint32>;
using Vec2ui64 = TVec2<uint64>;
using Vec2ui8 = TVec2<uint8>;
MM_NAMESPACE(Algo)
MM_NAMESPACE_END()
MM_NAMESPACE(bin)
enum BinaryResourceFlags : uint16;
struct BinaryResource;
struct BinaryResourceHeader;
MM_NAMESPACE_END()
MM_NAMESPACE(Bit)
MM_NAMESPACE_END()
MM_NAMESPACE(Flag)
MM_NAMESPACE_END()
MM_NAMESPACE(Log)
MM_NAMESPACE_END()
MM_NAMESPACE(Math)
MM_NAMESPACE_END()
MM_NAMESPACE(Mem)
MM_NAMESPACE_END()
MM_NAMESPACE(Path)
MM_NAMESPACE_END()
MM_NAMESPACE(String)
MM_NAMESPACE_END()
MM_NAMESPACE(Threading)
MM_NAMESPACE_END()
MM_NAMESPACE(Time)
MM_NAMESPACE_END()
MM_NAMESPACE_END()
// FWDECL_END

#include "Mem.h"
#include "Alloc.h"
#include "Class.h"
#include "Flag.h"
#include "Bit.h"
#include "EnumBitmap.h"
#include "String.h"
#include "Math.h"
#include "Time.h"
#include "Log.h"
#include "Ref.h"
#include "Rand.h"
#include "Algorithm.h"

#include "Vec2.h"
#include "Vec3.h"
#include "Vec4.h"
#include "Quat.h"
#include "Mat44.h"
#include "Plane.h"
#include "Rect.h"
#include "Col3.h"
#include "Col4.h"
#include "Col3b.h"
#include "Col4b.h"
