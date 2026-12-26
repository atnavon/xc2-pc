#pragma once

#include "anm.h"

#include "AsmCommon.h"

#include "mm/Vector.h"

MM_NAMESPACE(anm)

class AsmClipData
{
public:
	AsmClipData();
	~AsmClipData();
	void Setup(const anm::ResAsmClip* InResClip, anm::IResResolver* InResolver, mm::MemHandle InMemHandle);
	void Cleanup();
	void SetFrameNotify(uint32 InLayerIndex, float InFrame, const anm::AsmNotify& InNotify);
	void SortNotifies(uint32 InLayerIndex);
	bool GetLocomotionReference(float InTime, anm::Transform& OutTransform) const;
	bool GetLocomotionDeltaReference(float InStartTime, float InEndTime, anm::Transform& OutTransform) const;
	const anm::ResAsmClip* GetResClip() const;
	const anm::Binding* GetBinding() const;
	float GetStartTime() const;
	float GetDuration() const;
	bool IsNeedSortNotifies() const;
	const mm::Vector<anm::AsmFrameNotify>& GetFrameNotifies(uint32 InLayerIndex) const;

private:
	const anm::ResAsmClip* ResClip = nullptr;
	anm::Binding* Binding = nullptr;
	float StartTime = 0.0f;
	float Duration = 0.0f;
	bool bNewNotifies = false;
	mm::Vector<anm::AsmFrameNotify> FrameNotifies[anm::NOTIFY_LAYER_MAX];
};

MM_NAMESPACE_END()
