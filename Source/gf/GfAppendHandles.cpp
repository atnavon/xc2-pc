#include "GfAppendHandles.h"

#include "GfObj.h"
#include "GfObjAcc.h"
#include "GfObjUtil.h"

GfAppendHandles::GfAppendHandles()
{
}

GfAppendHandles::~GfAppendHandles()
{
}

void GfAppendHandles::DestroyObjHandles()
{
	for (uint32 i = 0; i < GF_APPEND_MAX; ++i)
	{
		if (ObjHandles[0][i])
		{
			GfObjUtil::Destroy(ObjHandles[0][i]);

			ObjHandles[0][i] = GfObjHandle();
		}
	}

	for (uint32 i = 0; i < GF_APPEND_MAX; ++i)
	{
		if (ObjHandles[1][i])
		{
			GfObjUtil::Destroy(ObjHandles[1][i]);

			ObjHandles[1][i] = GfObjHandle();
		}
	}
}

void GfAppendHandles::SetObjHandle(uint32 InIndex, GfObjHandle InObjHandle)
{
	ObjHandles[Alternate][InIndex] = InObjHandle;
}

GfObjHandle GfAppendHandles::GetObjHandle(uint32 InIndex) const
{
	return ObjHandles[Alternate][InIndex];
}

GfObjHandle GfAppendHandles::GetObjHandle(uint32 InIndex, uint8 InAlternate) const
{
	return ObjHandles[InAlternate][InIndex];
}

void GfAppendHandles::RemoveObjHandle(GfObjHandle InObjHandle)
{
	for (uint32 i = 0; i < GF_APPEND_MAX; ++i)
	{
		if (ObjHandles[0][i] == InObjHandle)
		{
			ObjHandles[0][i] = GfObjHandle();
		}
	}

	for (uint32 i = 0; i < GF_APPEND_MAX; ++i)
	{
		if (ObjHandles[1][i] == InObjHandle)
		{
			ObjHandles[1][i] = GfObjHandle();
		}
	}
}

uint32 GfAppendHandles::FindObjHandle(GfObjHandle InObjHandle) const
{
	for (uint32 i = 0; i < GF_APPEND_MAX; ++i)
	{
		if (ObjHandles[Alternate][i] == InObjHandle)
		{
			return i;
		}
	}

	return NO_INDEX;
}

void GfAppendHandles::SetAlpha(float InAlpha)
{
	for (uint32 i = 0; i < GF_APPEND_MAX; ++i)
	{
		if (ObjHandles[Alternate][i])
		{
			GfObjAcc ObjAcc(ObjHandles[Alternate][i]);

			ObjAcc.SetAlphaNormal(InAlpha);
		}
	}
}

void GfAppendHandles::ReceiveMessage(fw::MessageObj* InSender, fw::Message& InMessage)
{
	for (uint32 i = 0; i < GF_APPEND_MAX; ++i)
	{
		if (GfObj* Obj = GfObjUtil::GetObj(ObjHandles[Alternate][i]))
		{
			Obj->ReceiveMessage(InSender, InMessage);
		}
	}
}

bool GfAppendHandles::IsEmpty() const
{
	for (uint32 i = 0; i < GF_APPEND_MAX; ++i)
	{
		if (ObjHandles[Alternate][i])
		{
			return false;
		}
	}

	return true;
}

bool GfAppendHandles::IsValid(uint32 InIndex) const
{
	return ObjHandles[Alternate][InIndex] != GfObjHandle();
}

bool GfAppendHandles::IsHideModel(GfObjHandle InObjHandle) const
{
	for (uint32 i = 0; i < GF_APPEND_MAX; ++i)
	{
		if (ObjHandles[0][i] == InObjHandle)
		{
			return IsAlternate();
		}
	}

	for (uint32 i = 0; i < GF_APPEND_MAX; ++i)
	{
		if (ObjHandles[1][i] == InObjHandle)
		{
			return not IsAlternate();
		}
	}

	return false;
}

void GfAppendHandles::SetAlternate(bool bInEnable)
{
	Alternate = bInEnable ? 1 : 0;
}

bool GfAppendHandles::IsAlternate() const
{
	return Alternate != 0;
}
