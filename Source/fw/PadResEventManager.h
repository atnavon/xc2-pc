#pragma once

#include "fw.h"

#include "mm/PtrSingleton.h"
#include "mm/Vector.h"

MM_NAMESPACE(fw)

class PadResEventManager : public mm::PtrSingleton<fw::PadResEventManager>
{
public:
	PadResEventManager();
	virtual ~PadResEventManager() override;
	void Setup(uint32 InResourceCount, mm::MemHandle InMemHandle);
	void Cleanup();
	void SetResource(uint32 InIndex, fw::PadResEvent* InEvent);
	const fw::PadResEvent* GetResource(uint32 InIndex) const;
	bool GetActionButton(uint32 InResourceIndex, const char* InActionName, uint32 InActionIndex, uint32 InKeyIndex, ml::PadButton& OutButton) const;

private:
	mm::Vector<mm::Ref<fw::PadResEvent>> Resources;
};

MM_NAMESPACE_END()
