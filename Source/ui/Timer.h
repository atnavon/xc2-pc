#pragma once

#include "ui.h"

MM_NAMESPACE(ui)

class Timer : public mm::NoCopy
{
public:
	Timer();
	~Timer();
	void Update(float InDeltaTime);
	void Start(uint64 InDuration);
	void Stop();
	void Restart();
	void SetSpeed(float InSpeed);
	bool IsActive() const;
	bool IsOver() const;

private:
	uint64 Duration = 0;
	float Elapsed = 0.0f;
	float Speed = 1.0f;
};

MM_NAMESPACE_END()
