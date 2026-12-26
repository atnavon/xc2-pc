#pragma once

#include "layer.h"

MM_NAMESPACE(layer)

class AccPolyObj : public mm::NoCopy
{
public:
	explicit AccPolyObj(layer::Obj* InObj);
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
	layer::ObjTopPoly* PolyObj = nullptr;
};

MM_NAMESPACE_END()
