#include "DrMdoCtlSeam.h"

#include "DrCalcClipManager.h"
#include "DrCalcClipPlaneList.h"
#include "DrCalcClipVolumeList.h"
#include "DrCalcManager.h"
#include "DrCalcViewManager.h"
#include "DrEnvLightPack.h"
#include "DrEnvManager.h"
#include "DrEnvVolumeManager.h"
#include "DrEnvVolumePack.h"
#include "DrGlobalIBLPack.h"
#include "DrManager.h"
#include "DrMdoCtlSeamBinary.h"
#include "DrMdoManager.h"
#include "DrMdoMpfManager.h"
#include "DrMdoSeamBaseChunk.h"
#include "DrMdoSeamChildModelData.h"
#include "DrMdoSeamEnvChunk.h"
#include "DrMdoSeamGeometryList.h"
#include "DrMdoSeamInstChunk.h"
#include "DrMdoSeamLightChunk.h"
#include "DrMdoSeamLodFadeInstanceManager.h"
#include "DrMdoSeamLowChunk.h"
#include "DrMdoSeamMpfChunk.h"
#include "DrMdoSeamTexture.h"
#include "DrMdoSeamTextureList.h"
#include "DrMdoZSortObjSeam.h"
#include "DrMdoZSortObjSeamEnv.h"
#include "DrPixelManager.h"
#include "DrPixelShadowCacheManager.h"
#include "DrPostParams.h"

#include "cloud/ObjManager.h"

#include "grlib/Buffer3.h"
#include "grlib/BufferWriter.h"

#include "mm/Path.h"

ml::DrMdoCtlSeam::DrMdoCtlSeam(uint8 InViewIndex)
	: ml::DrMdoCtlObj(InViewIndex)
{
	Type = ml::DrMdoCtlType_Seam;
}

ml::DrMdoCtlSeam::~DrMdoCtlSeam()
{
}

void ml::DrMdoCtlSeam::Initialize(const void* InBinData, const char* InFilePath)
{
	BinSeamData = mm::Cast<ml::bin::DrMdoCtlSeamData>(InBinData);

	const ml::bin::DrMdoCtlSeamStreamingData* BinStreamingData = mm::Mem::Offset<ml::bin::DrMdoCtlSeamStreamingData>(BinSeamData, BinSeamData->StreamingDataOffset);
	uint32 BaseBufferSize = mm::Math::Max(BinStreamingData->BufferSize, BinStreamingData->UncompressedDataSize);
	uint32 StreamingBufferSize = mm::Math::Min(BaseBufferSize + mm::Math::Min(BaseBufferSize * 2, 0x1000000), 0x1E000000);

	uint32 ReadBufferCount = 0;

	ReadBufferCount += BinSeamData->TextureResourceCount;
	ReadBufferCount += BinSeamData->TextureListResourceCount;
	ReadBufferCount += BinSeamData->GeometryListResourceCount;
	ReadBufferCount += BinSeamData->BaseChunkResourceCount;
	ReadBufferCount += BinSeamData->LowChunkResourceCount;
	ReadBufferCount += BinSeamData->InstChunkResourceCount;
	ReadBufferCount += BinSeamData->MpfChunkResourceCount;
	ReadBufferCount += BinSeamData->EnvChunkResourceCount;
	ReadBufferCount += BinSeamData->LightChunkResourceCount;
	ReadBufferCount += BinSeamData->BaseGeometryListResourceCount;
	ReadBufferCount += 768;
	ReadBufferCount += 1;

	mm::PackedBufferBuilder Builder;

	Builder.Reserve<ml::DrMdoSeamTexture>(BinSeamData->TextureResourceCount);
	Builder.Reserve<ml::DrMdoSeamTextureList>(BinSeamData->TextureListResourceCount);
	Builder.Reserve<ml::DrMdoSeamGeometryList>(BinSeamData->GeometryListResourceCount);
	Builder.Reserve<ml::DrMdoSeamBaseChunk>(BinSeamData->BaseChunkResourceCount);
	Builder.Reserve<ml::DrMdoSeamLowChunk>(BinSeamData->LowChunkResourceCount);
	Builder.Reserve<ml::DrMdoSeamInstChunk>(BinSeamData->InstChunkResourceCount);
	Builder.Reserve<ml::DrMdoSeamMpfChunk>(BinSeamData->MpfChunkResourceCount);
	Builder.Reserve<ml::DrMdoSeamEnvChunk>(BinSeamData->EnvChunkResourceCount);
	Builder.Reserve<ml::DrMdoSeamLightChunk>(BinSeamData->LightChunkResourceCount);

	Builder.Reserve<ml::DrMdoZSortObjSeam>();
	Builder.Reserve<ml::DrMdoZSortObjSeamEnv>();

	ml::DrMdoSeamLodFadeInstanceManager::Reserve(Builder);

	if (BinSeamData->InstPartDataOffset)
	{
		ml::DrMdoPosPartData::Reserve(Builder, mm::Mem::Offset<ml::bin::DrMdoPosPartData>(BinSeamData, BinSeamData->InstPartDataOffset));
	}

	if (BinSeamData->EtcPartDataOffset)
	{
		ml::DrMdoSeamEtcPartData::Reserve(Builder, mm::Mem::Offset<ml::bin::DrMdoSeamEtcPartData>(BinSeamData, BinSeamData->EtcPartDataOffset));
	}

	if (BinSeamData->ChildModelDataOffset)
	{
		ml::DrMdoSeamChildModelData::Reserve(Builder, mm::Mem::Offset<ml::bin::DrMdoSeamChildModelData>(BinSeamData, BinSeamData->ChildModelDataOffset));
	}

	mm::Bitmap32::Reserve(Builder, BinSeamData->BaseChunkResourceCount);
	mm::Bitmap32::Reserve(Builder, BinSeamData->BaseChunkResourceCount);
	mm::Bitmap32::Reserve(Builder, BinSeamData->LowChunkResourceCount);
	mm::Bitmap32::Reserve(Builder, BinSeamData->InstChunkResourceCount);
	mm::Bitmap32::Reserve(Builder, BinSeamData->MpfChunkResourceCount);
	mm::Bitmap32::Reserve(Builder, BinSeamData->EnvChunkResourceCount);
	mm::Bitmap32::Reserve(Builder, BinSeamData->LightChunkResourceCount);

	Builder.Reserve<uint16>(BinSeamData->GeometryListResourceCount);
	Builder.Reserve<uint16>(BinSeamData->TextureResourceCount);
	Builder.Reserve<uint16>(BinSeamData->TextureListResourceCount);

	Builder.Reserve<grlib::Buffer3>();
	ReadManager.Reserve(Builder, BinSeamData);

	SeamWorkBuffer = Builder.Allocate(MM_TAG_ALLOC(DrawManager->GetWorkMem()));

	TextureResourceCount = BinSeamData->TextureResourceCount;
	TexturesBuffer = Builder.AddManyUninitializedFunc<ml::DrMdoSeamTexture>(BinSeamData->TextureResourceCount, [this](void* InBuffer, uint16 InIndex)
	{
		FreeTextures.Add(new (InBuffer) ml::DrMdoSeamTexture(InIndex));
	});

	TextureListResourceCount = BinSeamData->TextureListResourceCount;
	TextureListsBuffer = Builder.AddManyUninitializedFunc<ml::DrMdoSeamTextureList>(BinSeamData->TextureListResourceCount, [this](void* InBuffer, uint16 InIndex)
	{
		FreeTextureLists.Add(new (InBuffer) ml::DrMdoSeamTextureList(InIndex));
	});

	GeometryListResourceCount = BinSeamData->GeometryListResourceCount;
	GeometryListsBuffer = Builder.AddManyUninitializedFunc<ml::DrMdoSeamGeometryList>(BinSeamData->GeometryListResourceCount, [this](void* InBuffer, uint16 InIndex)
	{
		FreeGeometryLists.Add(new (InBuffer) ml::DrMdoSeamGeometryList(InIndex));
	});

	BaseResourceCount = BinSeamData->BaseChunkResourceCount;
	BaseChunksBuffer = Builder.AddManyUninitializedFunc<ml::DrMdoSeamBaseChunk>(BinSeamData->BaseChunkResourceCount, [this](void* InBuffer, uint16 InIndex)
	{
		FreeBaseChunks.Add(new (InBuffer) ml::DrMdoSeamBaseChunk(InIndex));
	});

	LowResourceCount = BinSeamData->LowChunkResourceCount;
	LowChunksBuffer = Builder.AddManyUninitializedFunc<ml::DrMdoSeamLowChunk>(BinSeamData->LowChunkResourceCount, [this](void* InBuffer, uint16 InIndex)
	{
		FreeLowChunks.Add(new (InBuffer) ml::DrMdoSeamLowChunk(InIndex));
	});

	InstResourceCount = BinSeamData->InstChunkResourceCount;
	InstChunksBuffer = Builder.AddManyUninitializedFunc<ml::DrMdoSeamInstChunk>(BinSeamData->InstChunkResourceCount, [this](void* InBuffer, uint16 InIndex)
	{
		FreeInstChunks.Add(new (InBuffer) ml::DrMdoSeamInstChunk(InIndex));
	});

	MpfResourceCount = BinSeamData->MpfChunkResourceCount;
	MpfChunksBuffer = Builder.AddManyUninitializedFunc<ml::DrMdoSeamMpfChunk>(BinSeamData->MpfChunkResourceCount, [this](void* InBuffer, uint16 InIndex)
	{
		FreeMpfChunks.Add(new (InBuffer) ml::DrMdoSeamMpfChunk(InIndex));
	});

	EnvResourceCount = BinSeamData->EnvChunkResourceCount;
	EnvChunksBuffer = Builder.AddManyUninitializedFunc<ml::DrMdoSeamEnvChunk>(BinSeamData->EnvChunkResourceCount, [this](void* InBuffer, uint16 InIndex)
	{
		FreeEnvChunks.Add(new (InBuffer) ml::DrMdoSeamEnvChunk(InIndex));
	});

	LightResourceCount = BinSeamData->LightChunkResourceCount;
	LightChunksBuffer = Builder.AddManyUninitializedFunc<ml::DrMdoSeamLightChunk>(BinSeamData->LightChunkResourceCount, [this](void* InBuffer, uint16 InIndex)
	{
		FreeLightChunks.Add(new (InBuffer) ml::DrMdoSeamLightChunk(InIndex));
	});

	SortObj = Builder.Add<ml::DrMdoZSortObjSeam>(this);
	EnvSortObj = Builder.Add<ml::DrMdoZSortObjSeamEnv>(this);
	LodFadeInstanceManager = ml::DrMdoSeamLodFadeInstanceManager::Create(Builder);

	if (BinSeamData->InstPartDataOffset)
	{
		InstPartData.Initialize(Builder, mm::Mem::Offset<ml::bin::DrMdoPosPartData>(BinSeamData, BinSeamData->InstPartDataOffset));
	}

	if (BinSeamData->EtcPartDataOffset)
	{
		EtcPartData.Initialize(Builder, mm::Mem::Offset<ml::bin::DrMdoSeamEtcPartData>(BinSeamData, BinSeamData->EtcPartDataOffset));
	}

	if (BinSeamData->ChildModelDataOffset)
	{
		ChildModelData = ml::DrMdoSeamChildModelData::Create(Builder, mm::Mem::Offset<ml::bin::DrMdoSeamChildModelData>(BinSeamData, BinSeamData->ChildModelDataOffset), InFilePath);
	}

	LoadedBaseChunksBitmap.Initialize(Builder, BinSeamData->BaseChunkResourceCount);
	RenderedBaseChunksBitmap.Initialize(Builder, BinSeamData->BaseChunkResourceCount);
	LoadedLowChunksBitmap.Initialize(Builder, BinSeamData->LowChunkResourceCount);
	LoadedInstChunksBitmap.Initialize(Builder, BinSeamData->InstChunkResourceCount);
	LoadedMpfChunksBitmap.Initialize(Builder, BinSeamData->MpfChunkResourceCount);
	LoadedEnvChunksBitmap.Initialize(Builder, BinSeamData->EnvChunkResourceCount);
	LoadedLightChunksBitmap.Initialize(Builder, BinSeamData->LightChunkResourceCount);

	GeometryListResourceTable = Builder.AddMany<uint16>(GeometryListResourceCount);
	TextureResourceTable = Builder.AddMany<uint16>(TextureResourceCount);
	TextureListResourceTable = Builder.AddMany<uint16>(TextureListResourceCount);

	ModelUniformBlock = Builder.Add<grlib::Buffer3>();

	InitModelUniformBlock(ModelUniformBlock);

	ReadManager.Initialize(Builder, BinSeamData);
	ReadMemManager.Initialize(ReadBufferCount, ml::Mem_System, StreamingBufferSize);

	if (BinSeamData->IBLPackDataOffset)
	{
		BinIBLPackData = mm::Mem::Offset<ml::bin::DrMdoSeamIBLPackData>(BinSeamData, BinSeamData->IBLPackDataOffset);
	}

	StreamingFilePath = InFilePath;

	if (BinSeamData->Flags & ml::bin::DrMdoCtlSeamDataFlag_NewVersion)
	{
		const char* BinStreamingName = mm::Mem::Offset<char>(BinSeamData, BinSeamData->StringsOffset + BinSeamData->StreamingFileNameOffset);

		mm::Path::RemoveFileName(StreamingFilePath);

		StreamingFilePath.Append('/');
		StreamingFilePath.Append(BinStreamingName);
		StreamingFilePath.Append(".wismda");
	}
	else
	{
		uint32 ExtensionIndex = StreamingFilePath.FindBack('.');

		if (ExtensionIndex != NO_INDEX)
		{
			StreamingFilePath.Truncate(ExtensionIndex);
		}

		StreamingFilePath.Append(".wismda");
	}

	ReadFileManager.Initialize(StreamingFilePath, ViewIndex == 0);
}

void ml::DrMdoCtlSeam::FinalizeSeam()
{
	if (ChildModelData)
	{
		ChildModelData->Finalize();
	}

	ReleaseResources();

	ml::DrMdoSeamGeometryList* GeometryList = ActiveGeometryLists.GetHead();

	while (GeometryList)
	{
		ml::DrMdoSeamGeometryList* NextGeometryList = ActiveGeometryLists.GetNext(GeometryList);

		FreeGeometryList(GeometryList);

		GeometryList = NextGeometryList;
	}

	ml::DrMdoSeamTexture* Texture = ActiveTextures.GetHead();

	while (Texture)
	{
		ml::DrMdoSeamTexture* NextTexture = ActiveTextures.GetNext(Texture);

		FreeTexture(Texture);

		Texture = NextTexture;
	}

	ml::DrMdoSeamTextureList* TextureList = ActiveTextureLists.GetHead();

	while (TextureList)
	{
		ml::DrMdoSeamTextureList* NextTextureList = ActiveTextureLists.GetNext(TextureList);

		FreeTextureList(TextureList);

		TextureList = NextTextureList;
	}

	for (const ml::DrMdoSeamReadActive& ActiveRead : ActiveReads)
	{
		if (ActiveRead.BufferObj and ActiveRead.BufferObj->Flags.Test(ml::DrMdoSeamReadBufferFlag_Unreferenced))
		{
			ReadMemManager.FreeBufferObj(ActiveRead.BufferObj);
		}
	}

	ActiveReads.Clear();

	mm::SafeDestruct(SortObj);
	mm::SafeDestruct(EnvSortObj);
	mm::SafeDestructN(TexturesBuffer, TextureResourceCount);
	mm::SafeDestructN(TextureListsBuffer, TextureListResourceCount);
	mm::SafeDestructN(GeometryListsBuffer, GeometryListResourceCount);
	mm::SafeDestructN(BaseChunksBuffer, BaseResourceCount);
	mm::SafeDestructN(LowChunksBuffer, LowResourceCount);
	mm::SafeDestructN(InstChunksBuffer, InstResourceCount);
	mm::SafeDestructN(MpfChunksBuffer, MpfResourceCount);
	mm::SafeDestructN(EnvChunksBuffer, EnvResourceCount);
	mm::SafeDestructN(LightChunksBuffer, LightResourceCount);

	ReadMemManager.Finalize();

	mm::SafeDestruct(ModelUniformBlock);
	mm::SafeFree(DrawManager->GetWorkMem(), SeamWorkBuffer);

	ReadFileManager.Finalize();

	if (bMpfModelRegistered)
	{
		DrawManager->GetModelManager().UnregisterMpfModel();
		bMpfModelRegistered = false;
	}

	cloud::Manager& CloudManager = DrawManager->GetCloudManager();
	cloud::ObjParams& CloudParams = CloudManager.GetObjManager().GetParams();

	CloudParams.Speed = 1.0f;
	CloudParams.bSkyEnable = false;
	CloudParams.bPlaneEnable = false;
	CloudParams.bPlaneSideEnable = false;
	CloudParams.bModelEnable = false;
}

void ml::DrMdoCtlSeam::ReleaseResources()
{
	mm::SafeRelease(ChildModelData);
	mm::SafeRelease(CloudModelData);
	mm::SafeRelease(EnvLightPack);
	mm::SafeRelease(EnvVolumePack);
	mm::SafeRelease(ClipVolumeList);
	mm::SafeRelease(ClipPlaneList);

	for (ml::DrGlobalIBLPack* Pack : GlobalIBLPacks)
	{
		Pack->Release();
	}

	GlobalIBLPacks.Clear();
}

bool ml::DrMdoCtlSeam::BeginUpdate()
{
	DrawManager->SetSeamActive();

	SeamFlags.Clear(ml::DrMdoCtlSeamFlag_ReadInProgress);
	SeamFlags.Clear(ml::DrMdoCtlSeamFlag_RenderReadInProgress);
	SeamFlags.Clear(ml::DrMdoCtlSeamFlag_ReadError);
	SeamFlags.Clear(ml::DrMdoCtlSeamFlag_ReadQueueFull);
	SeamFlags.Clear(ml::DrMdoCtlSeamFlag_DepthPrepass);
	SeamFlags.Clear(ml::DrMdoCtlSeamFlag_DepthPrepassBase);
	SeamFlags.Clear(ml::DrMdoCtlSeamFlag_DepthPrepassInst);
	SeamFlags.Clear(ml::DrMdoCtlSeamFlag_Mpf);
	SeamFlags.Clear(ml::DrMdoCtlSeamFlag_InstShadowAnimation);

	RenderFlags.Clear();
	UpdateFlags.Clear();
	ActiveReadTypeBitmap = 0;

	if (SeamFlags.Test(ml::DrMdoCtlSeamFlag_ReleasePendingEven + ml::DrDblNow))
	{
		SeamFlags.Set(ml::DrMdoCtlSeamFlag_Release);
	}

	bool bDisp = false;
	bool bUpdate = false;

	if (SeamFlags.Test(ml::DrMdoCtlSeamFlag_InitialSetup))
	{
		if (SeamFlags.Test(ml::DrMdoCtlSeamFlag_Release))
		{
			ReleaseFrameCounter++;

			if (not ReadFileManager.IsReading())
			{
				ReadFileManager.Finalize();

				if (ReleaseFrameCounter >= 4)
				{
					Flags.Set(ml::DrMdoCtlFlag_PendingReleaseEven);
					Flags.Set(ml::DrMdoCtlFlag_PendingReleaseOdd);
				}
			}

			SeamFlags.Set(ml::DrMdoCtlSeamFlag_ReadQueueFull);
			SeamFlags.Set(ml::DrMdoCtlSeamFlag_OffScreen);

			if (bShadowCacheModelRegistered)
			{
				DrawManager->GetPixelManager().GetShadowCacheManager().UnregisterShadowCacheModel();
				bShadowCacheModelRegistered = false;
			}

			bUpdate = true;
			bDisp = false;
		}
		else
		{
			bUpdate = true;
			bDisp = true;
		}
	}
	else
	{
		bUpdate = false;
		bDisp = false;

		InitialFrameCounter++;

		if (InitialFrameCounter >= 4)
		{
			SeamFlags.Set(ml::DrMdoCtlSeamFlag_InitialSetup);
		}
	}

	if (ChildModelData)
	{
		ChildModelData->Update(ReadManager, bDisp, Speed);
	}

	if (CloudModelData)
	{
		CloudModelData->SetDisp(bDisp);
	}

	if (ViewIndex == 0 and not SeamFlags.Test(ml::DrMdoCtlSeamFlag_Release))
	{
		float LightRange = 1141.0f;
		float LightOffset = -761.0f;
		float DepthBias = 0.0f;

		if (BinSeamData->CoverMapRegionDataOffset)
		{
			const ml::bin::DrMdoSeamCoverMapRegionData* BinRegionData = mm::Mem::Offset<ml::bin::DrMdoSeamCoverMapRegionData>(BinSeamData, BinSeamData->CoverMapRegionDataOffset);

			for (uint32 i = 0; i < BinRegionData->RegionCount; ++i)
			{
				const ml::bin::DrMdoSeamCoverMapRegion* BinRegion = mm::Mem::Offset<ml::bin::DrMdoSeamCoverMapRegion>(BinRegionData, BinRegionData->RegionsOffset, i);

				if (mm::Vec3::IsWithin(DrawManager->GetCalcManager().GetViewManager().GetCameraPos(), BinRegion->BoundsMin, BinRegion->BoundsMax))
				{
					LightRange = BinRegion->LightRange;
					LightOffset = BinRegion->LightOffset;
					DepthBias = BinRegion->DepthBias;

					break;
				}
			}
		}

		ml::DrPostParams& PostParams = DrawManager->GetPostParams();

		PostParams.CoverMapLightRange = LightRange;
		PostParams.CoverMapLightOffset = LightOffset;
		PostParams.CoverMapDepthBias = DepthBias;
	}

	return bUpdate;
}

void ml::DrMdoCtlSeam::EndUpdate()
{
	if (SeamFlags.Test(ml::DrMdoCtlSeamFlag_RenderReadInProgress))
	{
		SeamFlags.Clear(ml::DrMdoCtlSeamFlag_RenderReadSafe);
		RenderReadSafeFrameCounter = 0;
	}
	else
	{
		RenderReadSafeFrameCounter++;

		if (RenderReadSafeFrameCounter < 5)
		{
			SeamFlags.Clear(ml::DrMdoCtlSeamFlag_RenderReadSafe);
		}
		else
		{
			SeamFlags.Clear(ml::DrMdoCtlSeamFlag_RenderReadTimeout);
			SeamFlags.Set(ml::DrMdoCtlSeamFlag_RenderReadSafe);
			RenderReadSafeFrameCounter = 4;
			RenderReadTimeoutElapsed = 0.0f;
		}
	}

	if (not SeamFlags.Test(ml::DrMdoCtlSeamFlag_RenderReadSafe))
	{
		RenderReadTimeoutElapsed += DrawManager->GetSpeed();

		if (RenderReadTimeoutElapsed < 900.0f)
		{
			SeamFlags.Clear(ml::DrMdoCtlSeamFlag_RenderReadTimeout);
		}
		else
		{
			SeamFlags.Set(ml::DrMdoCtlSeamFlag_RenderReadTimeout);
			RenderReadTimeoutElapsed = 900.0f;
		}
	}

	if (SeamFlags.Test(ml::DrMdoCtlSeamFlag_RenderReadTimeout))
	{
		SeamFlags.Set(ml::DrMdoCtlSeamFlag_RenderReadSafe);
		RenderReadSafeFrameCounter = 4;
	}

	if (SeamFlags.Test(ml::DrMdoCtlSeamFlag_ReadError))
	{
		SeamFlags.Set(ml::DrMdoCtlSeamFlag_ReadErrorWait);
		ReadErrorWaitRemaining = 30.0f;
	}

	if (SeamFlags.Test(ml::DrMdoCtlSeamFlag_ReadInProgress))
	{
		SeamFlags.Clear(ml::DrMdoCtlSeamFlag_ReadSafe);
		ReadSafeFrameCounter = 0;
	}
	else
	{
		ReadSafeFrameCounter++;

		if (ReadSafeFrameCounter < 5)
		{
			SeamFlags.Clear(ml::DrMdoCtlSeamFlag_ReadSafe);
		}
		else
		{
			SeamFlags.Clear(ml::DrMdoCtlSeamFlag_ReadTimeout);
			SeamFlags.Set(ml::DrMdoCtlSeamFlag_ReadSafe);
			ReadSafeFrameCounter = 4;
			ReadTimeoutElapsed = 0.0f;
		}
	}

	if (not SeamFlags.Test(ml::DrMdoCtlSeamFlag_ReadSafe))
	{
		ReadTimeoutElapsed += DrawManager->GetSpeed();

		if (ReadTimeoutElapsed < 900.0f)
		{
			SeamFlags.Clear(ml::DrMdoCtlSeamFlag_ReadTimeout);
		}
		else
		{
			SeamFlags.Set(ml::DrMdoCtlSeamFlag_ReadTimeout);
			ReadTimeoutElapsed = 900.0f;
		}
	}

	if (SeamFlags.Test(ml::DrMdoCtlSeamFlag_ReadTimeout))
	{
		SeamFlags.Set(ml::DrMdoCtlSeamFlag_ReadSafe);
		ReadSafeFrameCounter = 4;
	}

	if (not SeamFlags.Test(ml::DrMdoCtlSeamFlag_ReadSafe))
	{
		DrawManager->SetSeamRead();
	}
}

void ml::DrMdoCtlSeam::UpdateFirst()
{
	const ml::DrCalcViewManager& ViewManager = DrawManager->GetCalcManager().GetViewManager();

	LodFadeInstanceManager->Reset();

	ReadManager.BeginUpdate();
	ReadManager.SetReadPos(ViewManager.GetCameraPos());

	if (DrawManager->IsSeamPreload())
	{
		ReadManager.AddExtraReadPos(DrawManager->GetSeamPreloadPos());
	}

	if (ViewManager.IsCameraPosResetLarge())
	{
		SeamFlags.Set(ml::DrMdoCtlSeamFlag_CameraPosReset);
		CameraPosResetElapsed = 0.0f;
	}

	if (DrawManager->IsSeamSkipHighResTextures())
	{
		SeamFlags.Set(ml::DrMdoCtlSeamFlag_SkipHighResTextures);
	}
	else
	{
		SeamFlags.Clear(ml::DrMdoCtlSeamFlag_SkipHighResTextures);
	}

	if (SeamFlags.Test(ml::DrMdoCtlSeamFlag_ReadErrorWait))
	{
		ReadErrorWaitRemaining -= DrawManager->GetSpeed();

		if (ReadErrorWaitRemaining < 0.0f)
		{
			ReadErrorWaitRemaining = 0.0f;
			SeamFlags.Clear(ml::DrMdoCtlSeamFlag_ReadErrorWait);
		}
		else
		{
			SeamFlags.Set(ml::DrMdoCtlSeamFlag_SkipHighResTextures);
		}
	}

	if (SeamFlags.Test(ml::DrMdoCtlSeamFlag_CameraPosReset))
	{
		CameraPosResetElapsed += DrawManager->GetSpeed();

		if (CameraPosResetElapsed > 30.0f)
		{
			SeamFlags.Clear(ml::DrMdoCtlSeamFlag_CameraPosReset);
			CameraPosResetElapsed = 0.0f;
		}
	}
	else
	{
		CameraPosResetElapsed = 0.0f;
	}

	if (not SeamFlags.Test(ml::DrMdoCtlSeamFlag_Release))
	{
		ReadFileManager.Update();

		grlib::BufferWriter ModelWriter(ModelUniformBlock->GetBuffer());

		ModelWriter.Mat44Transpose(ViewManager.GetViewProjMatrix());
		ModelWriter.Mat34Transpose(mm::Mat44::Identity);
		ModelWriter.Mat34Transpose(ViewManager.GetViewMatrix());

		ModelUniformBlock->Flush();

		SeamFlags.Clear(ml::DrMdoCtlSeamFlag_OffScreen);

		if (ViewIndex == 0)
		{
			if (not bShadowCacheModelRegistered)
			{
				DrawManager->GetPixelManager().GetShadowCacheManager().RegisterShadowCacheModel();
				bShadowCacheModelRegistered = true;
			}
		}

		if (not EnvVolumePack and BinSeamData->EnvVolumeDataOffset)
		{
			if (BinSeamData->Flags & ml::bin::DrMdoCtlSeamDataFlag_NewVersion)
			{
				EnvVolumePack = DrawManager->GetEnvManager().GetVolumeManager().CreateVolumePack(mm::Mem::Offset(BinSeamData, BinSeamData->EnvVolumeDataOffset));
			}
			else
			{
				const ml::bin::DrMdoSeamEnvVolumePackData* BinPackData = mm::Mem::Offset<ml::bin::DrMdoSeamEnvVolumePackData>(BinSeamData, BinSeamData->EnvVolumeDataOffset);
				const ml::bin::DrMdoSeamEnvVolumePack* BinPack = mm::Mem::Offset<ml::bin::DrMdoSeamEnvVolumePack>(BinPackData, BinPackData->PacksOffset);

				EnvVolumePack = DrawManager->GetEnvManager().GetVolumeManager().CreateVolumePack(mm::Mem::Offset(BinPackData, BinPack->DataOffset));
			}
		}

		DrawManager->GetModelManager().GetMpfManager()->SetSpeed(Speed);

		cloud::ObjParams& CloudParams = DrawManager->GetCloudManager().GetObjManager().GetParams();

		CloudParams.Speed = Speed;

		InstPartData.Update();
	}
}

void ml::DrMdoCtlSeam::UpdateTextures()
{
	float DeltaFrame = mm::Math::Min(DrawManager->GetSpeed(), 1.0f);
	float TextureListReleaseFrame;
	float TextureMidResReleaseFrame;
	float TextureHighResReleaseFrame;

	if (ReleaseFrameCounter >= 3)
	{
		TextureListReleaseFrame = 10.0f;
		TextureMidResReleaseFrame = 10.0f;
		TextureHighResReleaseFrame = 3.0f;
	}
	else
	{
		if (ReadManager.GetExtraReadPosCount())
		{
			TextureListReleaseFrame = 10.0f;
			TextureMidResReleaseFrame = 10.0f;
		}
		else
		{
			TextureListReleaseFrame = 60.0f;
			TextureMidResReleaseFrame = 120.0f;
		}

		if (SeamFlags.Test(ml::DrMdoCtlSeamFlag_SkipHighResTextures))
		{
			TextureHighResReleaseFrame = 3.0f;
		}
		else
		{
			TextureHighResReleaseFrame = 60.0f;
		}
	}

	if (ReleaseFrameCounter >= 3)
	{
		ml::DrMdoSeamTexture* Texture = ActiveTextures.GetHead();

		while (Texture)
		{
			ml::DrMdoSeamTexture* NextTexture = ActiveTextures.GetNext(Texture);

			FreeTexture(Texture);

			Texture = NextTexture;
		}
	}
	else
	{
		ml::DrMdoSeamTexture* Texture = ActiveTextures.GetHead();

		while (Texture)
		{
			ml::DrMdoSeamTexture* NextTexture = ActiveTextures.GetNext(Texture);

			if (Texture->IncreaseMidResReleaseElapsed(DeltaFrame) >= TextureMidResReleaseFrame)
			{
				FreeTexture(Texture);
			}
			else if (Texture->IsHighRes() and Texture->IncreaseHighResReleaseElapsed(DeltaFrame) >= TextureHighResReleaseFrame)
			{
				Texture->SetHighRes(false);
			}

			Texture = NextTexture;
		}
	}

	if (ReleaseFrameCounter >= 3)
	{
		ml::DrMdoSeamTextureList* TextureList = ActiveTextureLists.GetHead();

		while (TextureList)
		{
			ml::DrMdoSeamTextureList* NextTextureList = ActiveTextureLists.GetNext(TextureList);

			FreeTextureList(TextureList);

			TextureList = NextTextureList;
		}
	}
	else
	{
		ml::DrMdoSeamTextureList* TextureList = ActiveTextureLists.GetHead();

		while (TextureList)
		{
			ml::DrMdoSeamTextureList* NextTextureList = ActiveTextureLists.GetNext(TextureList);

			if (TextureList->IncreaseReleaseElapsed(DeltaFrame) >= TextureListReleaseFrame)
			{
				FreeTextureList(TextureList);
			}

			TextureList = NextTextureList;
		}
	}
}

void ml::DrMdoCtlSeam::UpdateGeometry()
{
	float DeltaFrame = mm::Math::Min(DrawManager->GetSpeed(), 1.0f);
	float GeometryListReleaseFrame;

	if (ReadManager.GetExtraReadPosCount())
	{
		GeometryListReleaseFrame = 10.0f;
	}
	else
	{
		GeometryListReleaseFrame = 60.0f;
	}

	if (ReleaseFrameCounter >= 3)
	{
		ml::DrMdoSeamGeometryList* GeometryList = ActiveGeometryLists.GetHead();

		while (GeometryList)
		{
			ml::DrMdoSeamGeometryList* NextGeometryList = ActiveGeometryLists.GetNext(GeometryList);

			FreeGeometryList(GeometryList);

			GeometryList = NextGeometryList;
		}
	}
	else
	{
		ml::DrMdoSeamGeometryList* GeometryList = ActiveGeometryLists.GetHead();

		while (GeometryList)
		{
			ml::DrMdoSeamGeometryList* NextGeometryList = ActiveGeometryLists.GetNext(GeometryList);

			if (GeometryList->IncreaseReleaseElapsed(DeltaFrame) >= GeometryListReleaseFrame)
			{
				FreeGeometryList(GeometryList);
			}

			GeometryList = NextGeometryList;
		}
	}
}

ml::DrMdoSeamTexture* ml::DrMdoCtlSeam::AllocTexture()
{
	ml::DrMdoSeamTexture* Texture = FreeTextures.PopFront();

	if (Texture)
	{
		ActiveTextures.Add(Texture);
	}

	return Texture;
}

void ml::DrMdoCtlSeam::FreeTexture(ml::DrMdoSeamTexture* InTexture)
{
	uint16 ResourceIndex = InTexture->GetResourceIndex();

	if (ResourceIndex != NO_INDEX)
	{
		TextureResourceTable[ResourceIndex] = 0;
	}

	InTexture->FinalizeResource(ReadMemManager);

	ActiveTextures.Remove(InTexture);
	FreeTextures.Add(InTexture);
}

ml::DrMdoSeamTextureList* ml::DrMdoCtlSeam::AllocTextureList()
{
	ml::DrMdoSeamTextureList* TextureList = FreeTextureLists.PopFront();

	if (TextureList)
	{
		ActiveTextureLists.Add(TextureList);
	}

	return TextureList;
}

void ml::DrMdoCtlSeam::FreeTextureList(ml::DrMdoSeamTextureList* InTextureList)
{
	uint16 ResourceIndex = InTextureList->GetResourceIndex();

	if (ResourceIndex != NO_INDEX)
	{
		TextureListResourceTable[ResourceIndex] = 0;
	}

	InTextureList->FinalizeResource(ReadMemManager);

	ActiveTextureLists.Remove(InTextureList);
	FreeTextureLists.Add(InTextureList);
}

ml::DrMdoSeamGeometryList* ml::DrMdoCtlSeam::AllocGeometryList()
{
	ml::DrMdoSeamGeometryList* GeometryList = FreeGeometryLists.PopFront();

	if (GeometryList)
	{
		ActiveGeometryLists.Add(GeometryList);
	}

	return GeometryList;
}

void ml::DrMdoCtlSeam::FreeGeometryList(ml::DrMdoSeamGeometryList* InGeometryList)
{
	uint16 ResourceIndex = InGeometryList->GetResourceIndex();

	if (ResourceIndex != NO_INDEX)
	{
		GeometryListResourceTable[ResourceIndex] = 0;
	}

	InGeometryList->FinalizeResource(ReadMemManager);

	ActiveGeometryLists.Remove(InGeometryList);
	FreeGeometryLists.Add(InGeometryList);
}

ml::DrMdoPosPartData* ml::DrMdoCtlSeam::GetInstPartData()
{
	return &InstPartData;
}

ml::DrMdoSeamEtcPartData* ml::DrMdoCtlSeam::GetEtcPartData()
{
	return &EtcPartData;
}
