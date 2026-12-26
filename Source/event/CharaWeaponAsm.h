#pragma once

#include "event.h"

#include "mm/InlineVector.h"

MM_NAMESPACE(event)

enum CharaWeaponMode : uint32
{
	CharaWeaponMode_Idle,
	CharaWeaponMode_Normal,
	CharaWeaponMode_BattleStart,
	CharaWeaponMode_BattleIdle,
	CharaWeaponMode_BattleEnd,
	CharaWeaponMode_BattleModeChange,
	CharaWeaponMode_BattleModeStart,
	CharaWeaponMode_BattleMode1Start,
	CharaWeaponMode_BattleMode1,
	CharaWeaponMode_BattleMode1End,
	CharaWeaponMode_BattleMode2Start,
	CharaWeaponMode_BattleMode2,
	CharaWeaponMode_BattleMode2End,
	CharaWeaponMode_BattleMode3Start,
	CharaWeaponMode_BattleMode3,
	CharaWeaponMode_BattleMode3End,
	CharaWeaponMode_BattleMode4Start,
	CharaWeaponMode_BattleMode4,
	CharaWeaponMode_BattleMode4End,
	CharaWeaponMode_BattleMode5Start,
	CharaWeaponMode_BattleMode5,
	CharaWeaponMode_BattleMode5End,
	CharaWeaponMode_Special,
	CharaWeaponMode_COUNT,
};

enum CharaWeaponCommand : uint32
{
	CharaWeaponCommand_Normal,
	CharaWeaponCommand_BattleStart,
	CharaWeaponCommand_BattleIdle,
	CharaWeaponCommand_BattleEnd,
	CharaWeaponCommand_Mode1Start,
	CharaWeaponCommand_Mode1,
	CharaWeaponCommand_Mode1End,
	CharaWeaponCommand_Mode2Start,
	CharaWeaponCommand_Mode2,
	CharaWeaponCommand_Mode2End,
	CharaWeaponCommand_Mode3Start,
	CharaWeaponCommand_Mode3,
	CharaWeaponCommand_Mode3End,
	CharaWeaponCommand_Mode4Start,
	CharaWeaponCommand_Mode4,
	CharaWeaponCommand_Mode4End,
	CharaWeaponCommand_Mode5Start,
	CharaWeaponCommand_Mode5,
	CharaWeaponCommand_Mode5End,
	CharaWeaponCommand_Special,
	CharaWeaponCommand_COUNT,
};

enum CharaWeaponAsmFlag : uint8
{
	CharaWeaponAsmFlag_Play,
	CharaWeaponAsmFlag_Mount,
	CharaWeaponAsmFlag_COUNT,
};

MM_ENUM_BITMAP(CharaWeaponAsmFlag, CharaWeaponAsmFlags);

class CharaWeaponAsm : public mm::NoCopy
{
public:
	CharaWeaponAsm();
	~CharaWeaponAsm();
	void Clear();
	void Update(float InDeltaFrame);
	void Mount(GfEventModel* InGameModel, bool bInEnable, uint8 InHand);
	void ExecCommand(GfEventModel* InGameModel, event::CharaWeaponCommand InCommand, uint8 InHand, const void* InBinAnimData);
	void Play(GfEventModel* InGameModel, event::CharaWeaponMode InMode, uint8 InHand, const void* InBinAnimData);
	void ResetSpeed();
	void SetSpeed(GfEventModel* InGameModel, float InSpeed, uint8 InHand);
	bool IsPlayEnd(GfEventModel* InGameModel, uint8 InHand);

private:
	event::CharaWeaponAsmFlags Flags;
	GfEventModel* GameModel = nullptr;
	const void* BinAnimData = nullptr;
	float AnimDeltaFrame = 0.0f;
	mm::InlineVector<event::CharaWeaponMode, 8> ModeQueue;
	event::CharaWeaponMode ActiveMode = event::CharaWeaponMode_Normal;
	uint8 Hand = UINT8_MAX;
};

MM_NAMESPACE_END()
