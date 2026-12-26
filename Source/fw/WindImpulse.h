#pragma once

#include "fw.h"

#include "mm/IntrusiveList.h"
#include "mm/RefObj.h"

MM_NAMESPACE(fw)

class WindImpulse : public mm::RefObj
{
public:
	explicit WindImpulse(mm::MemHandle InMemHandle, const mm::Vec3& InPosition, float InDistanceMax, float InDistanceMin, float InPower, float InDuration);
	virtual ~WindImpulse() override;
	bool Update(const fw::UpdateInfo& InUpdateInfo);
	wnd::LocalWind* GetLocalWind() const;

private:
	MM_INTRUSIVE_LIST_OBJ(fw::WindImpulse);
	mm::Ref<wnd::LocalWind> LocalWind;
	float Elapsed = 0.0f;
	float Duration = 0.0f;
	float Power = 0.0f;
};

MM_NAMESPACE_END()
