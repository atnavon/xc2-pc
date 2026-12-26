#pragma once

#include "fw.h"

#include "Manager.h"

#include "mm/PtrSingleton.h"

MM_NAMESPACE(fw)

class LayerManager : public fw::Manager, public mm::PtrSingleton<fw::LayerManager>
{
public:
	LayerManager();
	virtual ~LayerManager() override;
	virtual bool Initialize() override;
	virtual bool Finalize() override;
	void Tail();

private:
	layer::Manager* Impl = nullptr;
};

MM_NAMESPACE_END()
