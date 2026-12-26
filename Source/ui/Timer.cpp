#include "Timer.h"

#include "Util.h"

ui::Timer::Timer()
{
}

ui::Timer::~Timer()
{
}

void ui::Timer::Update(float InDeltaTime)
{
	Elapsed += InDeltaTime * Speed;
}

void ui::Timer::Start(uint64 InDuration)
{
	Duration = InDuration;
	Elapsed = 0.0f;
	Speed = 1.0f;
}

void ui::Timer::Stop()
{
	Duration = 0;
}

void ui::Timer::Restart()
{
	if (IsActive())
	{
		Elapsed = 0.0f;
	}
}

void ui::Timer::SetSpeed(float InSpeed)
{
	Speed = InSpeed;
}

bool ui::Timer::IsActive() const
{
	return Duration != 0;
}

bool ui::Timer::IsOver() const
{
	return Duration and ui::Util::TimeToUITime(Elapsed) >= Duration;
}
