#include "DrMdoCtlSeamRead.h"

#include "DrManager.h"
#include "DrMdoCtlSeamBinary.h"
#include "DrMdoSeamBaseChunk.h"
#include "DrMdoSeamEnvChunk.h"
#include "DrMdoSeamGeometryList.h"
#include "DrMdoSeamInstChunk.h"
#include "DrMdoSeamLightChunk.h"
#include "DrMdoSeamLowChunk.h"
#include "DrMdoSeamMpfChunk.h"
#include "DrMdoSeamTexture.h"
#include "DrMdoSeamTextureList.h"

ml::DrMdoCtlSeamRead::DrMdoCtlSeamRead(uint8 InViewIndex)
	: ml::DrMdoCtlSeamLight(InViewIndex)
{
}

ml::DrMdoCtlSeamRead::~DrMdoCtlSeamRead()
{
}

void ml::DrMdoCtlSeamRead::UpdateActiveReads()
{
	for (auto Iter = ActiveReads.Iter(); Iter; ++Iter)
	{
		const ml::DrMdoSeamReadActive& ActiveRead = *Iter;

		bool bCompleted = false;

		if (not SeamFlags.Test(ml::DrMdoCtlSeamFlag_Release))
		{
			bCompleted = ReadFileManager.IsReadCompleted(ActiveRead.ChannelIndex);
		}

		switch (ActiveRead.ResourceType)
		{
			case ml::DrMdoSeamReadType_BaseChunk:
				WaitRead_BaseChunk(ActiveRead, bCompleted);
				break;
			case ml::DrMdoSeamReadType_LowChunk:
				WaitRead_LowChunk(ActiveRead, bCompleted);
				break;
			case ml::DrMdoSeamReadType_InstChunk:
				WaitRead_InstChunk(ActiveRead, bCompleted);
				break;
			case ml::DrMdoSeamReadType_MpfChunk:
				WaitRead_MpfChunk(ActiveRead, bCompleted);
				break;
			case ml::DrMdoSeamReadType_EnvChunk:
				WaitRead_EnvChunk(ActiveRead, bCompleted);
				break;
			case ml::DrMdoSeamReadType_BaseGeometryList:
				WaitRead_BaseGeometryList(ActiveRead, bCompleted);
				break;
			case ml::DrMdoSeamReadType_GeometryList:
				WaitRead_GeometryList(ActiveRead, bCompleted);
				break;
			case ml::DrMdoSeamReadType_MidResTexture:
				WaitRead_MidResTexture(ActiveRead, bCompleted);
				break;
			case ml::DrMdoSeamReadType_HighResTexture:
				WaitRead_HighResTexture(ActiveRead, bCompleted);
				break;
			case ml::DrMdoSeamReadType_TextureList:
				WaitRead_TextureList(ActiveRead, bCompleted);
				break;
			case ml::DrMdoSeamReadType_InstInstanceList:
				WaitRead_InstInstanceList(ActiveRead, bCompleted);
				break;
			case ml::DrMdoSeamReadType_MpfInstanceList:
				WaitRead_MpfInstanceList(ActiveRead, bCompleted);
				break;
			case ml::DrMdoSeamReadType_MpfPoliList:
				WaitRead_MpfPoliList(ActiveRead, bCompleted);
				break;
			case ml::DrMdoSeamReadType_LightChunk:
				WaitRead_LightChunk(ActiveRead, bCompleted);
				break;
		}

		if (bCompleted)
		{
			Iter.RemoveCurrent();
		}
		else
		{
			mm::Bit::Set(ActiveReadTypeBitmap, ActiveRead.ResourceType);
		}
	}

	if (ActiveReads.IsFull())
	{
		SeamFlags.Set(ml::DrMdoCtlSeamFlag_ReadQueueFull);
	}
}

void ml::DrMdoCtlSeamRead::UpdatePendingReads()
{
	HighResTextureReadSkipRemaining = mm::Math::Max(HighResTextureReadSkipRemaining - DrawManager->GetSpeed(), 0.0f);

	if (HighResTextureReadSkipRemaining > 0.0f or DrawManager->IsStreamingRead())
	{
		ReadManager.ClearHighResTextureReadRequests();
	}

	if (SeamFlags.TestAny(ml::DrMdoCtlSeamFlag_Release, ml::DrMdoCtlSeamFlag_OffScreen, ml::DrMdoCtlSeamFlag_ReadQueueFull))
	{
		return;
	}

	ml::DrMdoSeamReadPending PendingReads[ml::SEAM_READ_MAX];
	uint32 PendingReadCount;
	bool bRead;
	bool bRenderRead;

	ReadManager.EndUpdate(PendingReads, PendingReadCount, bRead, bRenderRead, DrawManager->GetSeamReadLevel(), ActiveReads.GetData(), ActiveReads.GetSize());

	if (bRead)
	{
		SeamFlags.Set(ml::DrMdoCtlSeamFlag_ReadInProgress);
	}

	if (bRenderRead)
	{
		SeamFlags.Set(ml::DrMdoCtlSeamFlag_RenderReadInProgress);
	}

	if (ReadFileManager.CanRead())
	{
		uint32 ReadCount = mm::Math::Min(ReadFileManager.GetAvailableReadCount(), PendingReadCount);

		for (uint32 i = 0; i < ReadCount; ++i)
		{
			const ml::DrMdoSeamReadPending& PendingRead = PendingReads[i];

			switch (PendingRead.ResourceType)
			{
				case ml::DrMdoSeamReadType_BaseChunk:
					RequestRead_BaseChunk(PendingRead);
					break;
				case ml::DrMdoSeamReadType_LowChunk:
					RequestRead_LowChunk(PendingRead);
					break;
				case ml::DrMdoSeamReadType_InstChunk:
					RequestRead_InstChunk(PendingRead);
					break;
				case ml::DrMdoSeamReadType_MpfChunk:
					RequestRead_MpfChunk(PendingRead);
					break;
				case ml::DrMdoSeamReadType_EnvChunk:
					RequestRead_EnvChunk(PendingRead);
					break;
				case ml::DrMdoSeamReadType_BaseGeometryList:
					RequestRead_BaseGeometryList(PendingRead);
					break;
				case ml::DrMdoSeamReadType_GeometryList:
					RequestRead_GeometryList(PendingRead);
					break;
				case ml::DrMdoSeamReadType_MidResTexture:
					RequestRead_MidResTexture(PendingRead);
					break;
				case ml::DrMdoSeamReadType_HighResTexture:
					RequestRead_HighResTexture(PendingRead);
					break;
				case ml::DrMdoSeamReadType_TextureList:
					RequestRead_TextureList(PendingRead);
					break;
				case ml::DrMdoSeamReadType_InstInstanceList:
					RequestRead_InstInstanceList(PendingRead);
					break;
				case ml::DrMdoSeamReadType_MpfInstanceList:
					RequestRead_MpfInstanceList(PendingRead);
					break;
				case ml::DrMdoSeamReadType_MpfPoliList:
					RequestRead_MpfPoliList(PendingRead);
					break;
				case ml::DrMdoSeamReadType_LightChunk:
					RequestRead_LightChunk(PendingRead);
					break;
			}

			mm::Bit::Set(ActiveReadTypeBitmap, PendingRead.ResourceType);
		}
	}
}

void ml::DrMdoCtlSeamRead::RequestRead_BaseChunk(const ml::DrMdoSeamReadPending& InRead)
{
	const ml::bin::DrMdoSeamBaseChunkResource* BinResource = mm::Mem::Offset<ml::bin::DrMdoSeamBaseChunkResource>(BinSeamData, BinSeamData->BaseChunkResourcesOffset, InRead.ResourceIndex);

	if (ml::DrMdoSeamReadBuffer* BufferObj = ReadMemManager.GetBufferObj(BinResource->DataSize))
	{
		if (ml::DrMdoSeamBaseChunk* BaseChunk = AllocBaseChunk())
		{
			uint32 ChannelIndex;

			if (ReadFileManager.Read(ChannelIndex, BinResource->DataOffset, BinResource->DataSize, BufferObj->Buffer, BufferObj->Size))
			{
				BaseChunk->InitializeResource(BinResource, InRead.ResourceIndex, BufferObj);

				AddActiveRead(BufferObj, InRead, ChannelIndex, BaseChunk);

				BufferObj->Flags.Set(ml::DrMdoSeamReadBufferFlag_Reading);

				SeamFlags.Set(ml::DrMdoCtlSeamFlag_RenderReadInProgress);

				return;
			}

			FreeBaseChunk(BaseChunk);
		}

		ReadMemManager.FreeBufferObj(BufferObj);
	}

	SetReadError(ml::DrMdoSeamReadType_BaseChunk, BinResource->DataSize);
}

void ml::DrMdoCtlSeamRead::RequestRead_LowChunk(const ml::DrMdoSeamReadPending& InRead)
{
	const ml::bin::DrMdoSeamLowChunkResource* BinResource = mm::Mem::Offset<ml::bin::DrMdoSeamLowChunkResource>(BinSeamData, BinSeamData->LowChunkResourcesOffset, InRead.ResourceIndex);

	if (ml::DrMdoSeamReadBuffer* BufferObj = ReadMemManager.GetBufferObj(BinResource->DataSize))
	{
		if (ml::DrMdoSeamLowChunk* LowChunk = AllocLowChunk())
		{
			uint32 ChannelIndex;

			if (ReadFileManager.Read(ChannelIndex, BinResource->DataOffset, BinResource->DataSize, BufferObj->Buffer, BufferObj->Size))
			{
				LowChunk->InitializeResource(BinResource, InRead.ResourceIndex, BufferObj);

				AddActiveRead(BufferObj, InRead, ChannelIndex, LowChunk);

				BufferObj->Flags.Set(ml::DrMdoSeamReadBufferFlag_Reading);

				SeamFlags.Set(ml::DrMdoCtlSeamFlag_RenderReadInProgress);

				return;
			}

			FreeLowChunk(LowChunk);
		}

		ReadMemManager.FreeBufferObj(BufferObj);
	}

	SetReadError(ml::DrMdoSeamReadType_LowChunk, BinResource->DataSize);
}

void ml::DrMdoCtlSeamRead::RequestRead_InstChunk(const ml::DrMdoSeamReadPending& InRead)
{
	const ml::bin::DrMdoSeamInstChunkResource* BinResource = mm::Mem::Offset<ml::bin::DrMdoSeamInstChunkResource>(BinSeamData, BinSeamData->InstChunkResourcesOffset, InRead.ResourceIndex);

	if (ml::DrMdoSeamReadBuffer* BufferObj = ReadMemManager.GetBufferObj(BinResource->DataSize))
	{
		if (ml::DrMdoSeamInstChunk* InstChunk = AllocInstChunk())
		{
			uint32 ChannelIndex;

			if (ReadFileManager.Read(ChannelIndex, BinResource->DataOffset, BinResource->DataSize, BufferObj->Buffer, BufferObj->Size))
			{
				InstChunk->InitializeResource(BinResource, InRead.ResourceIndex, BufferObj);

				AddActiveRead(BufferObj, InRead, ChannelIndex, InstChunk);

				BufferObj->Flags.Set(ml::DrMdoSeamReadBufferFlag_Reading);

				SeamFlags.Set(ml::DrMdoCtlSeamFlag_RenderReadInProgress);

				return;
			}

			FreeInstChunk(InstChunk);
		}

		ReadMemManager.FreeBufferObj(BufferObj);
	}

	SetReadError(ml::DrMdoSeamReadType_InstChunk, BinResource->DataSize);
}

void ml::DrMdoCtlSeamRead::RequestRead_MpfChunk(const ml::DrMdoSeamReadPending& InRead)
{
	const ml::bin::DrMdoSeamMpfChunkResource* BinResource = mm::Mem::Offset<ml::bin::DrMdoSeamMpfChunkResource>(BinSeamData, BinSeamData->MpfChunkResourcesOffset, InRead.ResourceIndex);

	if (ml::DrMdoSeamReadBuffer* BufferObj = ReadMemManager.GetBufferObj(BinResource->DataSize))
	{
		if (ml::DrMdoSeamMpfChunk* MpfChunk = AllocMpfChunk())
		{
			uint32 ChannelIndex;

			if (ReadFileManager.Read(ChannelIndex, BinResource->DataOffset, BinResource->DataSize, BufferObj->Buffer, BufferObj->Size))
			{
				MpfChunk->InitializeResource(BinResource, InRead.ResourceIndex, BufferObj);

				AddActiveRead(BufferObj, InRead, ChannelIndex, MpfChunk);

				BufferObj->Flags.Set(ml::DrMdoSeamReadBufferFlag_Reading);

				SeamFlags.Set(ml::DrMdoCtlSeamFlag_RenderReadInProgress);

				return;
			}

			FreeMpfChunk(MpfChunk);
		}

		ReadMemManager.FreeBufferObj(BufferObj);
	}

	SetReadError(ml::DrMdoSeamReadType_MpfChunk, BinResource->DataSize);
}

void ml::DrMdoCtlSeamRead::RequestRead_EnvChunk(const ml::DrMdoSeamReadPending& InRead)
{
	const ml::bin::DrMdoSeamEnvChunkResource* BinResource = mm::Mem::Offset<ml::bin::DrMdoSeamEnvChunkResource>(BinSeamData, BinSeamData->EnvChunkResourcesOffset, InRead.ResourceIndex);

	if (ml::DrMdoSeamReadBuffer* BufferObj = ReadMemManager.GetBufferObj(BinResource->DataSize))
	{
		if (ml::DrMdoSeamEnvChunk* EnvChunk = AllocEnvChunk())
		{
			uint32 ChannelIndex;

			if (ReadFileManager.Read(ChannelIndex, BinResource->DataOffset, BinResource->DataSize, BufferObj->Buffer, BufferObj->Size))
			{
				EnvChunk->InitializeResource(BinResource, InRead.ResourceIndex, BufferObj);

				AddActiveRead(BufferObj, InRead, ChannelIndex, EnvChunk);

				BufferObj->Flags.Set(ml::DrMdoSeamReadBufferFlag_Reading);

				SeamFlags.Set(ml::DrMdoCtlSeamFlag_RenderReadInProgress);

				return;
			}

			FreeEnvChunk(EnvChunk);
		}

		ReadMemManager.FreeBufferObj(BufferObj);
	}

	SetReadError(ml::DrMdoSeamReadType_EnvChunk, BinResource->DataSize);
}

void ml::DrMdoCtlSeamRead::RequestRead_BaseGeometryList(const ml::DrMdoSeamReadPending& InRead)
{
	ml::DrMdoSeamBaseChunk* BaseChunk = mm::Cast<ml::DrMdoSeamBaseChunk>(InRead.Owner);
	const ml::bin::DrMdoSeamResource* BinResource = mm::Mem::Offset<ml::bin::DrMdoSeamResource>(BinSeamData, BinSeamData->BaseGeometryListResourcesOffset, InRead.ResourceIndex);

	if (ml::DrMdoSeamReadBuffer* BufferObj = ReadMemManager.GetBufferObj(BinResource->DataSize))
	{
		uint32 ChannelIndex;

		if (ReadFileManager.Read(ChannelIndex, BinResource->DataOffset, BinResource->DataSize, BufferObj->Buffer, BufferObj->Size))
		{
			BaseChunk->SetReadingGeometryLists();

			AddActiveRead(BufferObj, InRead, ChannelIndex, BaseChunk);

			BufferObj->Flags.Set(ml::DrMdoSeamReadBufferFlag_Reading);
			BufferObj->Flags.Set(ml::DrMdoSeamReadBufferFlag_Unreferenced);

			SeamFlags.Set(ml::DrMdoCtlSeamFlag_RenderReadInProgress);

			return;
		}

		ReadMemManager.FreeBufferObj(BufferObj);
	}

	SetReadError(ml::DrMdoSeamReadType_BaseGeometryList, BinResource->DataSize);
}

void ml::DrMdoCtlSeamRead::RequestRead_GeometryList(const ml::DrMdoSeamReadPending& InRead)
{
	const ml::bin::DrMdoSeamResource* BinResource = mm::Mem::Offset<ml::bin::DrMdoSeamResource>(BinSeamData, BinSeamData->GeometryListResourcesOffset, InRead.ResourceIndex);

	if (ml::DrMdoSeamReadBuffer* BufferObj = ReadMemManager.GetBufferObj(BinResource->DataSize))
	{
		if (ml::DrMdoSeamGeometryList* GeometryList = AllocGeometryList())
		{
			uint32 ChannelIndex;

			if (ReadFileManager.Read(ChannelIndex, BinResource->DataOffset, BinResource->DataSize, BufferObj->Buffer, BufferObj->Size))
			{
				GeometryList->InitializeResource(BinResource, InRead.ResourceIndex, BufferObj);

				AddActiveRead(BufferObj, InRead, ChannelIndex, GeometryList);

				BufferObj->Flags.Set(ml::DrMdoSeamReadBufferFlag_Reading);

				SeamFlags.Set(ml::DrMdoCtlSeamFlag_RenderReadInProgress);

				return;
			}

			FreeGeometryList(GeometryList);
		}

		ReadMemManager.FreeBufferObj(BufferObj);
	}

	SetReadError(ml::DrMdoSeamReadType_GeometryList, BinResource->DataSize);
}

void ml::DrMdoCtlSeamRead::RequestRead_MidResTexture(const ml::DrMdoSeamReadPending& InRead)
{
	const ml::bin::DrMdoSeamTextureResource* BinResource = mm::Mem::Offset<ml::bin::DrMdoSeamTextureResource>(BinSeamData, BinSeamData->TextureResourcesOffset, InRead.ResourceIndex);

	if (ml::DrMdoSeamReadBuffer* BufferObj = ReadMemManager.GetBufferObj(BinResource->MidResDataSize))
	{
		if (ml::DrMdoSeamTexture* Texture = AllocTexture())
		{
			uint32 ChannelIndex;

			if (ReadFileManager.Read(ChannelIndex, BinResource->MidResDataOffset, BinResource->MidResDataSize, BufferObj->Buffer, BufferObj->Size))
			{
				Texture->InitializeResource(BinResource, InRead.ResourceIndex, BufferObj);

				AddActiveRead(BufferObj, InRead, ChannelIndex, Texture);

				BufferObj->Flags.Set(ml::DrMdoSeamReadBufferFlag_Reading);

				SeamFlags.Set(ml::DrMdoCtlSeamFlag_RenderReadInProgress);

				return;
			}

			FreeTexture(Texture);
		}

		ReadMemManager.FreeBufferObj(BufferObj);
	}

	SetReadError(ml::DrMdoSeamReadType_MidResTexture, BinResource->MidResDataSize);
}

void ml::DrMdoCtlSeamRead::RequestRead_HighResTexture(const ml::DrMdoSeamReadPending& InRead)
{
	if (not TextureResourceTable[InRead.ResourceIndex])
	{
		return;
	}

	const ml::bin::DrMdoSeamTextureResource* BinResource = mm::Mem::Offset<ml::bin::DrMdoSeamTextureResource>(BinSeamData, BinSeamData->TextureResourcesOffset, InRead.ResourceIndex);

	if (ml::DrMdoSeamReadBuffer* BufferObj = ReadMemManager.GetBufferObj(BinResource->HighResDataSize))
	{
		uint32 ChannelIndex;

		if (ReadFileManager.Read(ChannelIndex, BinResource->HighResDataOffset, BinResource->HighResDataSize, BufferObj->Buffer, BufferObj->Size))
		{
			ml::DrMdoSeamTexture* Texture = &TexturesBuffer[TextureResourceTable[InRead.ResourceIndex] - 1];

			Texture->InitializeHighResResource(BufferObj);

			BufferObj->Flags.Set(ml::DrMdoSeamReadBufferFlag_Reading);

			AddActiveRead(BufferObj, InRead, ChannelIndex, Texture);

			return;
		}

		ReadMemManager.FreeBufferObj(BufferObj);
	}

	HighResTextureReadSkipRemaining = 60.0f;
	SetReadError(ml::DrMdoSeamReadType_HighResTexture, BinResource->HighResDataSize);
}

void ml::DrMdoCtlSeamRead::RequestRead_TextureList(const ml::DrMdoSeamReadPending& InRead)
{
	const ml::bin::DrMdoSeamResource* BinResource = mm::Mem::Offset<ml::bin::DrMdoSeamResource>(BinSeamData, BinSeamData->TextureListResourcesOffset, InRead.ResourceIndex);

	if (ml::DrMdoSeamReadBuffer* BufferObj = ReadMemManager.GetBufferObj(BinResource->DataSize))
	{
		if (ml::DrMdoSeamTextureList* TextureList = AllocTextureList())
		{
			uint32 ChannelIndex;

			if (ReadFileManager.Read(ChannelIndex, BinResource->DataOffset, BinResource->DataSize, BufferObj->Buffer, BufferObj->Size))
			{
				TextureList->InitializeResource(BinResource, InRead.ResourceIndex, BufferObj);

				AddActiveRead(BufferObj, InRead, ChannelIndex, TextureList);

				BufferObj->Flags.Set(ml::DrMdoSeamReadBufferFlag_Reading);

				SeamFlags.Set(ml::DrMdoCtlSeamFlag_RenderReadInProgress);

				return;
			}

			FreeTextureList(TextureList);
		}

		ReadMemManager.FreeBufferObj(BufferObj);
	}

	SetReadError(ml::DrMdoSeamReadType_TextureList, BinResource->DataSize);
}

void ml::DrMdoCtlSeamRead::RequestRead_InstInstanceList(const ml::DrMdoSeamReadPending& InRead)
{
	ml::DrMdoSeamInstChunk* InstChunk = mm::Cast<ml::DrMdoSeamInstChunk>(InRead.Owner);
	const ml::bin::DrMdoSeamResource* BinResource = mm::Mem::Offset<ml::bin::DrMdoSeamResource>(BinSeamData, BinSeamData->InstInstanceListResourcesOffset, InRead.ResourceIndex);

	if (ml::DrMdoSeamReadBuffer* BufferObj = ReadMemManager.GetBufferObj(BinResource->DataSize))
	{
		uint32 ChannelIndex;

		if (ReadFileManager.Read(ChannelIndex, BinResource->DataOffset, BinResource->DataSize, BufferObj->Buffer, BufferObj->Size))
		{
			InstChunk->SetReadingInstanceLists();

			AddActiveRead(BufferObj, InRead, ChannelIndex, InstChunk);

			BufferObj->Flags.Set(ml::DrMdoSeamReadBufferFlag_Reading);
			BufferObj->Flags.Set(ml::DrMdoSeamReadBufferFlag_Unreferenced);

			SeamFlags.Set(ml::DrMdoCtlSeamFlag_RenderReadInProgress);

			return;
		}

		ReadMemManager.FreeBufferObj(BufferObj);
	}

	SetReadError(ml::DrMdoSeamReadType_InstInstanceList, BinResource->DataSize);
}

void ml::DrMdoCtlSeamRead::RequestRead_MpfInstanceList(const ml::DrMdoSeamReadPending& InRead)
{
	ml::DrMdoSeamMpfChunk* MpfChunk = mm::Cast<ml::DrMdoSeamMpfChunk>(InRead.Owner);
	const ml::bin::DrMdoSeamResource* BinResource = mm::Mem::Offset<ml::bin::DrMdoSeamResource>(BinSeamData, BinSeamData->MpfInstanceListResourcesOffset, InRead.ResourceIndex);

	if (ml::DrMdoSeamReadBuffer* BufferObj = ReadMemManager.GetBufferObj(BinResource->DataSize))
	{
		uint32 ChannelIndex;

		if (ReadFileManager.Read(ChannelIndex, BinResource->DataOffset, BinResource->DataSize, BufferObj->Buffer, BufferObj->Size))
		{
			MpfChunk->SetReadingLists();

			AddActiveRead(BufferObj, InRead, ChannelIndex, MpfChunk);

			BufferObj->Flags.Set(ml::DrMdoSeamReadBufferFlag_Reading);
			BufferObj->Flags.Set(ml::DrMdoSeamReadBufferFlag_Unreferenced);

			SeamFlags.Set(ml::DrMdoCtlSeamFlag_RenderReadInProgress);

			return;
		}

		ReadMemManager.FreeBufferObj(BufferObj);
	}

	SetReadError(ml::DrMdoSeamReadType_MpfInstanceList, BinResource->DataSize);
}

void ml::DrMdoCtlSeamRead::RequestRead_MpfPoliList(const ml::DrMdoSeamReadPending& InRead)
{
	ml::DrMdoSeamMpfChunk* MpfChunk = mm::Cast<ml::DrMdoSeamMpfChunk>(InRead.Owner);
	const ml::bin::DrMdoSeamResource* BinResource = mm::Mem::Offset<ml::bin::DrMdoSeamResource>(BinSeamData, BinSeamData->MpfPoliListResourcesOffset, InRead.ResourceIndex);

	if (ml::DrMdoSeamReadBuffer* BufferObj = ReadMemManager.GetBufferObj(BinResource->DataSize))
	{
		uint32 ChannelIndex;

		if (ReadFileManager.Read(ChannelIndex, BinResource->DataOffset, BinResource->DataSize, BufferObj->Buffer, BufferObj->Size))
		{
			MpfChunk->SetReadingLists();

			AddActiveRead(BufferObj, InRead, ChannelIndex, MpfChunk);

			BufferObj->Flags.Set(ml::DrMdoSeamReadBufferFlag_Reading);
			BufferObj->Flags.Set(ml::DrMdoSeamReadBufferFlag_Unreferenced);

			SeamFlags.Set(ml::DrMdoCtlSeamFlag_RenderReadInProgress);

			return;
		}

		ReadMemManager.FreeBufferObj(BufferObj);
	}

	SetReadError(ml::DrMdoSeamReadType_MpfPoliList, BinResource->DataSize);
}

void ml::DrMdoCtlSeamRead::RequestRead_LightChunk(const ml::DrMdoSeamReadPending& InRead)
{
	const ml::bin::DrMdoSeamLightChunkResource* BinResource = mm::Mem::Offset<ml::bin::DrMdoSeamLightChunkResource>(BinSeamData, BinSeamData->LightChunkResourcesOffset, InRead.ResourceIndex);

	if (ml::DrMdoSeamReadBuffer* BufferObj = ReadMemManager.GetBufferObj(BinResource->DataSize))
	{
		if (ml::DrMdoSeamLightChunk* LightChunk = AllocLightChunk())
		{
			uint32 ChannelIndex;

			if (ReadFileManager.Read(ChannelIndex, BinResource->DataOffset, BinResource->DataSize, BufferObj->Buffer, BufferObj->Size))
			{
				LightChunk->InitializeResource(BinResource, InRead.ResourceIndex, BufferObj);

				AddActiveRead(BufferObj, InRead, ChannelIndex, LightChunk);

				BufferObj->Flags.Set(ml::DrMdoSeamReadBufferFlag_Reading);

				SeamFlags.Set(ml::DrMdoCtlSeamFlag_RenderReadInProgress);

				return;
			}

			FreeLightChunk(LightChunk);
		}

		ReadMemManager.FreeBufferObj(BufferObj);
	}

	SetReadError(ml::DrMdoSeamReadType_LightChunk, BinResource->DataSize);
}

void ml::DrMdoCtlSeamRead::WaitRead_BaseChunk(const ml::DrMdoSeamReadActive& InRead, bool bInCompleted)
{
	if (bInCompleted)
	{
		ml::DrMdoSeamBaseChunk* BaseChunk = mm::Cast<ml::DrMdoSeamBaseChunk>(InRead.Owner);

		InitializeBaseChunk(*BaseChunk);

		InRead.BufferObj->Flags.Clear(ml::DrMdoSeamReadBufferFlag_Reading);

		ReadFileManager.AcknowledgeReadCompleted(InRead.ChannelIndex);
	}
	else
	{
		SeamFlags.Set(ml::DrMdoCtlSeamFlag_RenderReadInProgress);

		if (DrawManager->GetSeamReadLevel() >= ml::DrMdoSeamReadLevel_Base)
		{
			SeamFlags.Set(ml::DrMdoCtlSeamFlag_ReadInProgress);
		}
	}
}

void ml::DrMdoCtlSeamRead::WaitRead_LowChunk(const ml::DrMdoSeamReadActive& InRead, bool bInCompleted)
{
	if (bInCompleted)
	{
		ml::DrMdoSeamLowChunk* LowChunk = mm::Cast<ml::DrMdoSeamLowChunk>(InRead.Owner);

		InitializeLowChunk(*LowChunk);

		InRead.BufferObj->Flags.Clear(ml::DrMdoSeamReadBufferFlag_Reading);

		ReadFileManager.AcknowledgeReadCompleted(InRead.ChannelIndex);
	}
	else
	{
		SeamFlags.Set(ml::DrMdoCtlSeamFlag_RenderReadInProgress);

		if (DrawManager->GetSeamReadLevel() >= ml::DrMdoSeamReadLevel_Base)
		{
			SeamFlags.Set(ml::DrMdoCtlSeamFlag_ReadInProgress);
		}
	}
}

void ml::DrMdoCtlSeamRead::WaitRead_InstChunk(const ml::DrMdoSeamReadActive& InRead, bool bInCompleted)
{
	if (bInCompleted)
	{
		ml::DrMdoSeamInstChunk* InstChunk = mm::Cast<ml::DrMdoSeamInstChunk>(InRead.Owner);

		InitializeInstChunk(*InstChunk);

		InRead.BufferObj->Flags.Clear(ml::DrMdoSeamReadBufferFlag_Reading);

		ReadFileManager.AcknowledgeReadCompleted(InRead.ChannelIndex);
	}
	else
	{
		SeamFlags.Set(ml::DrMdoCtlSeamFlag_RenderReadInProgress);

		if (DrawManager->GetSeamReadLevel() >= ml::DrMdoSeamReadLevel_Base)
		{
			SeamFlags.Set(ml::DrMdoCtlSeamFlag_ReadInProgress);
		}
	}
}

void ml::DrMdoCtlSeamRead::WaitRead_MpfChunk(const ml::DrMdoSeamReadActive& InRead, bool bInCompleted)
{
	if (bInCompleted)
	{
		ml::DrMdoSeamMpfChunk* MpfChunk = mm::Cast<ml::DrMdoSeamMpfChunk>(InRead.Owner);

		InitializeMpfChunk(*MpfChunk);

		InRead.BufferObj->Flags.Clear(ml::DrMdoSeamReadBufferFlag_Reading);

		ReadFileManager.AcknowledgeReadCompleted(InRead.ChannelIndex);
	}
	else
	{
		SeamFlags.Set(ml::DrMdoCtlSeamFlag_RenderReadInProgress);

		if (DrawManager->GetSeamReadLevel() >= ml::DrMdoSeamReadLevel_Base)
		{
			SeamFlags.Set(ml::DrMdoCtlSeamFlag_ReadInProgress);
		}
	}
}

void ml::DrMdoCtlSeamRead::WaitRead_EnvChunk(const ml::DrMdoSeamReadActive& InRead, bool bInCompleted)
{
	if (bInCompleted)
	{
		ml::DrMdoSeamEnvChunk* EnvChunk = mm::Cast<ml::DrMdoSeamEnvChunk>(InRead.Owner);

		InitializeEnvChunk(*EnvChunk);

		InRead.BufferObj->Flags.Clear(ml::DrMdoSeamReadBufferFlag_Reading);

		ReadFileManager.AcknowledgeReadCompleted(InRead.ChannelIndex);
	}
	else
	{
		SeamFlags.Set(ml::DrMdoCtlSeamFlag_RenderReadInProgress);

		if (DrawManager->GetSeamReadLevel() >= ml::DrMdoSeamReadLevel_Base)
		{
			SeamFlags.Set(ml::DrMdoCtlSeamFlag_ReadInProgress);
		}
	}
}

void ml::DrMdoCtlSeamRead::WaitRead_BaseGeometryList(const ml::DrMdoSeamReadActive& InRead, bool bInCompleted)
{
	ml::DrMdoSeamBaseChunk* BaseChunk = mm::Cast<ml::DrMdoSeamBaseChunk>(InRead.Owner);

	if (bInCompleted)
	{
		if (BaseChunk->EndReadGeometryList(ReadMemManager, InRead.ResourceIndex, InRead.BufferObj))
		{
			BaseShadowCacheTileBitmap = 0;

			InRead.BufferObj->Flags.Clear(ml::DrMdoSeamReadBufferFlag_Reading);
			InRead.BufferObj->Flags.Clear(ml::DrMdoSeamReadBufferFlag_Unreferenced);
		}
		else
		{
			ReadMemManager.FreeBufferObj(InRead.BufferObj);
		}

		ReadFileManager.AcknowledgeReadCompleted(InRead.ChannelIndex);
	}
	else
	{
		BaseChunk->SetReadingGeometryLists();

		SeamFlags.Set(ml::DrMdoCtlSeamFlag_RenderReadInProgress);

		if (DrawManager->GetSeamReadLevel() >= ml::DrMdoSeamReadLevel_Base)
		{
			SeamFlags.Set(ml::DrMdoCtlSeamFlag_ReadInProgress);
		}
	}
}

void ml::DrMdoCtlSeamRead::WaitRead_GeometryList(const ml::DrMdoSeamReadActive& InRead, bool bInCompleted)
{
	ml::DrMdoSeamGeometryList* GeometryList = mm::Cast<ml::DrMdoSeamGeometryList>(InRead.Owner);

	GeometryList->ResetReleaseElapsed();

	if (bInCompleted)
	{
		GeometryList->Initialize(ReadMemManager);

		GeometryListResourceTable[InRead.ResourceIndex] = GeometryList->GetIndex() + 1;

		InRead.BufferObj->Flags.Clear(ml::DrMdoSeamReadBufferFlag_Reading);

		ReadFileManager.AcknowledgeReadCompleted(InRead.ChannelIndex);
	}
	else
	{
		SeamFlags.Set(ml::DrMdoCtlSeamFlag_RenderReadInProgress);

		if (DrawManager->GetSeamReadLevel() >= ml::DrMdoSeamReadLevel_GeometryLists)
		{
			SeamFlags.Set(ml::DrMdoCtlSeamFlag_ReadInProgress);
		}
	}
}

void ml::DrMdoCtlSeamRead::WaitRead_MidResTexture(const ml::DrMdoSeamReadActive& InRead, bool bInCompleted)
{
	ml::DrMdoSeamTexture* Texture = mm::Cast<ml::DrMdoSeamTexture>(InRead.Owner);

	Texture->ResetMidResReleaseElapsed();

	if (bInCompleted)
	{
		Texture->Initialize(ReadMemManager);

		TextureResourceTable[InRead.ResourceIndex] = Texture->GetIndex() + 1;

		InRead.BufferObj->Flags.Clear(ml::DrMdoSeamReadBufferFlag_Reading);

		ReadFileManager.AcknowledgeReadCompleted(InRead.ChannelIndex);
	}
	else
	{
		SeamFlags.Set(ml::DrMdoCtlSeamFlag_RenderReadInProgress);

		if (DrawManager->GetSeamReadLevel() >= ml::DrMdoSeamReadLevel_MidResTextures)
		{
			SeamFlags.Set(ml::DrMdoCtlSeamFlag_ReadInProgress);
		}
	}
}

void ml::DrMdoCtlSeamRead::WaitRead_HighResTexture(const ml::DrMdoSeamReadActive& InRead, bool bInCompleted)
{
	ml::DrMdoSeamTexture* Texture = mm::Cast<ml::DrMdoSeamTexture>(InRead.Owner);

	Texture->ResetMidResReleaseElapsed();
	Texture->ResetHighResReleaseElapsed();

	if (bInCompleted)
	{
		Texture->InitializeHighRes(ReadMemManager);

		InRead.BufferObj->Flags.Clear(ml::DrMdoSeamReadBufferFlag_Reading);

		ReadFileManager.AcknowledgeReadCompleted(InRead.ChannelIndex);
	}
}

void ml::DrMdoCtlSeamRead::WaitRead_TextureList(const ml::DrMdoSeamReadActive& InRead, bool bInCompleted)
{
	ml::DrMdoSeamTextureList* TextureList = mm::Cast<ml::DrMdoSeamTextureList>(InRead.Owner);

	TextureList->ResetReleaseElapsed();

	if (bInCompleted)
	{
		TextureList->Initialize(ReadMemManager);

		TextureListResourceTable[InRead.ResourceIndex] = TextureList->GetIndex() + 1;

		InRead.BufferObj->Flags.Clear(ml::DrMdoSeamReadBufferFlag_Reading);

		ReadFileManager.AcknowledgeReadCompleted(InRead.ChannelIndex);
	}
	else
	{
		SeamFlags.Set(ml::DrMdoCtlSeamFlag_RenderReadInProgress);

		if (DrawManager->GetSeamReadLevel() >= ml::DrMdoSeamReadLevel_TextureLists)
		{
			SeamFlags.Set(ml::DrMdoCtlSeamFlag_ReadInProgress);
		}
	}
}

void ml::DrMdoCtlSeamRead::WaitRead_InstInstanceList(const ml::DrMdoSeamReadActive& InRead, bool bInCompleted)
{
	ml::DrMdoSeamInstChunk* InstChunk = mm::Cast<ml::DrMdoSeamInstChunk>(InRead.Owner);

	if (bInCompleted)
	{
		if (InstChunk->EndReadInstanceList(InRead.ResourceIndex, InRead.BufferObj, InstPartData))
		{
			InstShadowCacheTileBitmap = 0;

			InRead.BufferObj->Flags.Clear(ml::DrMdoSeamReadBufferFlag_Reading);
			InRead.BufferObj->Flags.Clear(ml::DrMdoSeamReadBufferFlag_Unreferenced);
		}
		else
		{
			ReadMemManager.FreeBufferObj(InRead.BufferObj);
		}

		ReadFileManager.AcknowledgeReadCompleted(InRead.ChannelIndex);
	}
	else
	{
		InstChunk->SetReadingInstanceLists();

		SeamFlags.Set(ml::DrMdoCtlSeamFlag_RenderReadInProgress);

		if (DrawManager->GetSeamReadLevel() >= ml::DrMdoSeamReadLevel_Base)
		{
			SeamFlags.Set(ml::DrMdoCtlSeamFlag_ReadInProgress);
		}
	}
}

void ml::DrMdoCtlSeamRead::WaitRead_MpfInstanceList(const ml::DrMdoSeamReadActive& InRead, bool bInCompleted)
{
	ml::DrMdoSeamMpfChunk* MpfChunk = mm::Cast<ml::DrMdoSeamMpfChunk>(InRead.Owner);

	if (bInCompleted)
	{
		if (MpfChunk->EndReadInstanceList(InRead.ResourceIndex, InRead.BufferObj))
		{
			InRead.BufferObj->Flags.Clear(ml::DrMdoSeamReadBufferFlag_Reading);
			InRead.BufferObj->Flags.Clear(ml::DrMdoSeamReadBufferFlag_Unreferenced);
		}
		else
		{
			ReadMemManager.FreeBufferObj(InRead.BufferObj);
		}

		ReadFileManager.AcknowledgeReadCompleted(InRead.ChannelIndex);
	}
	else
	{
		MpfChunk->SetReadingLists();

		SeamFlags.Set(ml::DrMdoCtlSeamFlag_RenderReadInProgress);

		if (DrawManager->GetSeamReadLevel() >= ml::DrMdoSeamReadLevel_Base)
		{
			SeamFlags.Set(ml::DrMdoCtlSeamFlag_ReadInProgress);
		}
	}
}

void ml::DrMdoCtlSeamRead::WaitRead_MpfPoliList(const ml::DrMdoSeamReadActive& InRead, bool bInCompleted)
{
	ml::DrMdoSeamMpfChunk* MpfChunk = mm::Cast<ml::DrMdoSeamMpfChunk>(InRead.Owner);

	if (bInCompleted)
	{
		if (MpfChunk->EndReadPoliList(InRead.ResourceIndex, InRead.BufferObj))
		{
			InRead.BufferObj->Flags.Clear(ml::DrMdoSeamReadBufferFlag_Reading);
			InRead.BufferObj->Flags.Clear(ml::DrMdoSeamReadBufferFlag_Unreferenced);
		}
		else
		{
			ReadMemManager.FreeBufferObj(InRead.BufferObj);
		}

		ReadFileManager.AcknowledgeReadCompleted(InRead.ChannelIndex);
	}
	else
	{
		MpfChunk->SetReadingLists();

		SeamFlags.Set(ml::DrMdoCtlSeamFlag_RenderReadInProgress);

		if (DrawManager->GetSeamReadLevel() >= ml::DrMdoSeamReadLevel_Base)
		{
			SeamFlags.Set(ml::DrMdoCtlSeamFlag_ReadInProgress);
		}
	}
}

void ml::DrMdoCtlSeamRead::WaitRead_LightChunk(const ml::DrMdoSeamReadActive& InRead, bool bInCompleted)
{
	if (bInCompleted)
	{
		ml::DrMdoSeamLightChunk* LightChunk = mm::Cast<ml::DrMdoSeamLightChunk>(InRead.Owner);

		InitializeLightChunk(*LightChunk);

		InRead.BufferObj->Flags.Clear(ml::DrMdoSeamReadBufferFlag_Reading);

		ReadFileManager.AcknowledgeReadCompleted(InRead.ChannelIndex);
	}
	else
	{
		SeamFlags.Set(ml::DrMdoCtlSeamFlag_RenderReadInProgress);

		if (DrawManager->GetSeamReadLevel() >= ml::DrMdoSeamReadLevel_Base)
		{
			SeamFlags.Set(ml::DrMdoCtlSeamFlag_ReadInProgress);
		}
	}
}

void ml::DrMdoCtlSeamRead::AddActiveRead(ml::DrMdoSeamReadBuffer* InReadBuffer, const ml::DrMdoSeamReadPending& InRead, uint32 InChannelIndex, void* InOwner)
{
	ml::DrMdoSeamReadActive& ActiveRead = ActiveReads.Add();

	ActiveRead.BufferObj = InReadBuffer;
	ActiveRead.ResourceType = InRead.ResourceType;
	ActiveRead.ResourceIndex = InRead.ResourceIndex;
	ActiveRead.ChannelIndex = InChannelIndex;
	ActiveRead.Owner = InOwner;

	if (ActiveReads.IsFull())
	{
		SeamFlags.Set(ml::DrMdoCtlSeamFlag_ReadQueueFull);
	}
}

void ml::DrMdoCtlSeamRead::SetReadError(ml::DrMdoSeamReadType InType, uint32 InSize)
{
	ReadErrorTypes[ReadErrorIndex] = InType;
	ReadErrorSizes[ReadErrorIndex] = InSize;
	ReadErrorIndex = (ReadErrorIndex + 1) % READ_ERROR_MAX;
	SeamFlags.Set(ml::DrMdoCtlSeamFlag_ReadError);
}
