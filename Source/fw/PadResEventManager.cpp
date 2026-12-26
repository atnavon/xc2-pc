#include "PadResEventManager.h"

#include "PadResEvent.h"

fw::PadResEventManager::PadResEventManager()
{
}

fw::PadResEventManager::~PadResEventManager()
{
}

void fw::PadResEventManager::Setup(uint32 InResourceCount, mm::MemHandle InMemHandle)
{
	Resources.Initialize(InMemHandle, InResourceCount);
	Resources.Resize(InResourceCount);
}

void fw::PadResEventManager::Cleanup()
{
	Resources.Finalize();
}

void fw::PadResEventManager::SetResource(uint32 InIndex, fw::PadResEvent* InEvent)
{
	MM_ASSERT(InIndex < Resources.GetSize());

	Resources[InIndex] = InEvent;
}

const fw::PadResEvent* fw::PadResEventManager::GetResource(uint32 InIndex) const
{
	MM_ASSERT(InIndex < Resources.GetSize());

	return Resources[InIndex];
}

bool fw::PadResEventManager::GetActionButton(uint32 InResourceIndex, const char* InActionName, uint32 InActionIndex, uint32 InKeyIndex, ml::PadButton& OutButton) const
{
	const fw::PadResEvent* Resource = GetResource(InResourceIndex);

	for (const fw::PadResEventActionInfo& ActionInfo : Resource->GetActionInfos())
	{
		if (mm::String::Equals(ActionInfo.Name, InActionName)
			and InActionIndex < ActionInfo.Actions.GetSize()
			and InKeyIndex < ActionInfo.Actions[InActionIndex].Keys.GetSize())
		{
			OutButton = fw::PadResEvent::GetPadButton(ActionInfo.Actions[InActionIndex].Keys[InKeyIndex].RawKeyIndex);

			return true;
		}
	}

	return false;
}
