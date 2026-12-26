#pragma once

#include "layer.h"

MM_NAMESPACE(layer)

class AccMemObj : public mm::NoCopy
{
public:
	explicit AccMemObj(layer::Obj* InObj);
	uint32 GetMemWidth();
	uint32 GetMemHeight();
	void* GetMemBuffer();
	void FlushMemBuffer();
	void SetRender(bool bInEnable);
	grlib::Texture* GetTexture();

private:
	layer::ObjTopMem* MemObj = nullptr;
};

MM_NAMESPACE_END()
