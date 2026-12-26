#pragma once

#include "gf.h"

#include "GfSingleton.h"

#include "mm/Function.h"

MM_NAMESPACE(gf)

class GfSlowAttack : public GfSingleton<GfSlowAttack>
{
public:
	static void Update(const fw::UpdateInfo& InUpdateInfo);
	static void ExecuteSlow();

	GfSlowAttack();
	virtual ~GfSlowAttack() override;
	void UpdateIdle(const fw::UpdateInfo& InUpdateInfo);
	void UpdatePlay(const fw::UpdateInfo& InUpdateInfo);
	void UpdateTerm(const fw::UpdateInfo& InUpdateInfo);
	void SetSpeed(float InSpeed);

private:
	bool bPlay = false;
	mm::MemberFunction<void(GfSlowAttack::*)(const fw::UpdateInfo&)> UpdateCallback;
};

MM_NAMESPACE_END()
