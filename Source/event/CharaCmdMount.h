#pragma once

#include "event.h"

#include "ICmd.h"

MM_NAMESPACE(event)

class CharaCmdMount : public event::ICmd
{
public:
	virtual void ICmd_Finalize() override;
	virtual event::CmdResult ICmd_Update(const event::CmdUpdateParams& InUpdateParams) override;
	void Setup(GfEventModel* InGameModel, event::CharaDynamicsUpdater* InDynamicsUpdater);
	void Cleanup();

private:
	GfEventModel* GameModel = nullptr;
	GfEventModel* MountedToGameModel = nullptr;
	event::CharaDynamicsUpdater* DynamicsUpdater = nullptr;
	mm::Vec3 UnmountPosition = mm::Vec3::Zero;
	mm::Quat UnmountRotation = mm::Quat::Identity;
};

MM_NAMESPACE_END()
