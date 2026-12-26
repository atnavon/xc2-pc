#pragma once

#include "fw.h"

#include "IkSolver.h"

MM_NAMESPACE(fw)

enum FadeIkType : uint32
{
	FadeIkType_None,
	FadeIkType_In,
	FadeIkType_Out,
};

class FadeIkSolver : public fw::IkSolver
{
public:
	MM_RTTI_CHILD(fw::FadeIkSolver, fw::IkSolver);

	FadeIkSolver();
	virtual ~FadeIkSolver() override;
	virtual void Solve(const fw::UpdateInfo& InUpdateInfo) override;
	virtual bool IsEnable() const;
	virtual void OnEnable();
	virtual void OnDisable();
	virtual void CalcIk(const fw::UpdateInfo& InUpdateInfo) = 0;
	void FadeIn(float InDuration);
	void FadeOut(float InDuration);
	float CalcBezier(float InTime, float InValueStart, float InValueEnd) const;
	bool IsFade() const;
	bool IsFadeIn() const;
	bool IsFadeOut() const;

protected:
	fw::FadeIkType FadeType = fw::FadeIkType_None;
	float FadeDuration = 0.0f;
	float FadeStartAlpha = 0.0f;
	float FadeAlpha = 0.0f;
	float FadeElapsed = 0.0f;
};

MM_NAMESPACE_END()
