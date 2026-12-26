#pragma once

#include "event.h"

#include "CharaEvaPlayer.h"
#include "ICmd.h"

MM_NAMESPACE(event)

enum CharaPlayEvaFlag : uint8
{
	CharaPlayEvaFlag_ObjControl,
	CharaPlayEvaFlag_WeaponControl,
	CharaPlayEvaFlag_Loaded,
	CharaPlayEvaFlag_Endless,
	CharaPlayEvaFlag_COUNT,
};

MM_ENUM_BITMAP(CharaPlayEvaFlag, CharaPlayEvaFlags);

class CharaCmdPlayEva : public event::ICmd
{
public:
	virtual void ICmd_Finalize() override;
	virtual event::CmdResult ICmd_Update(const event::CmdUpdateParams& InUpdateParams) override;
	void Setup(GfEventModel* InGameModel, event::CharaDynamicsUpdater* InDynamicsUpdater, bool bInObjControl, bool bInWeaponControl);
	void Cleanup();
	void SetPosition(const mm::Vec3& InPosition);
	void Unload();

private:
	event::CharaPlayEvaFlags Flags;
	GfEventModel* GameModel = nullptr;
	event::CharaDynamicsUpdater* DynamicsUpdater = nullptr;
	float Life = 0.0f;
	mm::Vec3 Position = mm::Vec3::Zero;
	event::CharaEvaPlayer Player;
	const void* BinEvaData = nullptr;
	const void* BinAnimData = nullptr;
};

MM_NAMESPACE_END()
