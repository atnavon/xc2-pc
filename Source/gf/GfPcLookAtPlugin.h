#pragma once

#include "gf.h"

#include "GfGameLookAt.h"
#include "GfGameObjSearch.h"
#include "GfPlugin.h"

#include "mm/Map.h"

MM_NAMESPACE(gf)

struct GfLookAtTargetInfo
{
	GfObjHandle ObjHandle;
	const GfGameObjSearchResult* SearchResult = nullptr;
	const GfLookAtLookInfo* LookInfo = nullptr;
	bool bLookedAt = false;
	uint8 CharaType = 0;
};

class GfPcLookAtPlugin : public GfPlugin
{
public:
	GF_PLUGIN(GfPcLookAtPlugin, 5);

	GfPcLookAtPlugin();
	virtual ~GfPcLookAtPlugin() override;
	virtual void OnActivate() override;
	virtual void OnDeactivate() override;
	virtual bool OnSetup(GfComBehavior* InBehaviorComponent) override;
	virtual void OnCleanup(GfComBehavior* InBehaviorComponent) override;
	virtual void OnUpdate(GfComBehavior* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;
	void UpdateTargets(GfComBehavior* InBehaviorComponent);
	bool ChangeTarget();

private:
	mm::Ref<fw::LookIkSolver> LookIkSolver;
	const GfPcLookParams* Params = nullptr;
	GfObjSearchHandle SearchHandle;
	float IntervalRemaining[GF_LOOK_CHARA_TYPE_COUNT] = {};
	float LookRemaining = 0.0f;
	uint8 LookSide = 0;
	GfLookAtTargetInfo* LookTargetInfo = nullptr;
	GfLookAtTargetInfo TargetInfoBuffer;
	mm::Map<GfObjHandle, GfLookAtTargetInfo> TargetMap;
};

MM_NAMESPACE_END()
