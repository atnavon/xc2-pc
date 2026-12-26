#pragma once

#include "fw.h"

MM_NAMESPACE(fw)

struct EffectResNotify
{
	char StartStateName[64];
	char EndStateName[64];
	char EffectName[60];
	MM_UNUSED_FIELD(uint8);
	bool bGlobalPosition;
	bool bGlobalRotation;
	bool bGlobalScale;
	char BoneName[28];
	DirectX::XMFLOAT3 Position;
	DirectX::XMFLOAT3 Rotation;
	uint8 WeaponTrailIndex;
	MM_UNUSED_FIELD(uint8);
	bool bWeaponAlpha;
	bool bGlobalSpeed;
	float Duration;
	fw::EffectAnimAttachType AttachType;
	float StartFrame;
	float EndFrame;
	float Scale;
	MM_UNUSED_FIELD(uint32);
	uint32 Tag;
	MM_UNUSED_FIELD(uint8);
	MM_UNUSED_FIELD(uint8);
	MM_UNUSED_FIELD(uint8);
	bool bCancelable;
};

MM_NAMESPACE_END()
