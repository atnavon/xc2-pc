#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

class GfAppendHandles
{
public:
	GfAppendHandles();
	~GfAppendHandles();
	void DestroyObjHandles();
	void SetObjHandle(uint32 InIndex, GfObjHandle InObjHandle);
	GfObjHandle GetObjHandle(uint32 InIndex) const;
	GfObjHandle GetObjHandle(uint32 InIndex, uint8 InAlternate) const;
	void RemoveObjHandle(GfObjHandle InObjHandle);
	uint32 FindObjHandle(GfObjHandle InObjHandle) const;
	void SetAlpha(float InAlpha);
	void ReceiveMessage(fw::MessageObj* InSender, fw::Message& InMessage);
	bool IsEmpty() const;
	bool IsValid(uint32 InIndex) const;
	bool IsHideModel(GfObjHandle InObjHandle) const;
	void SetAlternate(bool bInEnable);
	bool IsAlternate() const;

protected:
	uint8 Alternate = 0;
	GfObjHandle ObjHandles[2][GF_APPEND_MAX] = {};
};

MM_NAMESPACE_END()
