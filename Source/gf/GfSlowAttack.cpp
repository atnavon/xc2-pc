#include "GfSlowAttack.h"

#include "GfGameSpeed.h"
#include "GfSoundManager.h"

void GfSlowAttack::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (This->UpdateCallback)
	{
		This->UpdateCallback(This, InUpdateInfo);
	}

	This->bPlay = false;
}

void GfSlowAttack::ExecuteSlow()
{
	This->bPlay = true;
}

GfSlowAttack::GfSlowAttack()
{
	This->UpdateCallback = &GfSlowAttack::UpdateIdle;
}

GfSlowAttack::~GfSlowAttack()
{
}

void GfSlowAttack::UpdateIdle(const fw::UpdateInfo& InUpdateInfo)
{
	if (bPlay)
	{
		UpdateCallback = &GfSlowAttack::UpdatePlay;
	}
}

void GfSlowAttack::UpdatePlay(const fw::UpdateInfo& InUpdateInfo)
{
	SetSpeed(mm::Math::Max(GfGameSpeed::GetPlaySpeed(), 0.001f));

	if (not bPlay)
	{
		UpdateCallback = &GfSlowAttack::UpdateTerm;
	}
}

void GfSlowAttack::UpdateTerm(const fw::UpdateInfo& InUpdateInfo)
{
	SetSpeed(1.0f);

	UpdateCallback = &GfSlowAttack::UpdateIdle;
}

void GfSlowAttack::SetSpeed(float InSpeed)
{
	GfSoundManager::SetCategoryPitch(fw::SoundCategory_Field, InSpeed, 0.0f);
	GfSoundManager::SetCategoryPitch(fw::SoundCategory_Gimmick, InSpeed, 0.0f);
	GfSoundManager::SetCategoryPitch(fw::SoundCategory_Env, InSpeed, 0.0f);
	GfSoundManager::SetCategoryPitch(fw::SoundCategory_Weather, InSpeed, 0.0f);
	GfSoundManager::SetCategoryPitch(fw::SoundCategory_Character, InSpeed, 0.0f);
}
