#include "Se.h"

#include "SeManager.h"
#include "Util.h"

#include "fw/SoundManager.h"
#include "fw/Transform.h"

#include "gf/GfGameManager.h"
#include "gf/GfObjAcc.h"

gmk::Se::Se()
{
}

gmk::Se::~Se()
{
	Dispose();
}

void gmk::Se::Create(const gmk::SeParams& InParams)
{
	Dispose();

	Params = InParams;
	Position = InParams.Position;

	CreateSe();
}

void gmk::Se::Dispose()
{
	DisposeSe(true);

	Params = gmk::SeParams();
}

void gmk::Se::Update(float InDeltaTime)
{
	if (not Params.SoundPack or not Params.SoundId or not SoundHandle or bMute or not gmk::Util::IsPlayerExist())
	{
		return;
	}

	if (Params.DistanceFar <= 0.0f)
	{
		return;
	}

	if (Params.GameObjHandle)
	{
		GfObjAcc GameObjAcc(Params.GameObjHandle);

		if (GameObjAcc.IsValidTransform())
		{
			Position = GameObjAcc.GetWorldTransformNoSync().Position;
		}
	}

	float Distance = mm::Vec3::Distance(gmk::Util::GetPlayerPos(), Position);
	float Alpha = mm::Math::AlphaSafe(Distance, Params.DistanceNear, Params.DistanceFar);
	float Volume = mm::Math::Sat(mm::Math::Lerp(Params.VolumeNear, Params.VolumeFar, Alpha));

	if (GfGameManager::IsRoom())
	{
		Volume *= Params.VolumeRoom;
	}

	fw::SoundManager::Get().SetVolume(SoundHandle, Volume, 0.0f);
}

void gmk::Se::CreateSe()
{
	DisposeSe(true);

	SoundHandle = fw::SoundManager::Get().PlaySe(Params.SoundId, Params.SoundPack, Params.VolumeFar, Params.Category);

	if (SoundHandle)
	{
		gmk::SeManager::Get().AddActiveSe(this);
	}
	else
	{
		Dispose();
	}
}

void gmk::Se::DisposeSe(bool bInFadeOut)
{
	if (SoundHandle)
	{
		gmk::SeManager::Get().RemoveActiveSe(this);

		if (not bInFadeOut or fw::SoundManager::Get().IsLoop(SoundHandle))
		{
			fw::SoundManager::Get().Stop(SoundHandle, bInFadeOut ? 1.0f : 0.0f);
		}

		SoundHandle = fw::SoundHandle();
	}
}

bool gmk::Se::IsPlayEnd() const
{
	return not fw::SoundManager::Get().IsPlaying(SoundHandle);
}
