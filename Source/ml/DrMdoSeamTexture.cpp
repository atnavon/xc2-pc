#include "DrMdoSeamTexture.h"

#include "DrMdoCtlSeamBinary.h"
#include "DrMdoSeamReadMemManager.h"

#include "grlib/Texture.h"

#include "mm/PackedBufferBuilder.h"

ml::DrMdoSeamTexture::DrMdoSeamTexture(uint16 InIndex)
	: ml::DrMdoSeamResource(InIndex)
{
}

ml::DrMdoSeamTexture::~DrMdoSeamTexture()
{
	Finalize();
}

void ml::DrMdoSeamTexture::FinalizeResource(ml::DrMdoSeamReadMemManager& InReadMemManager)
{
	if (HighResReadBufferObj)
	{
		InReadMemManager.FreeBufferObj(HighResReadBufferObj);

		HighResReadBufferObj = nullptr;
	}

	Finalize();

	ml::DrMdoSeamResource::FinalizeResource(InReadMemManager);
}

void ml::DrMdoSeamTexture::Initialize(ml::DrMdoSeamReadMemManager& InReadMemManager)
{
	Finalize();

	MidResReleaseElapsed = 0.0f;
	HighResReleaseElapsed = 0.0f;

	grlib::TextureUsageFlags UsageFlags = grlib::TextureUsageFlag_Texture;

	if (GetHighResDataSize() > 0)
	{
		UsageFlags |= grlib::TextureUsageFlag_Mix;
	}

	Texture.Initialize(ReadBufferObj->Buffer, ReadBufferObj->Size, UsageFlags);

	InReadMemManager.FreeBufferObj(ReadBufferObj);

	ReadBufferObj = nullptr;
}

void ml::DrMdoSeamTexture::Finalize()
{
	Texture.Finalize();
}

void ml::DrMdoSeamTexture::InitializeHighResResource(ml::DrMdoSeamReadBuffer* InReadBuffer)
{
	HighResReadBufferObj = InReadBuffer;

	MidResReleaseElapsed = 0.0f;
	HighResReleaseElapsed = 0.0f;
}

void ml::DrMdoSeamTexture::InitializeHighRes(ml::DrMdoSeamReadMemManager& InReadMemManager)
{
	Texture.SetMixData(HighResReadBufferObj->Buffer, HighResReadBufferObj->Size);

	InReadMemManager.FreeBufferObj(HighResReadBufferObj);

	HighResReadBufferObj = nullptr;
}

void ml::DrMdoSeamTexture::SetHighRes(bool bInEnable)
{
	Texture.SetMixEnabled(bInEnable);
}

float ml::DrMdoSeamTexture::IncreaseMidResReleaseElapsed(float InDeltaFrame)
{
	MidResReleaseElapsed += InDeltaFrame;

	return MidResReleaseElapsed;
}

void ml::DrMdoSeamTexture::ResetMidResReleaseElapsed()
{
	MidResReleaseElapsed = 0.0f;
}

float ml::DrMdoSeamTexture::IncreaseHighResReleaseElapsed(float InDeltaFrame)
{
	HighResReleaseElapsed += InDeltaFrame;

	return HighResReleaseElapsed;
}

void ml::DrMdoSeamTexture::ResetHighResReleaseElapsed()
{
	HighResReleaseElapsed = 0.0f;
}

grlib::Texture* ml::DrMdoSeamTexture::GetTexture()
{
	return &Texture;
}

bool ml::DrMdoSeamTexture::SupportsHighRes()
{
	return Texture.GetMixMode() != grlib::TextureMixMode_None;
}

bool ml::DrMdoSeamTexture::HasHighResData()
{
	return Texture.GetMixMode() == grlib::TextureMixMode_Permanent and Texture.GetMixState() == grlib::TextureMixState_Disabled;
}

bool ml::DrMdoSeamTexture::IsHighRes()
{
	return Texture.GetMixState() == grlib::TextureMixState_Enabled;
}

uint32 ml::DrMdoSeamTexture::GetMidResDataSize()
{
	return mm::Cast<ml::bin::DrMdoSeamTextureResource>(BinResource)->MidResDataSize;
}

uint32 ml::DrMdoSeamTexture::GetHighResDataSize()
{
	return mm::Cast<ml::bin::DrMdoSeamTextureResource>(BinResource)->HighResDataSize;
}
