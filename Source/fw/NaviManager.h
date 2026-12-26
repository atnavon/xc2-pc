#pragma once

#include "fw.h"

#include "Manager.h"

#include "mm/PtrSingleton.h"

MM_NAMESPACE(fw)

class NaviManager : public fw::Manager, public mm::PtrSingleton<fw::NaviManager>
{
public:
	NaviManager();
	virtual ~NaviManager() override;
	virtual bool Initialize() override;
	virtual bool Finalize() override;
	void Update();
	void Tail();
	bool CreateNaviMesh(const void* InBinData, const char* InPath);
	void ReleaseNaviMesh();
	navi::Obj* CreateObj();
	void ReleaseObj(navi::Obj* InNaviObj);

private:
	navi::Manager* Manager = nullptr;
	const void* BinData = nullptr;
};

MM_NAMESPACE_END()
