#pragma once

#include "mov.h"

#include "mm/Vec2.h"

MM_NAMESPACE(mov)

class Movie : public mm::NoCopy
{
public:
	Movie();
	~Movie();
	void Initialize(mm::MemHandle InMemHandle);
	void Finalize();
	void Update(void* InBuffer, uint32 InBufferWidth, uint32 InBufferHeight);
	bool Load(const char* InPath);
	void Play();
	void Pause();
	void Stop();
	void SetBackground(bool bInEnable);
	bool IsPlay() const;
	bool IsPause() const;
	bool IsStandby() const;
	mm::Vec2i16 GetSize() const;

private:
	mov::MoviePlayer* Player = nullptr;
	mm::MemHandle MemHandle;
	bool bBackground = false;
	bool bBackgroundPause = false;
};

MM_NAMESPACE_END()
