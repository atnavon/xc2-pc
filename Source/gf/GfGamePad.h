#pragma once

#include "gf.h"

#include "GfSingleton.h"

#include "fw/PadManager.h"
#include "fw/PadRelay.h"

MM_NAMESPACE(gf)

class GfGamePad : public GfSingleton<GfGamePad>
{
public:
	static void Update(const fw::UpdateInfo& InUpdateInfo);
	static bool IsEventPause();
	static const fw::PadData& GetPadPlayer();

	GfGamePad();
	virtual ~GfGamePad() override;
	void UpdateInputMode();
	void CheckEmergencyEscape(const fw::UpdateInfo& InUpdateInfo);
	void ActionEventPause();
	void ActionOpenMainMenu();
	void ActionOpenSkipTravelMenu();
	void ActionOpenSystemMenu();

private:
	bool bEventPause = false;
	fw::PadRelay PadRelay;
	fw::PadData PadData;
	float EmergencyEscapeElapsed = 0.0f;
};

MM_NAMESPACE_END()
