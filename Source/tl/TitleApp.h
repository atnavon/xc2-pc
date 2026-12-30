#pragma once

#include "tl.h"

#include "ml/WorkObj.h"

#include "mm/PtrSingleton.h"

MM_NAMESPACE(tl)

class TitleApp : public ml::WorkObj, public mm::PtrSingleton<tl::TitleApp>
{
public:
	static void Setup();

	explicit TitleApp(const char* InName, ml::WorkObj* InParent);
	virtual bool StandbyLogin() override;
	virtual bool StandbyLogout() override;
	void SetLoadingScreen(bool bInDisable);

private:
	static constexpr uint32 SPINNER_SIZE = 64;

	layer::Obj* LoadingLayerObj = nullptr;
	uint8* ImageBuffer = nullptr;
	float SpinnerProgress = 0.0f;
	float SpinnerFade = 0.0f;
};

MM_NAMESPACE_END()
