#pragma once

#include "gf.h"

#include "GfSingleton.h"

#include "mm/Function.h"

MM_NAMESPACE(gf)

enum GfArtsMovieState : uint8
{
	GfArtsMovieState_None,
	GfArtsMovieState_Setup,
	GfArtsMovieState_Play,
	GfArtsMovieState_End,
};

class GfArtsMovie : public mm::PtrSingleton<GfArtsMovie>
{
public:
	static GfArtsMovie* Create();
	static void Destroy();

	GfArtsMovie();
	virtual ~GfArtsMovie() override;
	void StartSetup(const char* InFileName);
	void Update(const fw::UpdateInfo& InUpdateInfo);
	void UpdateSetup(const fw::UpdateInfo& InUpdateInfo);
	void UpdatePlay(const fw::UpdateInfo& InUpdateInfo);
	void UpdateCleanup(const fw::UpdateInfo& InUpdateInfo);
	GfArtsMovieState GetState() const;

private:
	GfArtsMovieState State = GfArtsMovieState_None;
	float TimeoutElapsed = 0.0f;
	mm::MemberFunction<void(GfArtsMovie::*)(const fw::UpdateInfo&)> UpdateCallback;
};

MM_NAMESPACE_END()
