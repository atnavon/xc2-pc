#pragma once

#include "event.h"

#include "CharaEffEvaPlayer.h"
#include "ICmd.h"

MM_NAMESPACE(event)

enum CharaPlayEffEvaFlag : uint8
{
	CharaPlayEffEvaFlag_Loaded,
	CharaPlayEffEvaFlag_Endless,
	CharaPlayEffEvaFlag_COUNT,
};

MM_ENUM_BITMAP(CharaPlayEffEvaFlag, CharaPlayEffEvaFlags);

class CharaCmdPlayEffEva : public event::ICmd
{
public:
	virtual void ICmd_Finalize() override;
	virtual event::CmdResult ICmd_Update(const event::CmdUpdateParams& InUpdateParams) override;
	void Setup(GfEventModel* InGameModel, event::CharaEffectPlayer* InEffectPlayer);
	void Cleanup();
	void Unload();

private:
	event::CharaPlayEffEvaFlags Flags;
	GfEventModel* GameModel = nullptr;
	event::CharaEffectPlayer* EffectPlayer = nullptr;
	float Life = 0.0f;
	event::CharaEffEvaPlayer Player;
	const void* BinEvaData = nullptr;
};

MM_NAMESPACE_END()
