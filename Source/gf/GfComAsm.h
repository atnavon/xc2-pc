#pragma once

#include "gf.h"

#include "GfAnimCommon.h"
#include "GfComAnimation.h"

#include "anm/AsmCommon.h"
#include "anm/IAsmListener.h"

#include "fw/AnimAsmPoseSampler.h"
#include "fw/AnimAsmUpdater.h"

#include "mm/Function.h"
#include "mm/Vector.h"

MM_NAMESPACE(gf)

enum GfAsmNotifyLayer : uint32
{
	GfAsmNotifyLayer_System,
	GfAsmNotifyLayer_Field,
	GfAsmNotifyLayer_Battle,
	GfAsmNotifyLayer_Effect,
	GfAsmNotifyLayer_Sound,
};

inline constexpr char GF_ASM_NOTIFY_NAME_SYSTEM[] = "system";
inline constexpr char GF_ASM_NOTIFY_NAME_FIELD[] = "field";
inline constexpr char GF_ASM_NOTIFY_NAME_FIELD_ENEMY[] = "field_en";
inline constexpr char GF_ASM_NOTIFY_NAME_BATTLE[] = "battle";
inline constexpr char GF_ASM_NOTIFY_NAME_BATTLE_ENEMY[] = "battle_en";
inline constexpr char GF_ASM_NOTIFY_NAME_EFFECT[] = "asm_effect";
inline constexpr char GF_ASM_NOTIFY_NAME_SOUND[] = "sound";
inline constexpr char GF_ASM_NOTIFY_NAME_LOOK[] = "look";
inline constexpr char GF_ASM_NOTIFY_NAME_CHANGE_LOOK_AXIS[] = "changeLookAxis";
inline constexpr char GF_ASM_NOTIFY_NAME_WEAPON_ATTACH[] = "weaponAttach";
inline constexpr char GF_ASM_NOTIFY_NAME_WEAPON_DETACH[] = "weaponDetach";
inline constexpr char GF_ASM_NOTIFY_NAME_WEAPON_CHANGE[] = "weaponChange";
inline constexpr char GF_ASM_NOTIFY_NAME_WEAPON_TRANSFORM[] = "weaponTrans";
inline constexpr char GF_ASM_NOTIFY_NAME_BATTLE_START_END[] = "battleStartEnd";
inline constexpr char GF_ASM_NOTIFY_NAME_IK_EVENT[] = "ikEvent";
inline constexpr char GF_ASM_NOTIFY_NAME_FOOTSTEP[] = "footStep";
inline constexpr char GF_ASM_NOTIFY_NAME_ATTACHMENT_TRANSFER[] = "attachmentTrans";
inline constexpr char GF_ASM_NOTIFY_NAME_SALVAGE_STEP[] = "salvageStep";
inline constexpr char GF_ASM_NOTIFY_NAME_VIBRATION[] = "vibration";

struct GfAsmCallbackData
{
	anm::AsmListenerCallbackType Type;
	const anm::AsmNotify* Notify;
};

using GfAsmCallback = mm::Delegate<void(GfComAsm*, const GfAsmCallbackData&)>;

struct GfAsmCallbackLayer
{
	const char* Name = nullptr;
	GfAsmCallback Callback;
};

struct GfComAsmParams
{
	anm::AsmData* AsmData = nullptr;
	const char* StartState = nullptr;
	bool bLocalSpace = false;
	bool bRandomStart = false;
};

class GfComAsm : public GfComAnimation, public anm::IAsmListener
{
public:
	MM_RTTI_CHILD(GfComAsm, GfComAnimation);

	GfComAsm();
	virtual ~GfComAsm() override;
	virtual void ChangeLayer(uint8 InPrevLayerIndex, uint8 InNewLayerIndex) override;
	virtual bool ReceiveMessage(fw::MessageObj* InSender, fw::Message& InMsg) override;
	virtual void IAsmListener_Callback(anm::AsmListenerCallbackType InType, const anm::AsmNotify& InNotify) override;
	virtual void Cleanup() override;
	void Setup(const GfComAsmParams& InParams);
	void ProcMsgObjSetAsmPlaybackSpeed(fw::MessageObj* InSender, GfMsgObjSetAsmPlaybackSpeed& InMsg);
	void ExecCallbacks();
	void SetCallback(uint32 InLayerIndex, const char* InName, const GfAsmCallback& InCallback);
	bool SetState(const char* InState, GfAnimLayer InLayer = GfAnimLayer_Main);
	bool BlendState(const char* InState, const anm::AsmBlendParams& InBlendParams, GfAnimLayer InLayer = GfAnimLayer_Main);
	const char* GetState(GfAnimLayer InLayer = GfAnimLayer_Main);
	bool HasState(const char* InName) const;
	bool ExecCommand(const char* InCommand, GfAnimLayer InLayer = GfAnimLayer_Main);
	bool SetVariableFloat(const char* InVariable, float InValue);
	bool SetVariableInt(const char* InVariable, int32 InValue);
	bool GetVariableFloat(const char* InVariable, float& OutValue);
	bool GetVariableInt(const char* InVariable, int32& OutValue);
	const char* GetAppendix(const char* InName);
	uint64 GetAttribute(GfAnimLayer InLayer = GfAnimLayer_Main);
	void SetLocalTime(float InTime, GfAnimLayer InLayer = GfAnimLayer_Main);
	float GetLocalTime(GfAnimLayer InLayer = GfAnimLayer_Main);
	void SetSpeed(float InSpeed, GfAnimLayer InLayer = GfAnimLayer_Main);
	float GetSpeed(GfAnimLayer InLayer = GfAnimLayer_Main);
	bool EaseInAdditiveState(const char* InState, float InDuration, GfAnimLayer InLayer);
	bool EaseOutAdditiveState(const char* InState, float InDuration, GfAnimLayer InLayer);
	bool SetAdditiveStateWeight(const char* InState, float InWeight, GfAnimLayer InLayer);
	bool SetAdditiveStateSpeed(const char* InState, float InSpeed, GfAnimLayer InLayer);
	bool IsActiveAdditiveState(const char* InState, GfAnimLayer InLayer);
	bool IsEnd(GfAnimLayer InLayer = GfAnimLayer_Main);
	bool IsLoop(GfAnimLayer InLayer = GfAnimLayer_Main);
	bool IsBlend(GfAnimLayer InLayer = GfAnimLayer_Main);
	bool GetDuration(const char* InState, float& OutDuration);
	bool GetClipFPS(const char* InState, uint32 InClipIndex, float& OutFPS);
	bool GetClipInvFPS(const char* InState, uint32 InClipIndex, float& OutFPS);
	bool GetLocomotionReference(const char* InState, float InTime, anm::Transform& OutTransform);
	bool GetLocomotionDeltaReference(const char* InState, float InStartTime, float InEndTime, anm::Transform& OutTransform);
	fw::Transform GetLocomotionTransform() const;
	const anm::AsmData* GetResource() const;

private:
	anm::AsmControl* Control = nullptr;
	fw::AnimAsmUpdater Updater;
	fw::AnimAsmPoseSampler PoseSampler;
	GfAsmCallbackLayer CallbackLayers[anm::NOTIFY_LAYER_MAX];
	mm::Vector<GfAsmCallbackData> PendingCallbackData;
};

MM_NAMESPACE_END()
