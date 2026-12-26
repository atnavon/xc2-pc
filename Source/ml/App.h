#pragma once

#include "ml.h"

#include "WorkObj.h"

#include "mm/PtrSingleton.h"

MM_NAMESPACE(ml)

using CreateAppCallback = void(*)(ml::WorkObj* InParent);

class App : public ml::WorkObj, public mm::PtrSingleton<ml::App>
{
public:
	static void Create();
	static void SetCreateAppCallback(ml::CreateAppCallback InCallback);

	explicit App(const char* InName, ml::WorkObj* InParent);
	virtual bool StandbyLogin() override;
	virtual bool StandbyLogout() override;

private:
	static inline ml::CreateAppCallback CreateAppCallback;
};

MM_NAMESPACE_END()
