#pragma once

#include "event.h"

#include "RchaNode.h"

MM_NAMESPACE(event)

enum RchaCameraEffTrack : uint32
{
	RchaCameraEffTrack_ColorFilter,
	RchaCameraEffTrack_ColorFilterNearId,
	RchaCameraEffTrack_ColorFilterFarId,
	RchaCameraEffTrack_ColorFilterDuration,
	RchaCameraEffTrack_COUNT,
};

class RchaCameraEff : public event::RchaNode
{
public:
	RchaCameraEff();
	virtual ~RchaCameraEff() override;
	virtual bool Initialize(const void* InBinData) override;
	float GetValue(event::RchaCameraEffTrack InTrack, float InFrame, float InDefaultValue, event::RchaNodeSampleFlags InFlags = event::RchaNodeSampleFlag_None) const;
	int32 GetValueInt(event::RchaCameraEffTrack InTrack, float InFrame, int32 InDefaultValue, event::RchaNodeSampleFlags InFlags = event::RchaNodeSampleFlag_None) const;
	bool GetValueBool(event::RchaCameraEffTrack InTrack, float InFrame, bool bInDefaultValue, event::RchaNodeSampleFlags InFlags = event::RchaNodeSampleFlag_None) const;
	uint32 GetColorFilter(float InFrame) const;
	uint32 GetColorFilterNearId(float InFrame) const;
	uint32 GetColorFilterFarId(float InFrame) const;
	float GetColorFilterDuration(float InFrame) const;

private:
	uint32 TrackIndices[event::RchaCameraEffTrack_COUNT];
	bool bAnyTracks = false;
};

MM_NAMESPACE_END()
