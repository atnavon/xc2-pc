#pragma once

#include "fw.h"

#include "IAnimControlUpdater.h"

MM_NAMESPACE(fw)

class AnimAsmUpdater : public IAnimControlUpdater
{
public:
	AnimAsmUpdater();
	virtual ~AnimAsmUpdater() override;
	virtual void IAnimControlUpdater_Update(const fw::UpdateInfo& InUpdateInfo) override;
	void Bind(anm::AsmControl* InAsmControl);
	void Unbind();
	bool IsBound() const;

protected:
	anm::AsmControl* AsmControl = nullptr;
};

MM_NAMESPACE_END()
