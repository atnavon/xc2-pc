#include "DrShdVertexFetchManager.h"

#include "DrManager.h"
#include "DrMdoMaterialBinary.h"
#include "DrShdVertexFetch.h"

ml::DrShdVertexFetchManager::DrShdVertexFetchManager(ml::DrManager* InDrawManager)
{
	DrawManager = InDrawManager;
}

ml::DrShdVertexFetchManager::~DrShdVertexFetchManager()
{
	VertexFetches.DeleteAll(ml::DrManager::Get().GetClassMem());
}

ml::DrShdVertexFetch* ml::DrShdVertexFetchManager::CreateVertexFetch(uint32 InInputCount, const ml::bin::DrMdoFetchInput* InBinInputs)
{
	uint64 InputBitmap = 0;

	for (uint32 i = 0; i < InInputCount; ++i)
	{
		mm::Bit::Set(InputBitmap, InBinInputs[i].Type);
	}

	for (ml::DrShdVertexFetch* VertexFetch : VertexFetches)
	{
		if (VertexFetch->IsSameLayout(InputBitmap, InInputCount, InBinInputs))
		{
			VertexFetch->AddRef();

			return VertexFetch;
		}
	}

	ml::DrShdVertexFetch* VertexFetch = mm::New<ml::DrShdVertexFetch>(MM_TAG_ALLOC(ml::DrManager::Get().GetClassMem()), InInputCount, InputBitmap, InBinInputs);

	VertexFetches.Add(VertexFetch);

	return VertexFetch;
}

void ml::DrShdVertexFetchManager::ReleaseVertexFetch(ml::DrShdVertexFetch* InVertexFetch)
{
	if (not InVertexFetch->DecRef())
	{
		VertexFetches.Delete(ml::DrManager::Get().GetClassMem(), InVertexFetch);
	}
}
