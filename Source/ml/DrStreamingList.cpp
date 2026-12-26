#include "DrStreamingList.h"

#include "DeviceFile.h"
#include "DrManager.h"
#include "DrStreamingBinary.h"
#include "DrStreamingManager.h"

#include "grlib/Texture.h"

#include "mm/PackedBufferBuilder.h"

ml::DrStreamingList::DrStreamingList(const char* InDataFilePath, uint32 InPathHash)
{
	DataFilePath = InDataFilePath;
	PathHash = InPathHash;

	Initialize(nullptr, false);
}

ml::DrStreamingList::DrStreamingList(const char* InDataFilePath, uint32 InPathHash, const ml::bin::DrStreamingData* InBinStreamingData)
{
	DataFilePath = InDataFilePath;
	PathHash = InPathHash;

	Initialize(InBinStreamingData, false);
}

ml::DrStreamingList::~DrStreamingList()
{
	Finalize();
}

void ml::DrStreamingList::IDeviceFileEvent_OnFileEvent(const ml::DeviceFileEventInfo& InInfo)
{
	if (InInfo.Result == ml::DeviceFileResult_ReadSuccess)
	{
		if (ActiveFileReadHandle == InInfo.FileHandle)
		{
			Flags.Clear(ml::DrStreamingListFlag_FileReadPending);
			ActiveFileReadHandle = nullptr;
		}
	}
	else
	{
		Flags.Clear(ml::DrStreamingListFlag_FileReadPending);
		Flags.Set(ml::DrStreamingListFlag_FileReadError);
		ActiveFileReadHandle = nullptr;
	}
}

void ml::DrStreamingList::Initialize(const ml::bin::DrStreamingData* InBinStreamingData, bool bInCompleteRead)
{
	ReleaseElapsed[ml::DrStreamingListUseMode_HighRes] = mm::Math::Min(ReleaseElapsed[ml::DrStreamingListUseMode_HighRes], HIGH_RES_RELEASE_THRESHOLD - 1.0f);
	ReleaseElapsed[ml::DrStreamingListUseMode_MidRes] = mm::Math::Min(ReleaseElapsed[ml::DrStreamingListUseMode_MidRes], MID_RES_RELEASE_THRESHOLD - 1.0f);
	ReleaseElapsed[ml::DrStreamingListUseMode_LowRes] = mm::Math::Min(ReleaseElapsed[ml::DrStreamingListUseMode_LowRes], LOW_RES_RELEASE_THRESHOLD - 1.0f);

	ResourceCount = 0;
	EtcResourceCount = 0;
	TextureCount = 0;
	ErrorSize = 0;
	WaitElapsed = 0.0f;

	if (not InBinStreamingData)
	{
		Flags.Set(ml::DrStreamingListFlag_DataReadPending);
		UpdateCallback = &ml::DrStreamingList::AsyncUpdate_HeaderReadCheck;
		DataReadCompleteCallback = &ml::DrStreamingList::AsyncUpdate_HeaderReadCheck;

		return;
	}

	MM_ASSERT(InBinStreamingData->Version == ml::bin::STM_VERSION_NEW);

	EtcResourceCount = 0;
	Flags.Set(ml::DrStreamingListFlag_ResourceEtc);

	if (InBinStreamingData->Flags & ml::bin::DrStreamingDataFlag_GeometryResource)
	{
		Flags.Set(ml::DrStreamingListFlag_ResourceGeometry);
		EtcResourceCount++;
	}

	if (InBinStreamingData->Flags & ml::bin::DrStreamingDataFlag_ShaderResource)
	{
		Flags.Set(ml::DrStreamingListFlag_ResourceShader);
		EtcResourceCount++;
	}

	if (InBinStreamingData->Flags & ml::bin::DrStreamingDataFlag_LowTextureResource)
	{
		Flags.Set(ml::DrStreamingListFlag_ResourceTextureList);
		EtcResourceCount++;
	}

	if (InBinStreamingData->Flags & ml::bin::DrStreamingDataFlag_TextureResources)
	{
		Flags.Set(ml::DrStreamingListFlag_ResourceMidResTextures);
	}

	ResourceCount = InBinStreamingData->ResourceCount;
	TextureCount = InBinStreamingData->TextureResourceCount;
	EtcBlockIndex = InBinStreamingData->MiscBlockIndex;
	MidResTextureBlockIndex = InBinStreamingData->MidTextureBlockIndex;
	GeometryResourceIndex = InBinStreamingData->GeometryResourceIndex;
	ShadersResourceIndex = InBinStreamingData->ShaderResourceIndex;
	LowResTexturesResourceIndex = InBinStreamingData->LowTextureResourceIndex;
	FirstTextureResourceIndex = InBinStreamingData->FirstTextureResourceIndex;

	if (InBinStreamingData->TextureResourceCount > 0)
	{
		LastTextureResourceIndex = InBinStreamingData->FirstTextureResourceIndex + InBinStreamingData->TextureResourceCount - 1;
	}
	else
	{
		LastTextureResourceIndex = 0;
	}

	mm::Free(ml::DrManager::Get().GetStreamMem(), WorkBuffer);

	mm::PackedBufferBuilder WorkBuilder;

	WorkBuilder.Reserve<ml::DrStreamingListResource>(ResourceCount);
	WorkBuilder.Reserve<ml::DrStreamingBlock>(InBinStreamingData->BlockCount);
	WorkBuilder.Reserve<ml::DrStreamingResource>(ResourceCount);
	WorkBuilder.Reserve<ml::DrStreamingBuffer*>(ResourceCount);
	WorkBuilder.Reserve<grlib::Texture>(TextureCount);

	WorkBuffer = WorkBuilder.Allocate(MM_TAG_ALLOC(ml::DrManager::Get().GetStreamMem()));

	Resources = WorkBuilder.AddMany<ml::DrStreamingListResource>(ResourceCount);
	BlockInfos = WorkBuilder.AddManyUninitialized<ml::DrStreamingBlock>(InBinStreamingData->BlockCount);
	ResourceInfos = WorkBuilder.AddManyUninitialized<ml::DrStreamingResource>(ResourceCount);
	HighResTexturesBufferObjs = WorkBuilder.AddMany<ml::DrStreamingBuffer*>(ResourceCount);
	Textures = WorkBuilder.AddMany<grlib::Texture>(TextureCount);

	const ml::bin::DrStreamingResource* BinResources = mm::Mem::Offset<ml::bin::DrStreamingResource>(InBinStreamingData, InBinStreamingData->ResourcesOffset);

	for (uint32 i = 0; i < ResourceCount; ++i)
	{
		ResourceInfos[i].Type = BinResources[i].Type;
		ResourceInfos[i].HighResTextureBlockIndexPlusOne = BinResources[i].HighResTextureBlockIndex;
		ResourceInfos[i].Offset = BinResources[i].Offset;
		ResourceInfos[i].Size = BinResources[i].Size;

		if (ResourceInfos[i].HighResTextureBlockIndexPlusOne)
		{
			Flags.Set(ml::DrStreamingListFlag_ResourceHighResTextures);
		}
	}

	const ml::bin::DrStreamingBlock* BinBlocks = mm::Mem::Offset<ml::bin::DrStreamingBlock>(InBinStreamingData, InBinStreamingData->BlocksOffset);

	for (uint32 i = 0; i < InBinStreamingData->BlockCount; ++i)
	{
		BlockInfos[i].Offset = BinBlocks[i].Offset;
		BlockInfos[i].Size = BinBlocks[i].UncompressedSize;
	}

	if (bInCompleteRead)
	{
		DataReadCompleteCallback = &ml::DrStreamingList::AsyncUpdate_EtcReadCheck;
	}
	else
	{
		UpdateCallback = &ml::DrStreamingList::AsyncUpdate_EtcReadCheck;
		Flags.Set(ml::DrStreamingListFlag_DataReadComplete);
	}
}

void ml::DrStreamingList::Finalize()
{
	if (ActiveFileReadHandle)
	{
		ml::DeviceFile::CancelAsync(ActiveFileReadHandle);

		ActiveFileReadHandle = nullptr;
	}

	ml::DrStreamingManager& Manager = ml::DrStreamingManager::Get();

	if (DataBufferObj)
	{
		Manager.FreeBufferObj(DataBufferObj);

		DataBufferObj = nullptr;
	}

	if (ActiveBufferObj)
	{
		Manager.FreeBufferObj(ActiveBufferObj);

		ActiveBufferObj = nullptr;
	}

	if (EtcBufferObj)
	{
		Manager.FreeBufferObj(EtcBufferObj);

		EtcBufferObj = nullptr;
	}

	if (MidResTexturesBufferObj)
	{
		Manager.FreeBufferObj(MidResTexturesBufferObj);

		MidResTexturesBufferObj = nullptr;
	}

	if (TextureCount)
	{
		for (uint32 i = FirstTextureResourceIndex; i <= LastTextureResourceIndex; ++i)
		{
			if (HighResTexturesBufferObjs[i])
			{
				Manager.FreeBufferObj(HighResTexturesBufferObjs[i]);

				HighResTexturesBufferObjs[i] = nullptr;
			}
		}
	}

	for (uint32 i = 0; i < TextureCount; ++i)
	{
		Textures[i].Finalize();
	}

	mm::SafeFree(ml::DrManager::Get().GetStreamMem(), WorkBuffer);
}

void ml::DrStreamingList::SetData(const ml::bin::DrStreamingData* InBinStreamingData)
{
	if (Flags.Test(ml::DrStreamingListFlag_DataReadPending))
	{
		Initialize(InBinStreamingData, true);

		Flags.Clear(ml::DrStreamingListFlag_DataReadPending);
		Flags.Clear(ml::DrStreamingListFlag_DataReadPendingComplete);
	}
}

void ml::DrStreamingList::SetUseMode(ml::DrStreamingListUseMode InUseMode)
{
	if (InUseMode >= PendingUseMode_Dbl[ml::DrDblNext])
	{
		PendingUseMode_Dbl[ml::DrDblNext] = InUseMode;
		Flags.Set(ml::DrStreamingListFlag_PendingUseModeEven + ml::DrDblNext);
	}
}

void ml::DrStreamingList::AddRef()
{
	RefCount++;
}

void ml::DrStreamingList::Release()
{
	ml::DrStreamingManager& Manager = ml::DrStreamingManager::Get();

	MM_SCOPED_LOCK(Manager.GetListLock());

	RefCount = mm::Math::Max(RefCount - 1, 0);
}

void ml::DrStreamingList::Update()
{
	if (Flags.Test(ml::DrStreamingListFlag_PendingUseModeEven + ml::DrDblNow))
	{
		UseMode = PendingUseMode_Dbl[ml::DrDblNow];
		PendingUseMode_Dbl[ml::DrDblNow] = ml::DrStreamingListUseMode_LowRes;
		Flags.Clear(ml::DrStreamingListFlag_PendingUseModeEven + ml::DrDblNow);
	}

	for (int32 i = 0; i < ml::DrStreamingListUseMode_COUNT; ++i)
	{
		if (IsUseModeReady(ml::DrStreamingListUseMode(i)))
		{
			ReleaseElapsed[i] = 0.0f;
		}
	}

	if (not RefCount)
	{
		UseMode = ml::DrStreamingListUseMode_LowRes;
	}

	while (true)
	{
		bool bContinue = UpdateCallback(this);

		if (not bContinue)
		{
			break;
		}
	}
}

void ml::DrStreamingList::AfterUpdate()
{
	ml::DrStreamingManager& Manager = ml::DrStreamingManager::Get();
	float DeltaFrame = mm::Math::Min(ml::DrManager::Get().GetSpeed(), 1.0f);

	for (int32 i = 0; i < ml::DrStreamingListUseMode_COUNT; ++i)
	{
		if (not IsUseModeReady(ml::DrStreamingListUseMode(i)))
		{
			ReleaseElapsed[i] += DeltaFrame;
		}
	}

	if (not RefCount)
	{
		if (Manager.IsForceEvict())
		{
			ReleaseElapsed[ml::DrStreamingListUseMode_HighRes] = mm::Math::Max(ReleaseElapsed[ml::DrStreamingListUseMode_HighRes], HIGH_RES_RELEASE_THRESHOLD);
		}

		if (Manager.IsForceEvict() or not Flags.Test(ml::DrStreamingListFlag_TexturesRead))
		{
			ReleaseElapsed[ml::DrStreamingListUseMode_MidRes] = mm::Math::Max(ReleaseElapsed[ml::DrStreamingListUseMode_MidRes], MID_RES_RELEASE_THRESHOLD);
		}

		if (Manager.IsForceEvict() or not Flags.Test(ml::DrStreamingListFlag_EtcRead))
		{
			ReleaseElapsed[ml::DrStreamingListUseMode_LowRes] = mm::Math::Max(ReleaseElapsed[ml::DrStreamingListUseMode_LowRes], LOW_RES_RELEASE_THRESHOLD);
		}
	}

	if (Manager.IsUnfulfilled())
	{
		ReleaseElapsed[ml::DrStreamingListUseMode_HighRes] = HIGH_RES_RELEASE_THRESHOLD;

		if (not RefCount)
		{
			ReleaseElapsed[ml::DrStreamingListUseMode_MidRes] = mm::Math::Max(ReleaseElapsed[ml::DrStreamingListUseMode_MidRes], 1080.0f);
		}
	}

	if (not RefCount and Manager.IsFastEvict())
	{
		ReleaseElapsed[ml::DrStreamingListUseMode_MidRes] = mm::Math::Max(ReleaseElapsed[ml::DrStreamingListUseMode_MidRes], 360.0f);
		ReleaseElapsed[ml::DrStreamingListUseMode_LowRes] = mm::Math::Max(ReleaseElapsed[ml::DrStreamingListUseMode_LowRes], 1440.0f);
	}

	if (RefCount and Manager.IsPauseEvict())
	{
		ReleaseElapsed[ml::DrStreamingListUseMode_HighRes] = mm::Math::Min(ReleaseElapsed[ml::DrStreamingListUseMode_HighRes], HIGH_RES_RELEASE_THRESHOLD - 1.0f);
		ReleaseElapsed[ml::DrStreamingListUseMode_MidRes] = mm::Math::Min(ReleaseElapsed[ml::DrStreamingListUseMode_MidRes], MID_RES_RELEASE_THRESHOLD - 1.0f);
		ReleaseElapsed[ml::DrStreamingListUseMode_LowRes] = mm::Math::Min(ReleaseElapsed[ml::DrStreamingListUseMode_LowRes], LOW_RES_RELEASE_THRESHOLD - 1.0f);
	}
	else
	{
		ReleaseElapsed[ml::DrStreamingListUseMode_HighRes] = mm::Math::Min(ReleaseElapsed[ml::DrStreamingListUseMode_HighRes], HIGH_RES_RELEASE_THRESHOLD);
		ReleaseElapsed[ml::DrStreamingListUseMode_MidRes] = mm::Math::Min(ReleaseElapsed[ml::DrStreamingListUseMode_MidRes], MID_RES_RELEASE_THRESHOLD);
		ReleaseElapsed[ml::DrStreamingListUseMode_LowRes] = mm::Math::Min(ReleaseElapsed[ml::DrStreamingListUseMode_LowRes], LOW_RES_RELEASE_THRESHOLD);
	}

	Flags.Clear(ml::DrStreamingListFlag_EtcReadyEven + ml::DrDblNow);
	Flags.Clear(ml::DrStreamingListFlag_TexturesReadyEven + ml::DrDblNow);

	if (TextureCount)
	{
		for (uint32 i = FirstTextureResourceIndex; i <= LastTextureResourceIndex; ++i)
		{
			ml::DrStreamingListResource& Resource = Resources[i];

			Resource.Flags.Clear(ml::DrStreamingListResourceFlag_HighResReadyEven + ml::DrDblNow);
		}
	}

	if (Flags.Test(ml::DrStreamingListFlag_PendingReleaseEven + ml::DrDblNow))
	{
		Flags.Set(ml::DrStreamingListFlag_Release);

		if (EtcBufferObj)
		{
			Manager.FreeBufferObj(EtcBufferObj);

			EtcBufferObj = nullptr;
		}

		if (MidResTexturesBufferObj)
		{
			Manager.FreeBufferObj(MidResTexturesBufferObj);

			MidResTexturesBufferObj = nullptr;
		}

		for (uint32 i = 0; i < ResourceCount; ++i)
		{
			if (HighResTexturesBufferObjs[i])
			{
				Manager.FreeBufferObj(HighResTexturesBufferObjs[i]);

				HighResTexturesBufferObjs[i] = nullptr;
			}
		}
	}

	if (not Flags.Test(ml::DrStreamingListFlag_DataReadComplete))
	{
		return;
	}

	if (Flags.Test(ml::DrStreamingListFlag_Release))
	{
		return;
	}

	if (Flags.Test(ml::DrStreamingListFlag_TexturesCreated))
	{
		if (MidResTexturesBufferObj)
		{
			Manager.FreeBufferObj(MidResTexturesBufferObj);

			MidResTexturesBufferObj = nullptr;
		}
	}

	if (TextureCount)
	{
		for (uint32 i = FirstTextureResourceIndex; i <= LastTextureResourceIndex; ++i)
		{
			ml::DrStreamingListResource& Resource = Resources[i];

			if (Resource.Flags.Test(ml::DrStreamingListResourceFlag_HighResEnabled))
			{
				if (HighResTexturesBufferObjs[i])
				{
					Manager.FreeBufferObj(HighResTexturesBufferObjs[i]);

					HighResTexturesBufferObjs[i] = nullptr;
				}
			}
		}
	}

	if (Flags.Test(ml::DrStreamingListFlag_EtcRead))
	{
		Flags.Set(ml::DrStreamingListFlag_EtcReadyEven + ml::DrDblNow);
	}

	if (Flags.Test(ml::DrStreamingListFlag_TexturesRead))
	{
		Flags.Set(ml::DrStreamingListFlag_TexturesReadyEven + ml::DrDblNow);
	}

	if (TextureCount)
	{
		for (uint32 i = FirstTextureResourceIndex; i <= LastTextureResourceIndex; ++i)
		{
			ml::DrStreamingListResource& Resource = Resources[i];

			if (Resource.Flags.Test(ml::DrStreamingListResourceFlag_HighResRead))
			{
				Resource.Flags.Set(ml::DrStreamingListResourceFlag_HighResReadyEven + ml::DrDblNow);
			}
		}
	}
}

void ml::DrStreamingList::UpdateDataRead()
{
	if (Flags.TestAny(ml::DrStreamingListFlag_PendingReleaseEven, ml::DrStreamingListFlag_PendingReleaseOdd, ml::DrStreamingListFlag_Release))
	{
		return;
	}

	if (not RefCount)
	{
		Flags.Set(ml::DrStreamingListFlag_PendingReleaseEven + ml::DrDblNow);

		return;
	}

	if (not Flags.Test(ml::DrStreamingListFlag_DataReadPending))
	{
		return;
	}

	if (not Flags.Test(ml::DrStreamingListFlag_DataReadPendingComplete))
	{
		return;
	}

	SetData(mm::Cast<ml::bin::DrStreamingData>(DataBufferObj->Buffer));
}

void ml::DrStreamingList::UpdateTextures()
{
	if (Flags.Test(ml::DrStreamingListFlag_TexturesReadyEven + ml::DrDblNext))
	{
		if (not Flags.Test(ml::DrStreamingListFlag_TexturesCreated))
		{
			Flags.Set(ml::DrStreamingListFlag_TexturesCreated);

			for (uint32 i = FirstTextureResourceIndex; i <= LastTextureResourceIndex; ++i)
			{
				ml::DrStreamingListResource& Resource = Resources[i];
				uint32 TextureIndex = i - FirstTextureResourceIndex;
				grlib::TextureUsageFlags UsageFlags = grlib::TextureUsageFlag_Texture;

				if (ResourceInfos[i].HighResTextureBlockIndexPlusOne != 0)
				{
					UsageFlags |= grlib::TextureUsageFlag_Mix;
				}

				Textures[TextureIndex].Initialize(Resource.Buffer, Resource.Size, UsageFlags);

				Resource.Buffer = nullptr;
				Resource.Size = 0;
			}
		}

		for (uint32 i = FirstTextureResourceIndex; i <= LastTextureResourceIndex; ++i)
		{
			ml::DrStreamingListResource& Resource = Resources[i];
			uint32 TextureIndex = i - FirstTextureResourceIndex;
			grlib::Texture* Texture = &Textures[TextureIndex];

			if (Resource.Flags.Test(ml::DrStreamingListResourceFlag_HighResReadyEven + ml::DrDblNext))
			{
				if (not Resource.Flags.Test(ml::DrStreamingListResourceFlag_HighResEnabled))
				{
					Resource.Flags.Set(ml::DrStreamingListResourceFlag_HighResEnabled);

					if (Resource.Flags.Test(ml::DrStreamingListResourceFlag_HighResPermanent))
					{
						Texture->SetMixEnabled(true);
					}
					else
					{
						Texture->SetMixData(Resource.Buffer, Resource.Size);

						if (Texture->GetMixMode() == grlib::TextureMixMode_Permanent)
						{
							Resources[i].Flags.Set(ml::DrStreamingListResourceFlag_HighResPermanent);
						}

						Resource.Buffer = nullptr;
						Resource.Size = 0;
					}
				}
			}
			else
			{
				if (Resource.Flags.Test(ml::DrStreamingListResourceFlag_HighResEnabled))
				{
					Resource.Flags.Clear(ml::DrStreamingListResourceFlag_HighResEnabled);

					Texture->SetMixEnabled(false);
				}
			}
		}
	}
	else
	{
		if (Flags.Test(ml::DrStreamingListFlag_TexturesCreated))
		{
			Flags.Clear(ml::DrStreamingListFlag_TexturesCreated);

			for (uint32 i = FirstTextureResourceIndex; i <= LastTextureResourceIndex; ++i)
			{
				ml::DrStreamingListResource& Resource = Resources[i];
				uint32 TextureIndex = i - FirstTextureResourceIndex;

				Resource.Flags.Clear(ml::DrStreamingListResourceFlag_HighResEnabled);
				Resource.Flags.Clear(ml::DrStreamingListResourceFlag_HighResPermanent);

				Textures[TextureIndex].Finalize();
			}
		}
	}
}

bool ml::DrStreamingList::IsMatch(const char* InDataFilePath, uint32 InPathHash)
{
	if (PathHash != InPathHash)
	{
		return false;
	}

	return mm::String::Equals(DataFilePath, InDataFilePath);
}

bool ml::DrStreamingList::IsRelease() const
{
	return Flags.Test(ml::DrStreamingListFlag_Release);
}

bool ml::DrStreamingList::IsPendingRelease() const
{
	return Flags.TestAny(ml::DrStreamingListFlag_PendingReleaseEven, ml::DrStreamingListFlag_PendingReleaseOdd);
}

bool ml::DrStreamingList::IsUseModeReady(ml::DrStreamingListUseMode InUseMode)
{
	if (not RefCount)
	{
		return false;
	}

	if (UseMode < InUseMode)
	{
		return false;
	}

	if (InUseMode == ml::DrStreamingListUseMode_HighRes and ml::DrStreamingManager::Get().IsUnfulfilled())
	{
		return false;
	}

	return true;
}

bool ml::DrStreamingList::RequiresTextureUpdate() const
{
	if (Flags.Test(ml::DrStreamingListFlag_Release))
	{
		return false;
	}

	if (Flags.Test(ml::DrStreamingListFlag_TexturesReadyEven + ml::DrDblNow))
	{
		if (not Flags.Test(ml::DrStreamingListFlag_TexturesCreated))
		{
			return true;
		}

		for (uint32 i = FirstTextureResourceIndex; i <= LastTextureResourceIndex; ++i)
		{
			ml::DrStreamingListResource& Resource = Resources[i];

			if (Resource.Flags.Test(ml::DrStreamingListResourceFlag_HighResReadyEven + ml::DrDblNow))
			{
				if (not Resource.Flags.Test(ml::DrStreamingListResourceFlag_HighResEnabled))
				{
					return true;
				}
			}
			else
			{
				if (Resource.Flags.Test(ml::DrStreamingListResourceFlag_HighResEnabled))
				{
					return true;
				}
			}
		}
	}
	else
	{
		if (Flags.Test(ml::DrStreamingListFlag_TexturesCreated))
		{
			return true;
		}
	}

	return false;
}

bool ml::DrStreamingList::HasEtcResources() const
{
	return Flags.Test(ml::DrStreamingListFlag_ResourceEtc);
}

bool ml::DrStreamingList::HasGeometryResource() const
{
	return Flags.Test(ml::DrStreamingListFlag_ResourceGeometry);
}

bool ml::DrStreamingList::HasShadersResource() const
{
	return Flags.Test(ml::DrStreamingListFlag_ResourceShader);
}

bool ml::DrStreamingList::HasLowResTexturesResource() const
{
	return Flags.Test(ml::DrStreamingListFlag_ResourceTextureList);
}

bool ml::DrStreamingList::AreEtcResourcesReady() const
{
	return Flags.Test(ml::DrStreamingListFlag_EtcReadyEven + ml::DrDblNext);
}

bool ml::DrStreamingList::AreTexturesReady() const
{
	return Flags.Test(ml::DrStreamingListFlag_TexturesReadyEven + ml::DrDblNext);
}

const ml::DrStreamingListResource& ml::DrStreamingList::GetGeometryResource() const
{
	return Resources[GeometryResourceIndex];
}

const ml::DrStreamingListResource& ml::DrStreamingList::GetShadersResource() const
{
	return Resources[ShadersResourceIndex];
}

const ml::DrStreamingListResource& ml::DrStreamingList::GetLowResTexturesResource() const
{
	return Resources[LowResTexturesResourceIndex];
}

uint32 ml::DrStreamingList::GetTextureCount() const
{
	return TextureCount;
}

grlib::Texture* ml::DrStreamingList::GetTexture(uint32 InIndex) const
{
	MM_ASSERT(InIndex < TextureCount);

	return &Textures[InIndex];
}

void ml::DrStreamingList::CompleteDataRead()
{
	if (DataBufferObj)
	{
		ml::DrStreamingManager::Get().FreeBufferObj(DataBufferObj);

		DataBufferObj = nullptr;
	}

	UpdateCallback = DataReadCompleteCallback;
	Flags.Set(ml::DrStreamingListFlag_DataReadComplete);
}

bool ml::DrStreamingList::AsyncUpdate_HeaderReadCheck()
{
	ml::DrStreamingManager& Manager = ml::DrStreamingManager::Get();

	if (IsUseModeReady(ml::DrStreamingListUseMode_LowRes))
	{
		if (Flags.Test(ml::DrStreamingListFlag_DataReadPending))
		{
			if (not Manager.SetUseModeMin(ml::DrStreamingListUseMode_LowRes))
			{
				ml::DrManager::Get().SetStreamingRead();

				return false;
			}

			if (Manager.IsReadStop())
			{
				return false;
			}

			DataBufferObj = Manager.GetBufferObj(sizeof(ml::bin::DrStreamingFile));

			if (not DataBufferObj)
			{
				Manager.AddUnfulfilledSize(sizeof(ml::bin::DrStreamingFile));

				return false;
			}

			ml::DeviceFileReadParams ReadParams;

			ReadParams.ReadOffset = 0;
			ReadParams.ReadSize = sizeof(ml::bin::DrStreamingFile);
			ReadParams.Buffer = DataBufferObj->Buffer;
			ReadParams.BufferSize = DataBufferObj->Size;

			ActiveFileReadHandle = ml::DeviceFile::ReadAsync(DataFilePath, ReadParams, this);
			Flags.Set(ml::DrStreamingListFlag_FileReadPending);
			UpdateCallback = &ml::DrStreamingList::AsyncUpdate_HeaderReadWait;

			ml::DrManager::Get().SetStreamingRead();

			return false;
		}
		else
		{
			CompleteDataRead();

			return true;
		}
	}

	return false;
}

bool ml::DrStreamingList::AsyncUpdate_HeaderReadWait()
{
	ml::DrStreamingManager& Manager = ml::DrStreamingManager::Get();

	Manager.SetUseModeMin(ml::DrStreamingListUseMode_LowRes);

	if (Flags.Test(ml::DrStreamingListFlag_FileReadPending))
	{
		ml::DrManager::Get().SetStreamingRead();

		return false;
	}

	if (not Flags.Test(ml::DrStreamingListFlag_DataReadPending))
	{
		CompleteDataRead();

		return true;
	}

	if (Flags.Test(ml::DrStreamingListFlag_FileReadError))
	{
		Flags.Clear(ml::DrStreamingListFlag_FileReadError);

		if (DataBufferObj)
		{
			Manager.FreeBufferObj(DataBufferObj);

			DataBufferObj = nullptr;
		}

		UpdateCallback = &ml::DrStreamingList::AsyncUpdate_DataReadError;

		return true;
	}

	const ml::bin::DrStreamingFile* BinStreamingFile = mm::Cast<ml::bin::DrStreamingFile>(DataBufferObj->Buffer);

	if (BinStreamingFile->Magic != ml::bin::STM_FILE_MAGIC or BinStreamingFile->Version != ml::bin::STM_FILE_VERSION)
	{
		Flags.Clear(ml::DrStreamingListFlag_FileReadError);

		if (DataBufferObj)
		{
			Manager.FreeBufferObj(DataBufferObj);

			DataBufferObj = nullptr;
		}

		UpdateCallback = &ml::DrStreamingList::AsyncUpdate_DataReadError;

		return true;
	}

	uint32 DataSize = BinStreamingFile->DataSize;
	uint32 DataOffset = BinStreamingFile->DataOffset;

	if (DataBufferObj)
	{
		Manager.FreeBufferObj(DataBufferObj);

		DataBufferObj = nullptr;
	}

	DataBufferObj = Manager.GetBufferObj(DataSize);

	if (not DataBufferObj)
	{
		Manager.AddUnfulfilledSize(DataSize);

		return false;
	}

	ml::DeviceFileReadParams ReadParams;

	ReadParams.ReadOffset = DataOffset;
	ReadParams.ReadSize = DataSize;
	ReadParams.Buffer = DataBufferObj->Buffer;
	ReadParams.BufferSize = DataBufferObj->Size;

	ActiveFileReadHandle = ml::DeviceFile::ReadAsync(DataFilePath, ReadParams, this);
	Flags.Set(ml::DrStreamingListFlag_FileReadPending);
	UpdateCallback = &ml::DrStreamingList::AsyncUpdate_DataReadWait;

	ml::DrManager::Get().SetStreamingRead();

	return false;
}

bool ml::DrStreamingList::AsyncUpdate_DataReadWait()
{
	ml::DrStreamingManager& Manager = ml::DrStreamingManager::Get();

	Manager.SetUseModeMin(ml::DrStreamingListUseMode_LowRes);

	if (Flags.Test(ml::DrStreamingListFlag_FileReadPending))
	{
		ml::DrManager::Get().SetStreamingRead();

		return false;
	}

	if (not Flags.Test(ml::DrStreamingListFlag_DataReadPending))
	{
		CompleteDataRead();

		return true;
	}

	if (Flags.Test(ml::DrStreamingListFlag_FileReadError))
	{
		Flags.Clear(ml::DrStreamingListFlag_FileReadError);

		if (DataBufferObj)
		{
			Manager.FreeBufferObj(DataBufferObj);

			DataBufferObj = nullptr;
		}

		UpdateCallback = &ml::DrStreamingList::AsyncUpdate_DataReadError;

		return true;
	}

	Flags.Set(ml::DrStreamingListFlag_DataReadPendingComplete);
	UpdateCallback = &ml::DrStreamingList::AsyncUpdate_DataReadCompleteWait;

	ml::DrManager::Get().SetStreamingRead();

	return false;
}

bool ml::DrStreamingList::AsyncUpdate_DataReadCompleteWait()
{
	if (not Flags.Test(ml::DrStreamingListFlag_DataReadPending))
	{
		CompleteDataRead();
	}

	return false;
}

bool ml::DrStreamingList::AsyncUpdate_DataReadError()
{
	Flags.Set(ml::DrStreamingListFlag_DataReadFailed);

	if (not Flags.Test(ml::DrStreamingListFlag_DataReadPending))
	{
		CompleteDataRead();
	}

	return false;
}

bool ml::DrStreamingList::AsyncUpdate_EtcReadCheck()
{
	ml::DrStreamingManager& Manager = ml::DrStreamingManager::Get();

	if (IsUseModeReady(ml::DrStreamingListUseMode_LowRes))
	{
		if (Flags.Test(ml::DrStreamingListFlag_ResourceEtc) and not Flags.Test(ml::DrStreamingListFlag_EtcRead))
		{
			if (not Manager.SetUseModeMin(ml::DrStreamingListUseMode_LowRes))
			{
				ml::DrManager::Get().SetStreamingRead();

				return false;
			}

			if (Manager.IsReadStop())
			{
				return false;
			}

			const ml::DrStreamingBlock& Block = BlockInfos[EtcBlockIndex];

			ActiveBufferObj = Manager.GetBufferObj(Block.Size);

			if (not ActiveBufferObj)
			{
				WaitElapsed = 0.0f;
				ErrorSize = Block.Size;
				UpdateCallback = &ml::DrStreamingList::AsyncUpdate_EtcReadError;

				return true;
			}

			ml::DeviceFileReadParams ReadParams;

			ReadParams.ReadOffset = Block.Offset;
			ReadParams.ReadSize = Block.Size;
			ReadParams.Buffer = ActiveBufferObj->Buffer;
			ReadParams.BufferSize = ActiveBufferObj->Size;

			ActiveFileReadHandle = ml::DeviceFile::ReadAsync(DataFilePath, ReadParams, this);
			Flags.Set(ml::DrStreamingListFlag_FileReadPending);
			UpdateCallback = &ml::DrStreamingList::AsyncUpdate_EtcReadWait;

			ml::DrManager::Get().SetStreamingRead();

			return false;
		}
		else if (Flags.Test(ml::DrStreamingListFlag_ResourceMidResTextures))
		{
			UpdateCallback = &ml::DrStreamingList::AsyncUpdate_MidResTextureReadCheck;

			return true;
		}
	}

	if (ReleaseElapsed[ml::DrStreamingListUseMode_LowRes] < LOW_RES_RELEASE_THRESHOLD)
	{
		return false;
	}

	Flags.Set(ml::DrStreamingListFlag_PendingReleaseEven + ml::DrDblNow);

	return false;
}

bool ml::DrStreamingList::AsyncUpdate_EtcReadWait()
{
	ml::DrStreamingManager& Manager = ml::DrStreamingManager::Get();

	Manager.SetUseModeMin(ml::DrStreamingListUseMode_LowRes);

	if (Flags.Test(ml::DrStreamingListFlag_FileReadPending))
	{
		ml::DrManager::Get().SetStreamingRead();

		return false;
	}

	if (Flags.Test(ml::DrStreamingListFlag_FileReadError))
	{
		Flags.Clear(ml::DrStreamingListFlag_FileReadError);

		if (ActiveBufferObj)
		{
			Manager.FreeBufferObj(ActiveBufferObj);

			ActiveBufferObj = nullptr;
		}

		RetryWaitRemaining = 90.0f;
		RetryWaitCallback = &ml::DrStreamingList::AsyncUpdate_EtcReadCheck;
		UpdateCallback = &ml::DrStreamingList::AsyncUpdate_RetryWait;

		return false;
	}

	MM_ASSERT(not EtcBufferObj);
	EtcBufferObj = ActiveBufferObj;
	ActiveBufferObj = nullptr;

	for (uint32 i = 0; i < EtcResourceCount; ++i)
	{
		ml::DrStreamingListResource& Resource = Resources[i];

		Resource.Buffer = mm::Mem::Offset(EtcBufferObj->Buffer, ResourceInfos[i].Offset);
		Resource.Size = ResourceInfos[i].Size;
	}

	Flags.Set(ml::DrStreamingListFlag_EtcRead);

	ml::DrManager::Get().SetStreamingRead();

	if (Flags.Test(ml::DrStreamingListFlag_ResourceMidResTextures))
	{
		UpdateCallback = &ml::DrStreamingList::AsyncUpdate_MidResTextureReadCheck;
	}
	else
	{
		UpdateCallback = &ml::DrStreamingList::AsyncUpdate_EtcReadCheck;
	}

	return false;
}

bool ml::DrStreamingList::AsyncUpdate_EtcReadError()
{
	ml::DrStreamingManager& Manager = ml::DrStreamingManager::Get();

	Manager.AddUnfulfilledSize(ErrorSize);

	WaitElapsed += ml::DrManager::Get().GetSpeed();

	if (WaitElapsed < 60.0f)
	{
		return false;
	}

	WaitElapsed = 0.0f;
	UpdateCallback = &ml::DrStreamingList::AsyncUpdate_EtcReadCheck;

	return true;
}

bool ml::DrStreamingList::AsyncUpdate_MidResTextureReadCheck()
{
	ml::DrStreamingManager& Manager = ml::DrStreamingManager::Get();

	if (IsUseModeReady(ml::DrStreamingListUseMode_MidRes))
	{
		if (not Flags.Test(ml::DrStreamingListFlag_TexturesRead))
		{
			if (not Manager.SetUseModeMin(ml::DrStreamingListUseMode_MidRes))
			{
				ml::DrManager::Get().SetStreamingRead();

				return false;
			}

			if (Manager.IsReadStop())
			{
				return false;
			}

			const ml::DrStreamingBlock& Block = BlockInfos[MidResTextureBlockIndex];

			ActiveBufferObj = Manager.GetBufferObj(Block.Size);

			if (not ActiveBufferObj)
			{
				WaitElapsed = 0.0f;
				ErrorSize = Block.Size;
				UpdateCallback = &ml::DrStreamingList::AsyncUpdate_MidResTextureReadError;

				return true;
			}

			ml::DeviceFileReadParams ReadParams;

			ReadParams.ReadOffset = Block.Offset;
			ReadParams.ReadSize = Block.Size;
			ReadParams.Buffer = ActiveBufferObj->Buffer;
			ReadParams.BufferSize = ActiveBufferObj->Size;

			ActiveFileReadHandle = ml::DeviceFile::ReadAsync(DataFilePath, ReadParams, this);
			Flags.Set(ml::DrStreamingListFlag_FileReadPending);
			UpdateCallback = &ml::DrStreamingList::AsyncUpdate_MidResTextureReadWait;

			ml::DrManager::Get().SetStreamingRead();

			return false;
		}
		else if (Flags.Test(ml::DrStreamingListFlag_ResourceHighResTextures))
		{
			UpdateCallback = &ml::DrStreamingList::AsyncUpdate_HighResTextureReadCheck;

			return false;
		}
	}

	if (ReleaseElapsed[ml::DrStreamingListUseMode_MidRes] < MID_RES_RELEASE_THRESHOLD)
	{
		return false;
	}

	Flags.Clear(ml::DrStreamingListFlag_TexturesRead);

	UpdateCallback = &ml::DrStreamingList::AsyncUpdate_EtcReadCheck;

	return false;
}

bool ml::DrStreamingList::AsyncUpdate_MidResTextureReadWait()
{
	ml::DrStreamingManager& Manager = ml::DrStreamingManager::Get();

	Manager.SetUseModeMin(ml::DrStreamingListUseMode_MidRes);

	if (Flags.Test(ml::DrStreamingListFlag_FileReadPending))
	{
		ml::DrManager::Get().SetStreamingRead();

		return false;
	}

	if (Flags.Test(ml::DrStreamingListFlag_FileReadError))
	{
		Flags.Clear(ml::DrStreamingListFlag_FileReadError);

		if (ActiveBufferObj)
		{
			Manager.FreeBufferObj(ActiveBufferObj);

			ActiveBufferObj = nullptr;
		}

		RetryWaitRemaining = 90.0f;
		RetryWaitCallback = &ml::DrStreamingList::AsyncUpdate_MidResTextureReadCheck;
		UpdateCallback = &ml::DrStreamingList::AsyncUpdate_RetryWait;

		return false;
	}

	MM_ASSERT(not MidResTexturesBufferObj);
	MidResTexturesBufferObj = ActiveBufferObj;
	ActiveBufferObj = nullptr;

	for (uint32 i = FirstTextureResourceIndex; i <= LastTextureResourceIndex; ++i)
	{
		ml::DrStreamingListResource& Resource = Resources[i];

		Resource.Buffer = mm::Mem::Offset(MidResTexturesBufferObj->Buffer, ResourceInfos[i].Offset);
		Resource.Size = ResourceInfos[i].Size;
	}

	Flags.Set(ml::DrStreamingListFlag_TexturesRead);

	ml::DrManager::Get().SetStreamingRead();

	if (Flags.Test(ml::DrStreamingListFlag_ResourceHighResTextures))
	{
		UpdateCallback = &ml::DrStreamingList::AsyncUpdate_HighResTextureReadCheck;
	}
	else
	{
		UpdateCallback = &ml::DrStreamingList::AsyncUpdate_MidResTextureReadCheck;
	}

	return false;
}

bool ml::DrStreamingList::AsyncUpdate_MidResTextureReadError()
{
	ml::DrStreamingManager& Manager = ml::DrStreamingManager::Get();

	Manager.AddUnfulfilledSize(ErrorSize);

	WaitElapsed += ml::DrManager::Get().GetSpeed();

	if (WaitElapsed < 60.0f)
	{
		return false;
	}

	WaitElapsed = 0.0f;
	UpdateCallback = &ml::DrStreamingList::AsyncUpdate_MidResTextureReadCheck;

	return true;
}

bool ml::DrStreamingList::AsyncUpdate_HighResTextureReadCheck()
{
	ml::DrStreamingManager& Manager = ml::DrStreamingManager::Get();

	if (IsUseModeReady(ml::DrStreamingListUseMode_HighRes))
	{
		if (not Manager.SetUseModeMin(ml::DrStreamingListUseMode_HighRes))
		{
			return false;
		}

		if (Manager.IsReadStop())
		{
			return false;
		}

		if (ml::DrManager::Get().IsSeamRead())
		{
			return false;
		}

		for (uint32 i = FirstTextureResourceIndex; i <= LastTextureResourceIndex; ++i)
		{
			if (not ResourceInfos[i].HighResTextureBlockIndexPlusOne)
			{
				continue;
			}

			ml::DrStreamingListResource& Resource = Resources[i];

			if (not Resource.Flags.Test(ml::DrStreamingListResourceFlag_HighResRead))
			{
				if (Resource.Flags.Test(ml::DrStreamingListResourceFlag_HighResPermanent))
				{
					Resource.Flags.Set(ml::DrStreamingListResourceFlag_HighResRead);
				}
				else
				{
					const ml::DrStreamingBlock& Block = BlockInfos[ResourceInfos[i].HighResTextureBlockIndexPlusOne - 1];

					ActiveBufferObj = Manager.GetBufferObj(Block.Size);

					if (not ActiveBufferObj)
					{
						Manager.SetNoPauseEvict();
						WaitElapsed = 0.0f;
						UpdateCallback = &ml::DrStreamingList::AsyncUpdate_HighResTextureReadError;

						return true;
					}

					ReadHighResTextureResourceIndex = i;

					ml::DeviceFileReadParams ReadParams;

					ReadParams.ReadOffset = Block.Offset;
					ReadParams.ReadSize = Block.Size;
					ReadParams.Buffer = ActiveBufferObj->Buffer;
					ReadParams.BufferSize = ActiveBufferObj->Size;

					ActiveFileReadHandle = ml::DeviceFile::ReadAsync(DataFilePath, ReadParams, this);
					Flags.Set(ml::DrStreamingListFlag_FileReadPending);
					UpdateCallback = &ml::DrStreamingList::AsyncUpdate_HighResTextureReadWait;

					return false;
				}
			}
		}

		return false;
	}

	if (ReleaseElapsed[ml::DrStreamingListUseMode_HighRes] < HIGH_RES_RELEASE_THRESHOLD)
	{
		return false;
	}

	for (uint32 i = FirstTextureResourceIndex; i <= LastTextureResourceIndex; ++i)
	{
		Resources[i].Flags.Clear(ml::DrStreamingListResourceFlag_HighResRead);
	}

	UpdateCallback = &ml::DrStreamingList::AsyncUpdate_MidResTextureReadCheck;

	return false;
}

bool ml::DrStreamingList::AsyncUpdate_HighResTextureReadWait()
{
	ml::DrStreamingManager& Manager = ml::DrStreamingManager::Get();

	Manager.SetUseModeMin(ml::DrStreamingListUseMode_HighRes);

	if (Flags.Test(ml::DrStreamingListFlag_FileReadPending))
	{
		return false;
	}

	if (Flags.Test(ml::DrStreamingListFlag_FileReadError))
	{
		Flags.Clear(ml::DrStreamingListFlag_FileReadError);

		if (ActiveBufferObj)
		{
			Manager.FreeBufferObj(ActiveBufferObj);

			ActiveBufferObj = nullptr;
		}

		RetryWaitRemaining = 90.0f;
		RetryWaitCallback = &ml::DrStreamingList::AsyncUpdate_HighResTextureReadCheck;
		UpdateCallback = &ml::DrStreamingList::AsyncUpdate_RetryWait;

		return false;
	}

	MM_ASSERT(not HighResTexturesBufferObjs[ReadHighResTextureResourceIndex]);
	HighResTexturesBufferObjs[ReadHighResTextureResourceIndex] = ActiveBufferObj;
	ActiveBufferObj = nullptr;

	ml::DrStreamingListResource& Resource = Resources[ReadHighResTextureResourceIndex];

	Resource.Buffer = mm::Mem::Offset(HighResTexturesBufferObjs[ReadHighResTextureResourceIndex]->Buffer, 0);
	Resource.Size = HighResTexturesBufferObjs[ReadHighResTextureResourceIndex]->Size;
	Resource.Flags.Set(ml::DrStreamingListResourceFlag_HighResRead);

	UpdateCallback = &ml::DrStreamingList::AsyncUpdate_HighResTextureReadCheck;

	return true;
}

bool ml::DrStreamingList::AsyncUpdate_HighResTextureReadError()
{
	WaitElapsed += ml::DrManager::Get().GetSpeed();

	if (WaitElapsed < 16.0f)
	{
		return false;
	}

	WaitElapsed = 0.0f;
	UpdateCallback = &ml::DrStreamingList::AsyncUpdate_HighResTextureReadCheck;

	return true;
}

bool ml::DrStreamingList::AsyncUpdate_RetryWait()
{
	RetryWaitRemaining -= ml::DrManager::Get().GetSpeed();

	if (RetryWaitRemaining <= 0.0f)
	{
		UpdateCallback = RetryWaitCallback;
	}

	return false;
}
