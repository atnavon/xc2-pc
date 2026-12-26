#pragma once

#include "ui.h"

#include "ControlCurve.h"
#include "ControlManager.h"
#include "IControlUpdater.h"
#include "Util.h"

MM_NAMESPACE(ui)

template <uint8 TCount>
class ControlSimple
{
public:
	void SetRange(uint32 InIndex, float InMin, float InMax)
	{
		MM_ASSERT(InIndex < TCount);

		Value[InIndex] = InMin;
		StartValue[InIndex] = InMin;
		EndValue[InIndex] = InMax;
	}

	void Start(float InDuration, float InSpeed = 1.0f, bool bInLooping = false, ui::CurveType InCurveType = ui::CurveType_Linear)
	{
		Elapsed = 0.0f;
		Duration = InDuration;
		Speed = InSpeed;
		bLooping = bInLooping;
		Curve = ui::Util::GetCurve(InCurveType);
	}

	void Stop()
	{
		Elapsed = Duration;
	}

	void SetPaused(bool bInPaused)
	{
		bPaused = bInPaused;
	}

	void SetSpeed(float InSpeed)
	{
		Speed = InSpeed;
	}

	void Update(float InDeltaTime)
	{
		if (InDeltaTime == 0.0f)
		{
			return;
		}

		if (Elapsed == Duration)
		{
			return;
		}

		if (bPaused)
		{
			return;
		}

		Elapsed += InDeltaTime * Speed;

		if (Elapsed >= Duration)
		{
			if (bLooping)
			{
				Elapsed -= Duration;
			}
			else
			{
				Elapsed = Duration;
			}
		}

		float Progress;

		if (Curve)
		{
			Progress = Curve->Calc(Elapsed, 0.0f, 1.0f, Duration);
		}
		else
		{
			Progress = Elapsed / Duration;
		}

		for (uint32 i = 0; i < TCount; ++i)
		{
			Value[i] = mm::Math::Lerp(StartValue[i], EndValue[i], Progress);
		}
	}

	bool IsBusy() const
	{
		return Elapsed != Duration;
	}

	float GetValue(uint32 InIndex) const
	{
		MM_ASSERT(InIndex < TCount);

		return Value[InIndex];
	}

	float GetMin(uint32 InIndex) const
	{
		MM_ASSERT(InIndex < TCount);

		return StartValue[InIndex];
	}

	float GetMax(uint32 InIndex) const
	{
		MM_ASSERT(InIndex < TCount);

		return EndValue[InIndex];
	}

private:
	float Elapsed = 0.0f;
	float Duration = 0.0f;
	float Speed = 1.0f;
	bool bPaused = false;
	bool bLooping = false;
	ui::ControlCurve* Curve = nullptr;
	float StartValue[TCount] = {};
	float EndValue[TCount] = {};
	float Value[TCount] = {};
};

template <uint8 TCount>
class ControlSimpleUpdater : public IControlUpdater
{
public:
	virtual ~ControlSimpleUpdater() override
	{
		Stop();
	}

	virtual bool IControlUpdater_Update(float InDeltaTime) override
	{
		if (not Control)
		{
			return false;
		}

		Control->Update(InDeltaTime);

		return Control->IsBusy();
	}

	void Start(ui::ControlSimple<TCount>* InControl)
	{
		Control = InControl;

		ui::ControlManager::Get().AddUpdater(this);
	}

	void Stop()
	{
		if (Control)
		{
			ui::ControlManager::Get().RemoveUpdater(this);
		}

		Control = nullptr;
	}

	bool IsActive() const
	{
		return Control;
	}

private:
	ui::ControlSimple<TCount>* Control = nullptr;
};

MM_NAMESPACE_END()
