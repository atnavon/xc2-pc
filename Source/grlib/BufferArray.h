#pragma once

#include "grlib.h"

#include "Buffer1.h"

MM_NAMESPACE(grlib)

MM_FORWARD_TEMPLATE template <typename TBufferType>
class BufferArray : public mm::NoCopy
{
public:
	~BufferArray()
	{
		Finalize();
	}

	void Initialize(uint32 InBufferCount, uint32 InSize, grlib::BufferUsageFlags InUsageFlags, grlib::BufferAccessFlags InAccessFlags)
	{
		for (uint32 i = 0; i < InBufferCount; ++i)
		{
			ReserveBuffer(InSize, InUsageFlags);
		}

		BeginInitialize(InBufferCount, InUsageFlags, InAccessFlags);

		for (uint32 i = 0; i < InBufferCount; ++i)
		{
			AddBuffer(InSize, InUsageFlags, InAccessFlags);
		}

		EndInitialize();
	}

	void Finalize()
	{
		for (uint32 i = 0; i < BufferCount; ++i)
		{
			Buffers[i].Finalize();
		}

		mm::SafeDeleteN(grlib::Mem_System, Buffers, BufferCount);

		BufferCount = 0;
		ParentBuffer.Finalize();
	}

	void ReserveBuffer(uint32 InSize, grlib::BufferUsageFlags InUsageFlags)
	{
		MM_ASSERT(not BufferCursor);

		DataCursor = TBufferType::GetAlignedSize(DataCursor, InUsageFlags);
		DataCursor += TBufferType::GetStorageSize(InSize, InUsageFlags);
	}

	void BeginInitialize(uint32 InBufferCount, grlib::BufferUsageFlags InUsageFlags, grlib::BufferAccessFlags InAccessFlags)
	{
		MM_ASSERT(not BufferCursor);
		MM_ASSERT(DataCursor);

		Finalize();

		BufferCount = InBufferCount;
		Buffers = mm::NewN<TBufferType>(MM_TAG_ALLOC(grlib::Mem_System), BufferCount);

		ParentBuffer.Initialize(DataCursor, InUsageFlags, InAccessFlags);
		DataCursor = 0;
		BufferCursor = 0;
	}

	void EndInitialize()
	{
		MM_ASSERT(DataCursor == ParentBuffer.GetSize());
		MM_ASSERT(BufferCursor == BufferCount);

		DataCursor = 0;
		BufferCursor = 0;
	}

	TBufferType* AddBuffer(uint32 InSize, grlib::BufferUsageFlags InUsageFlags, grlib::BufferAccessFlags InAccessFlags)
	{
		MM_ASSERT(BufferCursor < BufferCount);
		MM_ASSERT(DataCursor < ParentBuffer.GetSize());

		DataCursor = TBufferType::GetAlignedSize(DataCursor, InUsageFlags);

		TBufferType* Buffer = &Buffers[BufferCursor];

		Buffer->Initialize(&ParentBuffer, DataCursor, InSize, InUsageFlags, InAccessFlags);

		DataCursor += TBufferType::GetStorageSize(InSize, InUsageFlags);
		BufferCursor++;

		return Buffer;
	}

	TBufferType* AddBuffer(const void* InData, uint32 InSize, grlib::BufferUsageFlags InUsageFlags, grlib::BufferAccessFlags InAccessFlags)
	{
		MM_ASSERT(BufferCursor < BufferCount);
		MM_ASSERT(DataCursor < ParentBuffer.GetSize());

		DataCursor = TBufferType::GetAlignedSize(DataCursor, InUsageFlags);

		TBufferType* Buffer = &Buffers[BufferCursor];

		Buffer->Initialize(&ParentBuffer, InData, DataCursor, InSize, InUsageFlags, InAccessFlags);

		DataCursor += TBufferType::GetStorageSize(InSize, InUsageFlags);
		BufferCursor++;

		return Buffer;
	}

	TBufferType* AddBufferUninitialized()
	{
		MM_ASSERT(BufferCursor < BufferCount);

		TBufferType* Buffer = &Buffers[BufferCursor];

		BufferCursor++;

		return Buffer;
	}

	void Flush()
	{
		ParentBuffer.Flush();
	}

	void SetDebugName(const char* InName)
	{
		ParentBuffer.SetDebugName(InName);
	}

	TBufferType* Get(uint32 InIndex)
	{
		MM_ASSERT(InIndex < BufferCount);

		return &Buffers[InIndex];
	}

	uint32 GetBufferCount() const
	{
		return BufferCursor;
	}

protected:
	TBufferType* Buffers = nullptr;
	grlib::Buffer1 ParentBuffer;
	uint32 DataCursor = 0;
	uint16 BufferCursor = 0;
	uint16 BufferCount = 0;
};

MM_FORWARD_DECL(using BufferArray1 = grlib::BufferArray<grlib::Buffer1>);
MM_FORWARD_DECL(using BufferArray2 = grlib::BufferArray<grlib::Buffer2>);
MM_FORWARD_DECL(using BufferArray3 = grlib::BufferArray<grlib::Buffer3>);

MM_NAMESPACE_END()
