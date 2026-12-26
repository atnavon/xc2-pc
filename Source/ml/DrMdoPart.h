#pragma once

#include "ml.h"

MM_NAMESPACE(ml)

enum DrMdoPartFlag : uint8
{
	DrMdoPartFlag_PendingAlphaEven,
	DrMdoPartFlag_PendingAlphaOdd,
	DrMdoPartFlag_Clip,
	DrMdoPartFlag_CameraOverlapClip,
	DrMdoPartFlag_DispAlpha,
	DrMdoPartFlag_DispOpaque,
	DrMdoPartFlag_COUNT,
};

MM_ENUM_BITMAP(DrMdoPartFlag, DrMdoPartFlags);

class DrMdoPart : public mm::NoCopy
{
public:
	void Update(bool bInCameraOverlap);
	const char* GetName() const;
	uint32 GetVolumeFadeMeshIndex() const;
	float GetAlpha(bool bInPending = false) const;
	bool IsDisp() const;
	void SetName(const char* InName);
	void SetBoneName(const char* InName);
	void SetHideOnCameraOverlap(bool bInEnable);
	void SetVolumeFadeMeshIndex(uint8 InIndex);
	void ResetAlpha(float InAlpha);
	void SetAlpha(float InAlpha);

private:
	const char* Name = nullptr;
	const char* BoneName = nullptr;
	ml::DrMdoPartFlags Flags;
	float Alpha = 0.0f;
	float PendingAlpha_Dbl[2] = {};
	uint8 VolumeFadeMeshIndex = 0;
};

MM_NAMESPACE_END()
