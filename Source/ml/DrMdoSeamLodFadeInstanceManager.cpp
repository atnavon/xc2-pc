#include "DrMdoSeamLodFadeInstanceManager.h"

#include "DrMdoPosInstance.h"

#include "mm/PackedBufferBuilder.h"

void ml::DrMdoSeamLodFadeInstanceManager::Reserve(mm::PackedBufferBuilder& InBuilder)
{
	InBuilder.Reserve<ml::DrMdoSeamLodFadeInstanceManager>();
	InBuilder.Reserve<ml::DrMdoPosInstance>(INSTANCE_MAX);
}

ml::DrMdoSeamLodFadeInstanceManager* ml::DrMdoSeamLodFadeInstanceManager::Create(mm::PackedBufferBuilder& InBuilder)
{
	ml::DrMdoSeamLodFadeInstanceManager* Manager = InBuilder.Add<ml::DrMdoSeamLodFadeInstanceManager>();

	Manager->Instances = InBuilder.AddManyUninitialized<ml::DrMdoPosInstance>(INSTANCE_MAX);

	return Manager;
}

void ml::DrMdoSeamLodFadeInstanceManager::Reset()
{
	mm::DestructN(Instances, InstanceCount);

	InstanceCount = 0;
}

ml::DrMdoPosInstance* ml::DrMdoSeamLodFadeInstanceManager::GetInstance()
{
	if (InstanceCount >= INSTANCE_MAX)
	{
		return nullptr;
	}

	return mm::Construct(&Instances[InstanceCount++]);
}
