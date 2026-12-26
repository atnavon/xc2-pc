#pragma once

#include "mm.h"

#include "Vec2.h"

MM_NAMESPACE(mm)

MM_FORWARD_TEMPLATE template <typename TType>
struct TRect
{
	static const TRect Zero;

	struct
	{
		union
		{
			struct
			{
				TType X;
				TType Y;
				TType Width;
				TType Height;
			};
			struct
			{
				TVec2<TType> Pos;
				TVec2<TType> Size;
			};
		};
	};

	MM_FORCEINLINE TRect()
	{
	}

	MM_FORCEINLINE TRect(TType InX, TType InY, TType InWidth, TType InHeight)
		: X(InX)
		, Y(InY)
		, Width(InWidth)
		, Height(InHeight)
	{
	}

	MM_FORCEINLINE TRect(TVec2<TType> InPos, TVec2<TType> InSize)
		: Pos(InPos)
		, Size(InSize)
	{
	}

	MM_NODISCARD MM_FORCEINLINE static TVec2<TType> __vectorcall GetCenter(TRect<TType> InRect)
	{
		return InRect.Pos + (InRect.Size / 2);
	}

	MM_FORCEINLINE bool __vectorcall operator ==(TRect<TType> InRect) const
	{
		return Pos == InRect.Pos and Size == InRect.Size;
	}

	MM_FORCEINLINE bool __vectorcall operator !=(TRect<TType> InRect) const
	{
		return Pos != InRect.Pos or Size != InRect.Size;
	}
};

template<> inline const mm::TRect<float> mm::TRect<float>::Zero = mm::TRect<float>(0.0f, 0.0f, 0.0f, 0.0f);
template<> inline const mm::TRect<int8> mm::TRect<int8>::Zero = mm::TRect<int8>(0, 0, 0, 0);
template<> inline const mm::TRect<uint8> mm::TRect<uint8>::Zero = mm::TRect<uint8>(0, 0, 0, 0);
template<> inline const mm::TRect<int16> mm::TRect<int16>::Zero = mm::TRect<int16>(0, 0, 0, 0);
template<> inline const mm::TRect<uint16> mm::TRect<uint16>::Zero = mm::TRect<uint16>(0, 0, 0, 0);
template<> inline const mm::TRect<int32> mm::TRect<int32>::Zero = mm::TRect<int32>(0, 0, 0, 0);
template<> inline const mm::TRect<uint32> mm::TRect<uint32>::Zero = mm::TRect<uint32>(0, 0, 0, 0);
template<> inline const mm::TRect<int64> mm::TRect<int64>::Zero = mm::TRect<int64>(0, 0, 0, 0);
template<> inline const mm::TRect<uint64> mm::TRect<uint64>::Zero = mm::TRect<uint64>(0, 0, 0, 0);

MM_FORWARD_DECL(using Rectf = TRect<float>);
MM_FORWARD_DECL(using Recti8 = TRect<int8>);
MM_FORWARD_DECL(using Rectui8 = TRect<uint8>);
MM_FORWARD_DECL(using Recti16 = TRect<int16>);
MM_FORWARD_DECL(using Rectui16 = TRect<uint16>);
MM_FORWARD_DECL(using Recti32 = TRect<int32>);
MM_FORWARD_DECL(using Rectui32 = TRect<uint32>);
MM_FORWARD_DECL(using Recti64 = TRect<int64>);
MM_FORWARD_DECL(using Rectui64 = TRect<uint64>);

MM_NAMESPACE_END()
