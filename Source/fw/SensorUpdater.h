#pragma once

#include "fw.h"

#include "mm/Function.h"
#include "mm/IntrusiveList.h"

MM_NAMESPACE(fw)

class SensorUpdater : public mm::NoCopy
{
public:
	SensorUpdater();
	~SensorUpdater();
	void Update();
	void SetCallback(const mm::Delegate<void()>& InCallback);
	bool IsRegistered() const;

private:
	MM_INTRUSIVE_LIST_OBJ(SensorUpdater);

	mm::Delegate<void()> Callback;
	bool bRegistered = false;

	friend class fw::SensorManager;
};

MM_NAMESPACE_END()
