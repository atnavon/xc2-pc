#include "LayerManager.h"

#include "Framework.h"

#include "layer/Manager.h"

fw::LayerManager::LayerManager()
{
}

fw::LayerManager::~LayerManager()
{
}

bool fw::LayerManager::Initialize()
{
	if (not Impl)
	{
		Impl = mm::New<layer::Manager>(MM_TAG_ALLOC(fw::Mem_System), fw::Framework::Get().GetScene(), fw::Mem_System, 0xE00000);
	}

	return true;
}

bool fw::LayerManager::Finalize()
{
	mm::SafeDelete(fw::Mem_System, Impl);

	return true;
}

void fw::LayerManager::Tail()
{
	if (Impl)
	{
		Impl->Tail();
	}
}
