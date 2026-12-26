#pragma once

#include "fw.h"

#include "IAnimControlUpdater.h"

MM_NAMESPACE(fw)

class AnimControlUpdater : public IAnimControlUpdater
{
public:
	AnimControlUpdater();
	virtual ~AnimControlUpdater() override;
	virtual void IAnimControlUpdater_Update(const fw::UpdateInfo& InUpdateInfo) override;
	void Bind(anm::Control* InControl);
	void Unbind();
	bool IsBound() const;

protected:
	anm::Control* Control = nullptr;
};

MM_NAMESPACE_END()
