#include "AccMemObj.h"

#include "ObjTopMem.h"

layer::AccMemObj::AccMemObj(layer::Obj* InObj)
{
	MM_ASSERT(InObj->GetType() == layer::Type_Mem);
	MemObj = mm::BaseCast<layer::ObjTopMem>(InObj);
}

uint32 layer::AccMemObj::GetMemWidth()
{
	return MemObj->GetMemWidth();
}

uint32 layer::AccMemObj::GetMemHeight()
{
	return MemObj->GetMemHeight();
}

void* layer::AccMemObj::GetMemBuffer()
{
	return MemObj->GetMemBuffer();
}

void layer::AccMemObj::FlushMemBuffer()
{
	return MemObj->FlushMemBuffer();
}

void layer::AccMemObj::SetRender(bool bInEnable)
{
	MemObj->SetRender(bInEnable);
}

grlib::Texture* layer::AccMemObj::GetTexture()
{
	return MemObj->GetTexture();
}
