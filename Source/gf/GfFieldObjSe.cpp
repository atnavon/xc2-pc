#include "GfFieldObjSe.h"

#include "GfFieldSound.h"

#include "fw/SoundCommon.h"
#include "fw/SoundManager.h"

GfFieldObjSe::GfFieldObjSe()
{
}

GfFieldObjSe::~GfFieldObjSe()
{
}

void GfFieldObjSe::Create(const GfFieldObjSeParams& InParams)
{
	Params = InParams;
	SoundPack = GfFieldSound::GetCommonPack();

	if (not SoundPack)
	{
		Dispose();

		return;
	}

	SeInfos.Initialize(GfMem_Program, InParams.SoundMax);
	ElapsedMap.Initialize(GfMem_Program);
}

void GfFieldObjSe::Dispose()
{
	SeInfos.Finalize();
	ElapsedMap.Finalize();

	Params = GfFieldObjSeParams();
}

void GfFieldObjSe::Update(float InDeltaTime)
{
	if (not Params.SoundMax)
	{
		return;
	}

	for (auto Iter = SeInfos.Iter(); Iter; ++Iter)
	{
		const GfFieldObjSeInfo& SeInfo = *Iter;

		if (not fw::SoundManager::Get().IsPlaying(SeInfo.SoundHandle))
		{
			Iter.RemoveCurrent();
		}
	}

	for (auto& Pair : ElapsedMap)
	{
		Pair.Value += InDeltaTime;
	}
}

void GfFieldObjSe::Play(uint16 InSoundId)
{
	if (SeInfos.GetSize() == SeInfos.GetCapacity())
	{
		return;
	}

	if (const float* Elapsed = ElapsedMap.Find(InSoundId))
	{
		if (*Elapsed < Params.WaitTime)
		{
			return;
		}
	}

	fw::SoundHandle SoundHandle = fw::SoundManager::Get().PlaySe(InSoundId, SoundPack, 1.0f, fw::SoundCategory_None);

	if (not SoundHandle)
	{
		return;
	}

	GfFieldObjSeInfo& SeInfo = SeInfos.Add();

	SeInfo.SoundId = InSoundId;
	SeInfo.SoundHandle = SoundHandle;

	ElapsedMap.FindOrAdd(InSoundId) = 0.0f;
}
