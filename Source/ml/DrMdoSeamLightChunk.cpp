#include "DrMdoSeamLightChunk.h"

#include "DrEnvLightPack.h"
#include "DrEnvManager.h"
#include "DrManager.h"
#include "DrMdoCtlSeamBinary.h"
#include "DrMdoSeamReadManager.h"
#include "DrMdoSeamReadMemManager.h"

ml::DrMdoSeamLightChunk::DrMdoSeamLightChunk(uint16 InIndex)
	: ml::DrMdoSeamResource(InIndex)
{
}

ml::DrMdoSeamLightChunk::~DrMdoSeamLightChunk()
{
	Finalize();
}

void ml::DrMdoSeamLightChunk::FinalizeResource(ml::DrMdoSeamReadMemManager& InReadMemManager)
{
	Finalize();

	ml::DrMdoSeamResource::FinalizeResource(InReadMemManager);
}

void ml::DrMdoSeamLightChunk::Initialize()
{
	Flags.Clear();
	ReleaseElapsed = 0.0f;

	LightPack = ml::DrManager::Get().GetEnvManager().CreateLightPack(ReadBufferObj->Buffer);
}

void ml::DrMdoSeamLightChunk::Finalize()
{
	mm::SafeRelease(LightPack);

	Flags.Clear();
}

bool ml::DrMdoSeamLightChunk::Update(ml::DrMdoSeamReadManager& InReadManager, bool bInUnload, float InReleaseDistance)
{
	if (Flags.Test(ml::DrMdoSeamLightChunkFlag_Release))
	{
		return true;
	}

	if (not LightPack)
	{
		ReleaseElapsed = 0.0f;

		return false;
	}

	const ml::bin::DrMdoSeamLightChunkResource* BinChunkResource = mm::Cast<ml::bin::DrMdoSeamLightChunkResource>(BinResource);

	if (bInUnload)
	{
		ReleaseElapsed = RELEASE_FRAME;
	}
	else if (ml::DrManager::Get().IsPartIdHide(BinChunkResource->PartId))
	{
		ReleaseElapsed = RELEASE_FRAME;
	}
	else if (ReleaseElapsed < RELEASE_FRAME)
	{
		if (not InReadManager.IsReadPosInBounds(BinChunkResource->BoundsMin, BinChunkResource->BoundsMax, InReleaseDistance))
		{
			ReleaseElapsed += ml::DrManager::Get().GetSpeed();
		}
		else
		{
			ReleaseElapsed = 0.0f;
		}
	}

	if (ReleaseElapsed >= RELEASE_FRAME)
	{
		mm::SafeRelease(LightPack);

		Flags.Set(ml::DrMdoSeamLightChunkFlag_Release);
	}

	return false;
}

ml::DrEnvLightPack* ml::DrMdoSeamLightChunk::GetLightPack()
{
	return LightPack;
}
