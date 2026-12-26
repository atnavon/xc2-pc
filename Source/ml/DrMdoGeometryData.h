#pragma once

#include "ml.h"

#include "mm/IntrusiveList.h"

MM_NAMESPACE(ml)

class DrMdoGeometryData : public mm::NoCopy
{
public:
	explicit DrMdoGeometryData(const ml::bin::DrMdoGeometryData* InBinData);
	explicit DrMdoGeometryData(ml::DrStreamingList* InStreamingList);
	~DrMdoGeometryData();
	uint32 AddRef();
	uint32 DecRef();
	void Initialize(const ml::bin::DrMdoGeometryData* InBinData);
	void Finalize();
	void Update();
	void ClearBoundVertexData();
	void BindVertexData(uint32 InVertexBufferIndex);
	void BindEtcVertexData(uint32 InVertexBufferIndex);
	void BindMorphVertexData(uint32 InVertexBufferIndex, grlib::BufferArray1* InMorphBuffers);
	void DrawIndexData(uint32 InIndexBufferIndex);
	void DrawIndexDataInstanced(uint32 InIndexBufferIndex, uint32 InInstanceCount);
	ml::DrStreamingList* GetStreamingList() const;
	const ml::bin::DrMdoGeometryData* GetBinGeometryData() const;
	const ml::bin::DrMdoWeightData* GetBinWeightData() const;
	const ml::bin::DrMdoWeightGroup* GetBinWeightGroup(ml::bin::DrMdoWeightPass InPass, uint32 InLodLevel) const;
	grlib::Buffer1* GetBaseBuffer() const;
	grlib::VertexBuffer* GetVertexBuffer(uint32 InIndex) const;
	grlib::VertexBuffer* GetParticleMeshVertexBuffer() const;
	grlib::Buffer1* GetParticleMeshUniformBlock() const;

private:
	MM_INTRUSIVE_LIST_OBJ(ml::DrMdoGeometryData);
	ml::DrStreamingList* StreamingList = nullptr;
	const ml::bin::DrMdoGeometryData* BinGeometryData = nullptr;
	const ml::bin::DrMdoWeightData* BinWeightData = nullptr;
	const ml::bin::DrMdoExtBufferInfo* BinExtBufferInfos = nullptr;
	const ml::bin::DrMdoMorphBuffer* BinMorphBuffers = nullptr;
	uint32 RefCount = 1;
	uint32 VertexBufferCount = 0;
	uint32 EtcVertexBufferCount = 0;
	uint32 IndexBufferCount = 0;
	grlib::Buffer1* BaseBuffer;
	grlib::VertexBuffer* VertexBuffers = nullptr;
	grlib::VertexBuffer* EtcVertexBuffers = nullptr;
	grlib::VertexBuffer* ParticleMeshVertexBuffer = nullptr;
	grlib::Buffer1* ParticleMeshUniformBlock = nullptr;
	grlib::IndexBuffer* IndexBuffers = nullptr;
	uint32 BoundVertexBufferIndex = NO_INDEX;
	uint32 BoundEtcVertexBufferIndex = NO_INDEX;
	uint32 BoundMorphVertexBufferIndex = NO_INDEX;
	void* WorkBuffer = nullptr;
};

MM_NAMESPACE_END()
