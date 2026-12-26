#pragma once

#include "btl.h"

#include "mm/InlineVector.h"

MM_NAMESPACE(btl)

class ShakeCameraManager : public mm::NoCopy
{
public:
	ShakeCameraManager();
	~ShakeCameraManager();
	void Update(const fw::UpdateInfo& InUpdateInfo);
	void Register(btl::ShakeCameraElement* InElement);
	void DeleteAll();
	void ApplyShake(mm::Vec3& InOutEye, mm::Vec3& InOutAt);
	void StopEternalShake();

private:
	mm::InlineVector<btl::ShakeCameraElement*, 20> Elements;
	bool bStopEternalShake = false;
};

MM_NAMESPACE_END()
