#pragma once

#include "anm.h"

#include "AsmClipData.h"

#include "mm/Vector.h"

MM_NAMESPACE(anm)

class AsmStateData
{
public:
	AsmStateData();
	~AsmStateData();
	void Setup(const anm::ResAsmState* InResState, anm::IResResolver* InResolver, mm::MemHandle InMemHandle);
	void Cleanup();
	void SetEnterNotify(uint32 InLayerIndex, const anm::AsmNotify& InNotify);
	void SetLeaveNotify(uint32 InLayerIndex, const anm::AsmNotify& InNotify);
	void SetFrameNotify(uint32 InLayerIndex, uint32 InClipIndex, float InFrame, const anm::AsmNotify& InNotify);
	void SortNotifies(uint32 InLayerIndex);
	const anm::ResAsmState* GetResState() const;
	const mm::Vector<anm::AsmClipData>& GetClips() const;
	const mm::Vector<anm::AsmNotify>& GetEnterNotifies(uint32 InLayerIndex) const;
	const mm::Vector<anm::AsmNotify>& GetLeaveNotifies(uint32 InLayerIndex) const;

private:
	const anm::ResAsmState* ResState = nullptr;
	mm::Vector<anm::AsmClipData> Clips;
	mm::Vector<anm::AsmNotify> EnterNotifies[anm::NOTIFY_LAYER_MAX];
	mm::Vector<anm::AsmNotify> LeaveNotifies[anm::NOTIFY_LAYER_MAX];
};

MM_NAMESPACE_END()
