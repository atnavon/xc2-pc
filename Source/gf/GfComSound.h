#pragma once

#include "gf.h"

#include "GfComponent.h"

#include "fw/SoundResSourceManager.h"
#include "fw/SoundUpdater.h"
#include "fw/SoundVariableTable.h"

#include "mm/Function.h"
#include "mm/InlineString.h"
#include "mm/List.h"

MM_NAMESPACE(gf)

inline constexpr char GF_SOUND_VARIABLE_MATERIAL[] = "material";
inline constexpr char GF_SOUND_VARIABLE_ATTRIBUTE[] = "attribute";
inline constexpr char GF_SOUND_VARIABLE_WALL[] = "wall";
inline constexpr char GF_SOUND_VARIABLE_WATER_DEPTH[] = "water_depth";
inline constexpr char GF_SOUND_VARIABLE_WATER_THRESHOLD[] = "water_th";
inline constexpr char GF_SOUND_VARIABLE_MOVE_STATUS[] = "move_status";

using GfSoundNotifyCallback = mm::Delegate<bool(GfComSound*, const fw::SoundResNotify*)>;

enum GfComSoundType : uint32
{
	GfComSoundType_3D,
	GfComSoundType_Bone,
	GfComSoundType_2D,
};

struct GfComSoundInfo
{
	fw::SoundHandle SoundHandle;
	GfComSoundType Type = GfComSoundType_3D;
	mm::Ref<fw::ReferenceFrame> Frame;
	bool bUpdatePosition = true;
	mm::Vec3 Position = mm::Vec3::Zero;
	mm::Str32 SoundName;
	mm::Str32 BoneName;
};

class GfComSound : public GfComponent
{
public:
	MM_RTTI_CHILD(GfComSound, GfComponent);

	GfComSound();
	virtual ~GfComSound() override;
	virtual void ChangeLayer(uint8 InPrevLayerIndex, uint8 InNewLayerIndex) override;
	virtual bool ReceiveMessage(fw::MessageObj* InSender, fw::Message& InMsg) override;
	virtual void Cleanup() override;
	void Setup();
	bool Update();
	void UpdateVariables();
	void SetVariable(const char* InName, int32 InValue);
	bool GetVariable(const char* InName, int32& OutValue);
	bool Play(const char* InSoundName, float InVolume, const mm::Vec3& InPosition, bool bInNoSlow);
	bool Play2D(const char* InSoundName, float InVolume, bool bInNoSlow, bool bInStoppable);
	bool PlayBone(const char* InSoundName, const char* InBoneName, float InVolume, const mm::Vec3& InPosition, bool bInNoSlow);
	bool Stop(const char* InSoundName);
	void Stop(GfComSoundInfo& InSoundInfo);
	void AnimCallback(const GfAsmCallbackData& InData);
	void AsmCallback(GfComAsm* InAsmComponent, const GfAsmCallbackData& InData);
	void EventAnimCallback(GfComEventAnim* InEventAnimComponent, const GfAsmCallbackData& InData);
	void ProcMsgFlushSound(fw::MessageObj* InSender, GfMsgObjFlushSound& InMsg);
	fw::SoundResSourceVolumeCallback& GetVolumeCallback();
	void SetNotifyCallback(const GfSoundNotifyCallback& InCallback);

private:
	bool bSetup = false;
	fw::SoundUpdater Updater;
	GfSoundNotifyCallback NotifyCallback;
	mm::List<GfComSoundInfo> SoundInfos;
	fw::SoundVariableTable VariableTable;
	fw::SoundResSourceVolumeCallback VolumeCallback;
};

MM_NAMESPACE_END()
