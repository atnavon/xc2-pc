#pragma once

#include "layer.h"

#include "Obj.h"

#include "mm/Bitmap.h"

MM_NAMESPACE(layer)

class SortManager
{
public:
	explicit SortManager(uint32 InLayer2DCount, uint32 InLayer3DCount);
	~SortManager();
	void BeginUpdate();
	void EndUpdate();
	void Render();
	void AddObj2D(layer::SortObj* InSortObj, uint32 InLayerIndex);
	void AddObj3D(layer::SortObj* InSortObj, float InDepth);
	void AddObj(layer::SortObj* InSortObj, uint32 InLayerIndex, layer::SortObj** InLayerHeads, layer::SortObj** InLayerTails, mm::Bitmap32& InLayerBitmap);
	void SetRenderGroup(layer::RenderGroup InGroup);
	layer::RenderGroup GetRenderGroup() const;
	const layer::RenderGroups& GetRenderGroups() const;

private:
	uint32 Layer2DCount = 0;
	uint32 Layer3DCount = 0;
	float DepthRange = 300.0f;
	float DepthExponent = 0.8f;
	layer::SortObj* RenderListHead = nullptr;
	layer::SortObj* RenderListTail = nullptr;
	layer::SortObj** LayerHeads2D = nullptr;
	layer::SortObj** LayerTails2D = nullptr;
	mm::Bitmap32 LayersBitmap2D;
	layer::SortObj** LayerHeads3D = nullptr;
	layer::SortObj** LayerTails3D = nullptr;
	mm::Bitmap32 LayersBitmap3D;
	layer::RenderGroup RenderGroup = layer::RenderGroup_UI;
	layer::RenderGroups RenderGroups;
	void* WorkBuffer = nullptr;
};

MM_NAMESPACE_END()
