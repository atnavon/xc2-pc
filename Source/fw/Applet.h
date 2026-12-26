#pragma once

#include "fw.h"

MM_NAMESPACE(fw)

class Applet : public mm::NoCopy
{
public:
	virtual ~Applet() = default;
	virtual void InitializeResource();
	virtual void Initialize();
	virtual void Finalize();
	virtual bool IsInitialized() const;
	virtual void PreUpdate(const fw::UpdateInfo& InUpdateInfo);
	virtual void Update(const fw::UpdateInfo& InUpdateInfo);
	virtual void UpdateAfterLayer(const fw::UpdateInfo& InUpdateInfo);
	virtual void PostUpdate(const fw::UpdateInfo& InUpdateInfo);
	virtual void Tail(const fw::UpdateInfo& InUpdateInfo);
	bool IsClosed() const;

protected:
	bool bClosed = false;
};

MM_NAMESPACE_END()
