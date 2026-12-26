#pragma once

#include "gf.h"

#include "GfSingleton.h"

MM_NAMESPACE(gf)

class GfMovieManager : public GfSingleton<GfMovieManager>
{
public:
	static void Open(bool bInOffscreen);
	static bool Load(const char* InPath);
	static void Play();
	static void Pause();
	static void Stop();
	static void Close();
	static bool IsOpen();
	static bool IsPlaying();
	static bool IsPause();
	static bool IsStandby();

	GfMovieManager();
	virtual ~GfMovieManager() override;

private:
	bool bOffscreen = false;
};

MM_NAMESPACE_END()
