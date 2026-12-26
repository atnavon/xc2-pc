#pragma once

#include "layer.h"

#include "mm/IntrusiveList.h"

MM_NAMESPACE(layer)

class GeometryData : public mm::NoCopy
{
public:
	explicit GeometryData(const layer::bin::GeometryData* InBinData, layer::GeometryManager* InManager);
	~GeometryData();
	uint32 AddRef();
	uint32 DecRef();
	void Initialize(const layer::bin::GeometryData* InBinData);
	void Finalize();
	void Release();
	void Begin();
	void BindVertexBuffer(uint32 InIndex);
	void DrawIndexBuffer(uint32 InIndex);
	const layer::bin::GeometryData* GetBinData();

private:
	MM_INTRUSIVE_LIST_OBJ(layer::GeometryData);
	layer::GeometryManager* Manager = nullptr;
	const layer::bin::GeometryData* BinData = nullptr;
	const layer::bin::VertexBuffer* BinVertexBuffers = nullptr;
	const layer::bin::IndexBuffer* BinIndexBuffers = nullptr;
	uint32 RefCount = 1;
	int16 BoundVertexBufferIndex = NO_INDEX;
	grlib::Buffer1* DataBuffer = nullptr;
	grlib::VertexBuffer* VertexBuffers = nullptr;
	grlib::IndexBuffer* IndexBuffers = nullptr;
	uint32 VertexBufferCount = 0;
	uint32 IndexBufferCount = 0;
	void* WorkBuffer = nullptr;
};

MM_NAMESPACE_END()
