#pragma once

#include "gf.h"

#include "GfPlayCom.h"

MM_NAMESPACE(gf)

class GfPlayComGimmickCamera : public GfPlayCom
{
public:
	MM_RTTI_CHILD(GfPlayComGimmickCamera, GfPlayCom);

	static GfPlayComGimmickCamera* Create(fw::Camera* InCamera);

	explicit GfPlayComGimmickCamera(fw::Camera* InCamera);
	virtual ~GfPlayComGimmickCamera() override;
	virtual void End() override;
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting) override;

private:
	mm::Ref<fw::Camera> Camera;
	uint32 PlayerPauseHandle = NO_INDEX;
};

MM_NAMESPACE_END()
