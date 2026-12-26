#include "AccPolyObj.h"

#include "ObjTopPoly.h"

layer::AccPolyObj::AccPolyObj(layer::Obj* InObj)
{
	MM_ASSERT(InObj->GetType() == layer::Type_Poly);
	PolyObj = mm::BaseCast<layer::ObjTopPoly>(InObj);
}

void layer::AccPolyObj::SetTextureData(const void* InBinData)
{
	PolyObj->SetTextureData(InBinData);
}

void layer::AccPolyObj::SetTexture(grlib::Texture* InTexture)
{
	PolyObj->SetTexture(InTexture);
}

void layer::AccPolyObj::LockVertexData()
{
	PolyObj->LockVertexData();
}

void layer::AccPolyObj::LockIndexData()
{
	PolyObj->LockIndexData();
}

void layer::AccPolyObj::UnlockVertexData()
{
	PolyObj->UnlockVertexData();
}

void layer::AccPolyObj::UnlockIndexData()
{
	PolyObj->UnlockIndexData();
}

void layer::AccPolyObj::SetVertex(uint32 InIndex, const mm::Vec2& InPos, const mm::Vec2& InUV, uint32 InColor)
{
	PolyObj->SetVertex(InIndex, InPos, InUV, InColor);
}

void layer::AccPolyObj::SetIndex(uint32 InIndex, uint16 InValue)
{
	PolyObj->SetIndex(InIndex, InValue);
}

void layer::AccPolyObj::SetDrawData(uint16 InFirstIndex, uint16 InIndexCount)
{
	PolyObj->SetDrawData(InFirstIndex, InIndexCount);
}
