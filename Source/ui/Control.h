#pragma once

#include "ui.h"

#include "mm/InlineVector.h"

MM_NAMESPACE(ui)

enum CurveType : uint32
{
	CurveType_Linear,
	CurveType_Sin90,
	CurveType_Sin90Rev,
	CurveType_Triangle,
	CurveType_Sin180,
	CurveType_Sin180Rev,
};

struct ControlMethodInfo
{
	ui::ControlMethod* Method = nullptr;
	ui::ControlCurve* Curve = nullptr;
};

class Control : public mm::NoCopy
{
public:
	Control();
	~Control();
	void Start(ui::Obj* InObj, float InDuration, const mm::InlineVector<ui::ControlMethodInfo, 5>& InMethodInfos, bool bInLooping);
	void Stop();
	void Update(float InDeltaTime);
	void ExecuteMethods(const ui::ControlMethodTimeInfo& InTimeInfo);
	void SetSpeed(float InSpeed);
	bool IsBusy() const;
	bool IsLooping() const;
	float GetDuration() const;
	float GetProgress() const;
	ui::Obj* GetObj() const;

private:
	mm::Ref<ui::Obj> Obj;
	float Speed = 1.0f;
	float ElapsedTime = 0.0f;
	float Duration = 0.0f;
	uint32 LoopCount = 0;
	bool bLooping = false;
	mm::InlineVector<ui::ControlMethodInfo, 5> MethodInfos;
};

MM_NAMESPACE_END()
