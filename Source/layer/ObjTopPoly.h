#pragma once

#include "layer.h"

#include "Obj.h"
#include "SortObj.h"
#include "TextureList.h"

#include "grlib/Buffer2.h"

MM_NAMESPACE(layer)

enum PolyPrimitive : uint8
{
	PolyPrimitive_TriangleList,
	PolyPrimitive_TriangleFan,
};

enum PolyFlag : uint8
{
	PolyFlag_PendingVertexDataEven,
	PolyFlag_PendingVertexDataOdd,
	PolyFlag_PendingIndexDataEven,
	PolyFlag_PendingIndexDataOdd,
	PolyFlag_PendingDrawDataEven,
	PolyFlag_PendingDrawDataOdd,
	PolyFlag_COUNT,
};

MM_ENUM_BITMAP(PolyFlag, PolyFlags);

class ObjTopPoly : public layer::Obj
{
public:
	explicit ObjTopPoly(const mm::Vec2i16& InPixelSize, uint16 InVertexCount, uint32 InIndexCount, layer::PolyPrimitive InPrimitive);
	virtual ~ObjTopPoly() override;
	virtual void Render() override;
	virtual void UpdateSetup() override;
	virtual void UpdateParams(layer::View* InView, const layer::Matrix& InMatrix, const layer::Color& InColor) override;
	virtual void AddRenderList(layer::SortManager& InSortManager, bool bInAllow3D) override;
	void Initialize(uint16 InVertexCount, uint32 InIndexCount, layer::PolyPrimitive InPrimitive);
	void SetTextureData(const void* InBinData);
	void SetTexture(grlib::Texture* InTexture);
	void LockVertexData();
	void LockIndexData();
	void UnlockVertexData();
	void UnlockIndexData();
	void SetVertex(uint32 InIndex, const mm::Vec2& InPos, const mm::Vec2& InUV, uint32 InColor);
	void SetIndex(uint32 InIndex, uint16 InValue);
	void SetDrawData(uint16 InFirstIndex, uint16 InIndexCount);

private:
	layer::View* View = nullptr;
	layer::PolyFlags PolyFlags;
	uint16 VertexCount = 0;
	uint16 IndexCount = 0;
	uint8 DrawVertexBufferDblNow = 0;
	uint8 DrawIndexBufferDblNow = 0;
	uint16 PendingFirstDrawIndex_Dbl[2] = {};
	uint16 PendingDrawIndexCount_Dbl[2] = {};
	uint16 FirstDrawIndex = 0;
	uint16 DrawIndexCount = 0;
	void* LockedVertexData = nullptr;
	void* LockedIndexData = nullptr;
	grlib::Texture* Texture = nullptr;
	grlib::VertexBuffer* VertexBuffer_Dbl[2] = {};
	grlib::IndexBuffer* IndexBuffer_Dbl[2] = {};
	void* VertexData_Dbl[2] = {};
	void* IndexData_Dbl[2] = {};
	layer::TextureList TextureList;
	grlib::Buffer2 ParamsUniformBlock;
	layer::SortObj SortObj;
	void* WorkBuffer = nullptr;
};

MM_NAMESPACE_END()
