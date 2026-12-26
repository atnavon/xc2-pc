#include "DrMdoCtlSeamLight.h"

#include "DrEnvLightPack.h"
#include "DrManager.h"
#include "DrMdoCtlSeamBinary.h"
#include "DrMdoSeamLightChunk.h"

ml::DrMdoCtlSeamLight::DrMdoCtlSeamLight(uint8 InViewIndex)
	: ml::DrMdoCtlSeamLow(InViewIndex)
{
}

ml::DrMdoCtlSeamLight::~DrMdoCtlSeamLight()
{
}

void ml::DrMdoCtlSeamLight::FinalizeLight()
{
	ml::DrMdoSeamLightChunk* LightChunk = ActiveLightChunks.GetHead();

	while (LightChunk)
	{
		ml::DrMdoSeamLightChunk* NextLightChunk = ActiveLightChunks.GetNext(LightChunk);

		FreeLightChunk(LightChunk);
		LightChunk = NextLightChunk;
	}
}

void ml::DrMdoCtlSeamLight::UpdateLight()
{
	UpdateLightRead();
}

void ml::DrMdoCtlSeamLight::UpdateLightRead()
{
	float ReleaseDistance;

	if (SeamFlags.Test(ml::DrMdoCtlSeamFlag_CameraPosReset))
	{
		ReleaseDistance = 0.5f;
	}
	else
	{
		ReleaseDistance = 5.0f;
	}

	bool bUnload = SeamFlags.Test(ml::DrMdoCtlSeamFlag_OffScreen) or ReleaseFrameCounter >= 3;

	ml::DrMdoSeamLightChunk* LightChunk = ActiveLightChunks.GetHead();

	while (LightChunk)
	{
		ml::DrMdoSeamLightChunk* NextLightChunk = ActiveLightChunks.GetNext(LightChunk);

		if (LightChunk->Update(ReadManager, bUnload, ReleaseDistance))
		{
			FreeLightChunk(LightChunk);
		}
		else
		{
			if (ml::DrEnvLightPack* EnvPack = LightChunk->GetLightPack())
			{
				EnvPack->SetGroup(LightEnvPackGroup);
			}
		}

		LightChunk = NextLightChunk;
	}

	UpdateLightReadRequests();
}

void ml::DrMdoCtlSeamLight::UpdateLightReadRequests()
{
	if (LoadedLightChunkCount > 7)
	{
		return;
	}

	if (SeamFlags.TestAny(ml::DrMdoCtlSeamFlag_ReadQueueFull, ml::DrMdoCtlSeamFlag_ReadOff, ml::DrMdoCtlSeamFlag_OffScreen))
	{
		return;
	}

	for (uint32 i = 0; i < BinSeamData->LightChunkResourceCount; ++i)
	{
		if (LoadedLightChunksBitmap.Test(i))
		{
			continue;
		}

		const ml::bin::DrMdoSeamLightChunkResource* BinLightChunkResource = mm::Mem::Offset<ml::bin::DrMdoSeamLightChunkResource>(BinSeamData, BinSeamData->LightChunkResourcesOffset, i);

		if (DrawManager->IsPartIdHide(BinLightChunkResource->PartId))
		{
			continue;
		}

		if (not ReadManager.IsReadPosInBounds(BinLightChunkResource->BoundsMin, BinLightChunkResource->BoundsMax))
		{
			continue;
		}

		ReadManager.RequestRead_LightChunk(i);
	}
}

ml::DrMdoSeamLightChunk* ml::DrMdoCtlSeamLight::AllocLightChunk()
{
	ml::DrMdoSeamLightChunk* LightChunk = FreeLightChunks.PopFront();

	if (LightChunk)
	{
		ActiveLightChunks.Add(LightChunk);
	}

	return LightChunk;
}

void ml::DrMdoCtlSeamLight::FreeLightChunk(ml::DrMdoSeamLightChunk* InChunk)
{
	uint16 ResourceIndex = InChunk->GetResourceIndex();

	if (LoadedLightChunksBitmap.Test(ResourceIndex))
	{
		LoadedLightChunksBitmap.Clear(ResourceIndex);
		--LoadedLightChunkCount;
	}

	InChunk->FinalizeResource(ReadMemManager);

	ActiveLightChunks.Remove(InChunk);
	FreeLightChunks.Add(InChunk);
}

void ml::DrMdoCtlSeamLight::InitializeLightChunk(ml::DrMdoSeamLightChunk& InChunk)
{
	InChunk.Initialize();

	LoadedLightChunksBitmap.Set(InChunk.GetResourceIndex());
	LoadedLightChunkCount++;

	ml::DrEnvLightPack* EnvPack = InChunk.GetLightPack();

	EnvPack->SetGroupEnable(true);
	EnvPack->SetGroup(LightEnvPackGroup);
}
