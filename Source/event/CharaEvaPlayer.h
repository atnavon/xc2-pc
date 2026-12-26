#pragma once

#include "event.h"

#include "CharaCommon.h"
#include "CharaWeaponAsm.h"

MM_NAMESPACE(event)

enum CharaEvaPlayerFlag : uint8
{
	CharaEvaPlayerFlag_ObjControl,
	CharaEvaPlayerFlag_WeaponControl,
	CharaEvaPlayerFlag_WeaponAnimation,
	CharaEvaPlayerFlag_WeaponAsObj,
	CharaEvaPlayerFlag_COUNT,
};

MM_ENUM_BITMAP(CharaEvaPlayerFlag, CharaEvaPlayerFlags);

class CharaEvaPlayer : public mm::NoCopy
{
public:
	CharaEvaPlayer();
	~CharaEvaPlayer();
	void Update(float InDeltaFrame);
	void Play(event::Chara* InChara, GfEventModel* InGameModel, event::CharaDynamicsUpdater* InDynamicsUpdater, const void* InBinEvaData, const void* InBinAnimData, bool bInObjControl, bool bInWeaponControl, const char* InPath, const mm::Vec3& InPosition);
	void Stop();
	void PlayTarget(bool bInEnable, const mm::Vec3& InTarget);
	void PlayAction(event::CharaActionType InType);
	void StopAction();
	void PlayFoot(bool bInRight);
	void SetWeaponDisp(uint32 InValue);
	void SetWeaponMount(uint32 InValue);
	void SetWeaponBattle(uint32 InValue);
	GfObj* GetGameObj();

private:
	event::Chara* Chara = nullptr;
	GfEventModel* GameModel = nullptr;
	event::CharaDynamicsUpdater* DynamicsUpdater = nullptr;
	const void* BinAnimData = nullptr;
	event::RchaChara* Animation = nullptr;
	float ElapsedFrame = 0.0f;
	uint32 TriggerFrame = 0;
	event::CharaEvaPlayerFlags Flags;
	mm::Vec3 Position = mm::Vec3::Zero;
	mm::Vec3 CurTarget = mm::Vec3::Zero;
	bool bCurTarget = false;
	event::CharaActionType CurActionType = event::CharaActionType_None;
	uint32 CurWeaponDisp = 1;
	uint32 CurWeaponMount = 1;
	uint32 CurWeaponBattle = 1;
	event::CharaWeaponAsm WeaponAsm[GF_HAND_COUNT];
};

MM_NAMESPACE_END()
