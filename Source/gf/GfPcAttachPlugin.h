#pragma once

#include "gf.h"

#include "GfPlugin.h"

#include "fw/Transform.h"

MM_NAMESPACE(gf)

enum GfPcAttachPluginFlag : uint8
{
	GfPcAttachPluginFlag_AttachGround,
	GfPcAttachPluginFlag_AttachWall,
	GfPcAttachPluginFlag_COUNT,
};

MM_ENUM_BITMAP(GfPcAttachPluginFlag, GfPcAttachPluginFlags);

class GfPcAttachPlugin : public GfPlugin
{
public:
	GF_PLUGIN(GfPcAttachPlugin, 12);

	GfPcAttachPlugin();
	virtual ~GfPcAttachPlugin() override;
	virtual void OnDeactivate() override;
	virtual bool OnSetup(GfComBehavior* InBehaviorComponent) override;
	virtual void OnCleanup(GfComBehavior* InBehaviorComponent) override;
	virtual void OnUpdate(GfComBehavior* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;
	void Attach(GfObjHandle InParentObjHandle);
	void Detach();
	void SetWallMode(bool bInEnable);
	void NotifyMovement();
	void NotifyExcludeMovementRider(const fw::Transform& InTransform);
	GfObjHandle GetParentObjHandle() const;

private:
	GfPcAttachPluginFlags Flags;
	GfObjHandle ParentObjHandle;
	GfComBehavior* BehaviorComponent = nullptr;
	fw::Transform PrevParentTransform = fw::Transform::Identity;
};

MM_NAMESPACE_END()
