#pragma once

#include "fw.h"

#include "IAnimControlUpdater.h"

MM_NAMESPACE(fw)

class AnimBlenderUpdater : public IAnimControlUpdater
{
public:
	AnimBlenderUpdater();
	virtual ~AnimBlenderUpdater() override;
	virtual void IAnimControlUpdater_Update(const fw::UpdateInfo& InUpdateInfo) override;
	void Bind(anm::Blender* InBlender);
	void Unbind();
	bool IsBound() const;

protected:
	anm::Blender* Blender = nullptr;
};

MM_NAMESPACE_END()
