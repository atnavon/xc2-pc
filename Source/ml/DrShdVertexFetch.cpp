#include "DrShdVertexFetch.h"

#include "DrManager.h"
#include "DrMdoMaterialBinary.h"

ml::DrShdVertexFetch::DrShdVertexFetch(uint32 InInputCount, uint64 InInputBitmap, const ml::bin::DrMdoFetchInput* InBinInputs)
{
	InputBitmap = InInputBitmap;
	InputCount = InInputCount;
	Inputs = mm::NewN<ml::bin::DrMdoFetchInput>(MM_TAG_ALLOC(ml::DrManager::Get().GetClassMem()), InInputCount);

	mm::Mem::CopyN(Inputs, InBinInputs, InInputCount);

	InitializeModel(InInputCount, InBinInputs);
}

ml::DrShdVertexFetch::~DrShdVertexFetch()
{
	mm::DeleteN(ml::DrManager::Get().GetClassMem(), Inputs, InputCount);
}

uint32 ml::DrShdVertexFetch::AddRef()
{
	RefCount++;

	return RefCount;
}

uint32 ml::DrShdVertexFetch::DecRef()
{
	if (RefCount > 0)
	{
		--RefCount;
	}

	return RefCount;
}

bool ml::DrShdVertexFetch::IsSameLayout(uint64 InInputBitmap, uint32 InInputCount, const ml::bin::DrMdoFetchInput* InBinInputs) const
{
	if (InputBitmap != InInputBitmap or InputCount != InInputCount)
	{
		return false;
	}

	for (uint32 i = 0; i < InInputCount; ++i)
	{
		if (Inputs[i].Type != InBinInputs[i].Type or Inputs[i].Offset != InBinInputs[i].Offset)
		{
			return false;
		}
	}

	return true;
}
