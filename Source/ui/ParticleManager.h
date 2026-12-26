#pragma once

#include "ui.h"

#include "mm/IntrusiveList.h"
#include "mm/PtrSingleton.h"

MM_NAMESPACE(ui)

class ParticleManager : public mm::PtrSingleton<ui::ParticleManager>
{
public:
	ParticleManager();
	virtual ~ParticleManager() override;
	void Update(float InDeltaTime);
	ui::ParticleEmitter* CreateEmitter(const void* InBinData);
	void RemoveEmitter(ui::ParticleEmitter* InEmitter);

private:
	mm::IntrusiveList<ui::ParticleEmitter> Emitters;
};

MM_NAMESPACE_END()
