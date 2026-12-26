#pragma once

#include "ml.h"

MM_NAMESPACE(ml)

class DrMdoSeamLodFadeInstanceManager : public mm::NoCopy
{
public:
	static void Reserve(mm::PackedBufferBuilder& InBuilder);
	static ml::DrMdoSeamLodFadeInstanceManager* Create(mm::PackedBufferBuilder& InBuilder);
	void Reset();
	ml::DrMdoPosInstance* GetInstance();

private:
	static constexpr uint32 INSTANCE_MAX = 100;

	ml::DrMdoPosInstance* Instances = nullptr;
	uint32 InstanceCount = 0;
};

MM_NAMESPACE_END()
