#pragma once

#include "event.h"

#include "CharaCmdHideWeapon.h"
#include "CharaCmdLinearPos.h"
#include "CharaCmdLinearRot.h"
#include "CharaCmdMount.h"
#include "CharaCmdPlayAction.h"
#include "CharaCmdPlayActionAuto.h"
#include "CharaCmdPlayEffEva.h"
#include "CharaCmdPlayEva.h"
#include "CharaCmdPlayFacial.h"
#include "CharaCmdPlayFade.h"
#include "CharaCmdPlayHead.h"
#include "CharaCmdPlayMotion.h"
#include "CharaCmdPlayMotionABC.h"
#include "CharaCmdPlayTalk.h"
#include "CharaCmdPlayTalkAuto.h"
#include "CharaCmdPlayWink.h"
#include "CharaCmdSetIdle.h"
#include "CharaCmdSetPosition.h"
#include "CharaCmdSetRotation.h"
#include "CharaCmdSetTarget.h"
#include "CharaCmdTurnRot.h"
#include "CharaCmdWalkPos.h"
#include "CharaDynamicsUpdater.h"
#include "CharaEffectPlayer.h"
#include "CharaIkUpdater.h"
#include "CharaLensPlayer.h"
#include "CharaPartUpdater.h"
#include "CharaTargetMotionPlayer.h"
#include "CharaTargetPlayer.h"
#include "CharaWeightPlayer.h"
#include "CharaWinkPlayer.h"
#include "CmdQueue.h"
#include "FrameManager.h"

#include "mm/InlineString.h"

MM_NAMESPACE(event)

enum CharaFlag : uint8
{
	CharaFlag_AttachGame,
	CharaFlag_AttachCutscene,
	CharaFlag_ModelInit,
	CharaFlag_Mount,
	CharaFlag_FadeOut,
	CharaFlag_ModelStream,
	CharaFlag_DispJiji,
	CharaFlag_COUNT,
};

MM_ENUM_BITMAP(CharaFlag, CharaFlags);

enum CharaType : uint32
{
	CharaType_None,
	CharaType_GameObjRef,
	CharaType_GameObj,
	CharaType_Model,
	CharaType_ModelStream,
	CharaType_GameObjStream,
	CharaType_Ghost,
};

enum CharaGameObjType : uint32
{
	CharaGameObjType_None,
	CharaGameObjType_Driver,
	CharaGameObjType_Blade,
	CharaGameObjType_Npc,
	CharaGameObjType_EventObj,
	CharaGameObjType_Enemy,
};

enum CharaWeaponHideType : uint32
{
	CharaWeaponHideType_Event,
	CharaWeaponHideType_Anim,
	CharaWeaponHideType_Command,
	CharaWeaponHideType_Script,
};

class Chara : public mm::NoCopy
{
public:
	explicit Chara(const char* InName);
	virtual ~Chara();
	void Update(const event::FrameInfo& InFrameInfo);
	void Tail(const event::FrameInfo& InFrameInfo);
	void Clear();
	void Start();
	void End();
	void CreateGhost();
	void CreateGameObj(GfObjHandle InGameObjHandle);
	void CreateGameObj(event::CharaGameObjType InGameObjType, uint32 InGameObjId, uint32 InViewIndex, uint32 InBladeId);
	void CreateModel(const char* InPath, uint32 InExtraPartsId, uint32 InViewIndex);
	void InitModel();
	void InitModelStream();
	void ExitModelStream();
	void ResetDynamics(uint32 InFrameCount);
	void SetPosition(const mm::Vec3& InPosition);
	void SetRotation(const mm::Vec3& InRotation);
	void LinearPosition(const mm::Vec3& InPosition, bool bInAlignToGround, float InDuration, event::Curve InCurve);
	void LinearRotation(const mm::Vec3& InRotation, float InDuration, event::Curve InCurve);
	void WalkPosition(const mm::Vec3& InPosition, event::CharaWalkType InType, bool bInAlignToGround);
	void TurnRotation(const mm::Vec3& InRotation, event::CharaTurnType InType, float InSpeed);
	void SetTarget(const event::TarAxis& InTarAxis, float InDuration, event::CharaTargetType InType, event::CharaAimType InAimType, float InBlendInDuration, float InBlendOutDuration);
	void ResetTarget();
	void SetIdle(event::CharaIdleType InType);
	void PlayFade(bool bInFadeOut, float InDuration);
	void PlayMotion(const char* InPath, float InDuration, float InSpeed, float InStartFrame);
	void PlayMotionABC(const char* InPathIn, const char* InPathLoop, const char* InPathOut, float InDurationIn, float InDurationOut, float InSpeed, float InBlendInDuration, float InBlendOutDuration, float InStartFrame);
	void PlayAction(event::CharaActionType InType, float InDuration, bool bInBlendIn, bool bInBlendOut);
	void PlayAutoAction(float InDuration);
	void PlayHead(event::CharaHeadType InType, float InDuration, bool bInBlendIn, bool bInBlendOut);
	void PlayFacial(event::CharaFacialType InType, float InDuration, int32 InBrowId, float InBrowWeight, int32 InEyeId, float InEyeWeight, int32 InLipId, float InLipWeight, float InBlendInDuration, float InBlendOutDuration);
	void PlayTalk(bool bInManual, float InDuration, bool bInLipWeightCombine, bool bInLipsync, float InLipWeight, float InLipSpeed, float InHeadWeight, float InHeadSpeed);
	void PlayAutoTalk(float InDuration);
	void PlayWink(event::CharaWinkType InType, float InDuration, bool bInManual, float InLensTargeyX, float InLensTargetY, uint32 InTargetCharacterIndex, bool bInBlendIn, bool bInBlendOut);
	void PlayVolumeFade(uint32 InLayerIndex, uint32 InId, const mm::Vec3& InScale, const mm::Vec3& InCenter, uint32 InMeshIndex, float InDistance, float InDirectivity, float InRatio);
	void StopVolumeFade(uint32 InLayerIndex);
	void PlayVolumeFadeAnim(uint32 InLayerIndex, float InRatio, float InDuration);
	void PlayRimBloom(uint32 InId);
	void StopRimBloom();
	void Mount(event::Chara* InMountToCharacter, const char* InMountToBoneName, const mm::Vec3& InPosition, const mm::Vec3& InRotation);
	void Unmount();
	void SetDispPart(const char* InName, bool bInEnable);
	void SetDispWeaponPart(const char* InName, bool bInEnable);
	void SetHideWeapon(event::CharaWeaponHideType InType, bool bInHide, uint8 InHand);
	void SetWeaponScale(float InScale);
	void SetEtcParam(const char* InName, float InValue);
	void SetDispJiji(bool bInEnable);
	void UpdateDispJiji();
	void UpdateHideWeapon(uint8 InHand);
	void UpdateScaleWeapon();
	GfObjHandle GetGameObjHandle() const;
	GfEventModel* GetGameModel() const;
	event::AttachActor* GetAttachActor() const;
	const char* GetName() const;
	mm::Vec3 GetPosition() const;
	mm::Vec3 GetPositionTo() const;
	mm::Vec3 GetRotation() const;
	mm::Vec3 GetRotationTo() const;
	mm::Vec3 GetTarget() const;
	mm::Vec3 GetEyePosition() const;
	float GetEyeOffset() const;
	event::CharaIdleType GetIdleType() const;
	event::CharaHeadType GetHeadType() const;
	event::CharaFacialType GetFacialType() const;
	event::CharaActionType GetActionType() const;
	float GetActionLife() const;
	const event::FrameInfo& GetFrameInfo() const;
	bool IsLoading() const;
	bool IsFadeOut() const;
	bool IsTurnable() const;
	bool IsTarget() const;

private:
	event::CharaType Type = event::CharaType_None;
	event::CharaFlags Flags;
	uint32 ViewIndex = 0;
	uint32 ExtraPartsId = 0;
	uint32 ReuseIndex = 0;
	uint32 HideWeaponBitmap[GF_HAND_COUNT] = {};
	event::CharaGameObjType GameObjType = event::CharaGameObjType_None;
	uint32 GameObjId = 0;
	GfObjHandle GameObjHandle;
	GfEventModel* GameModel = nullptr;
	event::Model* Model = nullptr;
	event::AttachActor* AttachActor = nullptr;
	float StreamLife = 0.0f;
	float EyeOffset = 0.0f;
	float WeaponScale = 1.0f;
	mm::Vec3 Position = mm::Vec3::Zero;
	mm::Vec3 PositionTo = mm::Vec3::Zero;
	mm::Vec3 Rotation = mm::Vec3::Zero;
	mm::Vec3 RotationTo = mm::Vec3::Zero;
	mm::Mat44 WorldMatrix;
	event::FrameInfo FrameInfo;
	event::CmdQueue<8> SequentialCmdQueue;
	event::CmdQueue<8> ParallelCmdQueue;
	event::CmdQueue<5> TailCmdQueue;
	mm::Str64 Name;
	mm::Str64 ModelPath;
	event::CharaIkUpdater IkUpdater;
	event::CharaDynamicsUpdater DynamicsUpdater;
	event::CharaEffectPlayer EffectPlayer;
	event::CharaPartUpdater PartUpdater;
	event::CharaTargetPlayer TargetPlayer;
	event::CharaTargetMotionPlayer TargetMotionPlayer;
	event::CharaLensPlayer LensPlayer;
	event::CharaWeightPlayer WeightPlayer;
	event::CharaWinkPlayer WinkPlayer;
	event::CharaCmdSetPosition CmdSetPosition;
	event::CharaCmdSetRotation CmdSetRotation;
	event::CharaCmdWalkPos CmdWalkPos;
	event::CharaCmdTurnRot CmdTurnRot;
	event::CharaCmdLinearPos CmdLinearPos;
	event::CharaCmdLinearRot CmdLinearRot;
	event::CharaCmdSetTarget CmdSetTarget;
	event::CharaCmdSetIdle CmdSetIdle;
	event::CharaCmdPlayMotion CmdPlayMotion;
	event::CharaCmdPlayMotionABC CmdPlayMotionABC;
	event::CharaCmdPlayAction CmdPlayAction;
	event::CharaCmdPlayActionAuto CmdPlayActionAuto;
	event::CharaCmdPlayEva CmdPlayEva;
	event::CharaCmdPlayEffEva CmdPlayEffEva;
	event::CharaCmdHideWeapon CmdHideWeapon;
	event::CharaCmdPlayHead CmdPlayHead;
	event::CharaCmdPlayFacial CmdPlayFacial;
	event::CharaCmdPlayTalk CmdPlayTalk;
	event::CharaCmdPlayTalkAuto CmdPlayTalkAuto;
	event::CharaCmdPlayWink CmdPlayWink;
	event::CharaCmdPlayFade CmdPlayFade;
	event::CharaCmdMount CmdMount;
};

MM_NAMESPACE_END()
