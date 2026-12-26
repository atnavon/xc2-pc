#pragma once

#include "fw.h"

#include "mm/InlineString.h"
#include "mm/InlineVector.h"
#include "mm/RefObj.h"
#include "mm/Vector.h"

MM_NAMESPACE(fw)

enum EffectAnimAttachType : uint16
{
	EffectAnimAttachType_None = 0,
	EffectAnimAttachType_Follow = 1,
	EffectAnimAttachType_Free = 2,
	EffectAnimAttachType_WeaponRightFollow = 3,
	EffectAnimAttachType_WeaponRightFree = 4,
	EffectAnimAttachType_WeaponLeftFollow = 5,
	EffectAnimAttachType_WeaponLeftFree = 6,
	EffectAnimAttachType_TargetFollow1 = 7,
	EffectAnimAttachType_TargetFollow2 = 8,
	EffectAnimAttachType_TargetFollow3 = 9,
	EffectAnimAttachType_FollowNoUpdate = 10,
	EffectAnimAttachType_TargetNoUpdate = 11,
};

struct EffectNotifyTable
{
	void* Data = nullptr;
	uint32 Size = 0;
};

struct EffectNotifyPackParams
{
	mm::MemHandle MemHandle;
	mm::InlineVector<fw::EffectNotifyTable, 101> Tables;
};

enum EffectNotifyType : uint32
{
	EffectNotifyType_Setup,
	EffectNotifyType_Frame,
	EffectNotifyType_Combat,
	EffectNotifyType_WeaponChange,
	EffectNotifyType_Footstep,
	EffectNotifyType_EnterLeave,
	EffectNotifyType_FrameStartEnd,
	EffectNotifyType_FrameStartEndLeave,
	EffectNotifyType_ProgHit,
	EffectNotifyType_ProgBuff,
};

struct EffectNotify
{
	mm::Str32 StartStateName;
	float StartFrame = 0.0f;
	mm::Str32 EndStateName;
	float EndFrame = 0.0f;
	mm::Str32 EffectName;
	mm::Str32 BoneName;
	mm::Str32 BaseStateName;
	float Duration = 0.0f;
	float Scale = 1.0f;
	mm::Vec3 Position = mm::Vec3::Zero;
	mm::Vec3 Rotation = mm::Vec3::Zero;
	bool bGlobalSpeed = false;
	bool bWeaponAlpha = false;
	bool bGlobalPosition = false;
	bool bGlobalRotation = false;
	bool bGlobalScale = false;
	bool bCancelable = false;
	uint8 WeaponTrailIndex = 0;
	uint32 Tag = 0;
	fw::EffectNotifyType Type = fw::EffectNotifyType_Setup;
	fw::EffectAnimAttachType AttachType = fw::EffectAnimAttachType_None;
	fw::EffectHandle Handle;
};

class EffectNotifyPack : public mm::RefObj
{
public:
	static fw::EffectNotifyPack* Create(const fw::EffectNotifyPackParams& InParams);

	explicit EffectNotifyPack(mm::MemHandle InMemHandle);
	virtual ~EffectNotifyPack() override;
	void RegisterNotifies(anm::AsmData* InAsmData, uint32 InLayerIndex, const char* InName);
	const mm::Vector<fw::EffectNotify>& GetNotifies() const;

private:
	mm::Vector<fw::EffectNotify> Notifies;
};

MM_NAMESPACE_END()
