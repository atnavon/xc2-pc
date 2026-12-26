#pragma once

#include "tl.h"

#include "fw/Applet.h"

MM_NAMESPACE(tl)

class TitleApplet : public fw::Applet
{
public:
	explicit TitleApplet(ml::Scene* InScene);
	virtual void Initialize() override;
	virtual void Finalize() override;
	virtual void Update(const fw::UpdateInfo& InUpdateInfo) override;
	virtual void PostUpdate(const fw::UpdateInfo& InUpdateInfo) override;

private:
	ml::Scene* Scene = nullptr;
};

MM_NAMESPACE_END()
