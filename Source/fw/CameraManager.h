#pragma once

#include "fw.h"

#include "CameraLayer.h"
#include "Manager.h"

#include "mm/PtrSingleton.h"

MM_NAMESPACE(fw)

class CameraManager : public fw::Manager, public mm::PtrSingleton<fw::CameraManager>
{
public:
	explicit CameraManager(ml::Scene* InScene);
	virtual ~CameraManager() override;
	void Update(const fw::UpdateInfo& InUpdateInfo);
	void SetTarget(fw::CameraTarget* InTarget);
	fw::CameraLayer& GetLayer(uint32 InIndex);

private:
	fw::CameraLayer Layers[ml::RENDER_VIEW_MAX];
	mm::Ref<fw::CameraTarget> Target;
};

MM_NAMESPACE_END()
