#pragma once

#include "grlib.h"

MM_NAMESPACE(grlib)

class BufferWriter
{
public:
	BufferWriter()
	{
	}

	explicit BufferWriter(grlib::BaseBuffer* InBuffer) = delete;

	explicit BufferWriter(void* InBuffer, uint32 InOffset = 0)
	{
		SetBuffer(InBuffer, InOffset);
	}

	MM_FORCEINLINE void SetBuffer(void* InBuffer, uint32 InOffset = 0)
	{
		Buffer = mm::Mem::Offset(InBuffer, InOffset);
		Cursor = 0;
	}

	MM_FORCEINLINE void SetCursor(uint32 InOffset)
	{
		Cursor = InOffset;
	}

	MM_FORCEINLINE uint32 GetCursor() const
	{
		return Cursor;
	}

	MM_FORCEINLINE void __vectorcall Mat34(mm::Mat44 InValue)
	{
		DirectX::XMFLOAT4X3* Out = mm::Mem::Offset<DirectX::XMFLOAT4X3>(Buffer, Cursor);

		DirectX::XMStoreFloat4x3(Out, InValue.XM);

		Cursor += sizeof(DirectX::XMFLOAT4X3);
	}

	MM_FORCEINLINE void __vectorcall Mat34Transpose(mm::Mat44 InValue)
	{
		DirectX::XMFLOAT3X4* Out = mm::Mem::Offset<DirectX::XMFLOAT3X4>(Buffer, Cursor);

		DirectX::XMStoreFloat3x4(Out, InValue.XM);

		Cursor += sizeof(DirectX::XMFLOAT3X4);
	}

	MM_FORCEINLINE void __vectorcall Mat44(mm::Mat44 InValue)
	{
		DirectX::XMFLOAT4X4* Out = mm::Mem::Offset<DirectX::XMFLOAT4X4>(Buffer, Cursor);

		DirectX::XMStoreFloat4x4(Out, InValue.XM);

		Cursor += sizeof(DirectX::XMFLOAT4X4);
	}

	MM_FORCEINLINE void __vectorcall Mat44Transpose(mm::Mat44 InValue)
	{
		DirectX::XMFLOAT4X4* Out = mm::Mem::Offset<DirectX::XMFLOAT4X4>(Buffer, Cursor);

		DirectX::XMStoreFloat4x4(Out, mm::Mat44::Transpose(InValue).XM);

		Cursor += sizeof(DirectX::XMFLOAT4X4);
	}

	MM_FORCEINLINE void UInt32(uint32 InValue)
	{
		uint32* Out = mm::Mem::Offset<uint32>(Buffer, Cursor);

		Out[0] = InValue;

		Cursor += sizeof(uint32);
	}

	MM_FORCEINLINE void UInt32Array(const uint32* InValues, uint32 InCount)
	{
		uint32* Out = mm::Mem::Offset<uint32>(Buffer, Cursor);

		mm::Mem::CopyN(Out, InValues, InCount);

		Cursor += InCount * sizeof(uint32);
	}

	MM_FORCEINLINE void Float(float InValue)
	{
		float* Out = mm::Mem::Offset<float>(Buffer, Cursor);

		Out[0] = InValue;

		Cursor += sizeof(float);
	}

	MM_FORCEINLINE void FloatArray(const float* InValues, uint32 InCount)
	{
		float* Out = mm::Mem::Offset<float>(Buffer, Cursor);

		mm::Mem::CopyN(Out, InValues, InCount);

		Cursor += InCount * sizeof(float);
	}

	template <uint32 TSize>
	void FloatArray(float(&InValues)[TSize])
	{
		FloatArray(InValues, TSize);
	}

	MM_FORCEINLINE void __vectorcall Vec2(mm::Vec2 InValue)
	{
		Vec2(InValue.X, InValue.Y);
	}

	MM_FORCEINLINE void Vec2(float InX, float InY)
	{
		float* Out = mm::Mem::Offset<float>(Buffer, Cursor);

		Out[0] = InX;
		Out[1] = InY;

		Cursor += 2 * sizeof(float);
	}

	MM_FORCEINLINE void __vectorcall Vec2(const DirectX::XMFLOAT2& InValue)
	{
		Vec2(InValue.x, InValue.y);
	}

	MM_FORCEINLINE void __vectorcall Vec3(mm::Vec3 InValue)
	{
		DirectX::XMFLOAT3* Out = mm::Mem::Offset<DirectX::XMFLOAT3>(Buffer, Cursor);

		DirectX::XMStoreFloat3(Out, InValue.XV);

		Cursor += sizeof(DirectX::XMFLOAT3);
	}

	MM_FORCEINLINE void Vec3(float InX, float InY, float InZ)
	{
		float* Out = mm::Mem::Offset<float>(Buffer, Cursor);

		Out[0] = InX;
		Out[1] = InY;
		Out[2] = InZ;

		Cursor += 3 * sizeof(float);
	}

	MM_FORCEINLINE void __vectorcall Vec3(const DirectX::XMFLOAT3& InValue)
	{
		Vec3(InValue.x, InValue.y, InValue.z);
	}

	MM_FORCEINLINE void __vectorcall Vec3(mm::Col3 InValue)
	{
		Vec3(InValue.R, InValue.G, InValue.B);
	}

	MM_FORCEINLINE void __vectorcall Vec4(mm::Vec4 InValue)
	{
		DirectX::XMFLOAT4* Out = mm::Mem::Offset<DirectX::XMFLOAT4>(Buffer, Cursor);

		DirectX::XMStoreFloat4(Out, InValue.XV);

		Cursor += sizeof(DirectX::XMFLOAT4);
	}

	MM_FORCEINLINE void __vectorcall Vec4(mm::Quat InValue)
	{
		DirectX::XMFLOAT4* Out = mm::Mem::Offset<DirectX::XMFLOAT4>(Buffer, Cursor);

		DirectX::XMStoreFloat4(Out, InValue.XQ);

		Cursor += sizeof(DirectX::XMFLOAT4);
	}

	MM_FORCEINLINE void Vec4(float InX, float InY, float InZ, float InW)
	{
		float* Out = mm::Mem::Offset<float>(Buffer, Cursor);

		Out[0] = InX;
		Out[1] = InY;
		Out[2] = InZ;
		Out[3] = InW;

		Cursor += 4 * sizeof(float);
	}

	MM_FORCEINLINE void __vectorcall Vec4(mm::Col4 InValue)
	{
		Vec4(InValue.R, InValue.G, InValue.B, InValue.A);
	}

	MM_FORCEINLINE void __vectorcall Vec4(const DirectX::XMFLOAT4& InValue)
	{
		Vec4(InValue.x, InValue.y, InValue.z, InValue.w);
	}

	MM_FORCEINLINE void Vec4Array(const mm::Vec4* InValues, uint32 InCount)
	{
		DirectX::XMFLOAT4* Out = mm::Mem::Offset<DirectX::XMFLOAT4>(Buffer, Cursor);

		for (uint32 i = 0; i < InCount; ++i)
		{
			DirectX::XMStoreFloat4(Out, InValues[i].XV);
			Out++;
		}

		Cursor += InCount * sizeof(DirectX::XMFLOAT4);
	}

	template <uint32 TSize>
	void Vec4Array(mm::Vec4(&InValues)[TSize])
	{
		Vec4Array(InValues, TSize);
	}

	MM_FORCEINLINE explicit operator bool() const
	{
		return Buffer != nullptr;
	}

protected:
	void* Buffer = nullptr;
	uint32 Cursor = 0;
};

MM_NAMESPACE_END()
