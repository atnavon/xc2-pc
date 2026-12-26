#include "ObjDmgSe.h"

#include "fw/SoundCommon.h"
#include "fw/SoundManager.h"

gmk::ObjDmgSe::ObjDmgSe()
{
}

gmk::ObjDmgSe::~ObjDmgSe()
{
	gmk::ObjDmgSe::Dispose();
}

void gmk::ObjDmgSe::Dispose()
{
	DisposeSe(false);
	DisposePhantom();

	gmk::Obj::Dispose();
}

void gmk::ObjDmgSe::SetDisp(bool bInDisp)
{
	bDisp = bInDisp;

	ApplyDisp();
}

void gmk::ObjDmgSe::ApplyDisp()
{
	if (SoundHandle)
	{
		fw::SoundManager::Get().SetVolume(SoundHandle, bDisp ? Volume : 0.0f, 0.0f);
	}
}

void gmk::ObjDmgSe::CreatePhantom()
{
	if (not CanCreateGameObj())
	{
		return;
	}

	if (IsAreaShape())
	{
		Phantom.Create(this, nullptr, false);
	}
}

void gmk::ObjDmgSe::DisposePhantom()
{
	Phantom.Dispose();
}

void gmk::ObjDmgSe::CreateSe(fw::SoundPack* InSoundPack, uint32 InSoundId)
{
	if (not CanCreateGameObj())
	{
		return;
	}

	DisposeSe(false);

	SoundHandle = fw::SoundManager::Get().PlaySe(InSoundId, InSoundPack, 1.0f, fw::SoundCategory_Env);

	if (SoundHandle)
	{
		fw::SoundManager::Get().SetPosition(SoundHandle, GetPosition());
	}
}

void gmk::ObjDmgSe::DisposeSe(bool bInFadeOut)
{
	if (SoundHandle)
	{
		fw::SoundManager::Get().Stop(SoundHandle, bInFadeOut ? 1.0f : 0.0f);

		SoundHandle = fw::SoundHandle();
	}
}

void gmk::ObjDmgSe::SetVolume(float InVolume, float InFadeTime)
{
	Volume = InVolume;

	fw::SoundManager::Get().SetVolume(SoundHandle, InVolume, InFadeTime);
}

bool gmk::ObjDmgSe::IsPopCondMatched() const
{
	return not Phantom.IsValid() or Phantom.IsEnter();
}

bool gmk::ObjDmgSe::IsCreated() const
{
	return SoundHandle != fw::SoundHandle();
}
