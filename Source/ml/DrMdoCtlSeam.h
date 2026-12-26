#pragma once

#include "ml.h"

#include "DrMdoCtlObj.h"
#include "DrMdoPosPartData.h"
#include "DrMdoSeamEtcPartData.h"
#include "DrMdoSeamReadFileManager.h"
#include "DrMdoSeamReadManager.h"
#include "DrMdoSeamReadMemManager.h"

#include "cloud/ModelData.h"

#include "mm/InlineString.h"
#include "mm/InlineVector.h"

MM_NAMESPACE(ml)

enum DrMdoCtlSeamFlag : uint8
{
	DrMdoCtlSeamFlag_DepthPrepass,
	DrMdoCtlSeamFlag_DepthPrepassBase,
	DrMdoCtlSeamFlag_DepthPrepassInst,
	DrMdoCtlSeamFlag_Mpf,
	DrMdoCtlSeamFlag_SkipHighResTextures,
	DrMdoCtlSeamFlag_CameraPosReset,
	DrMdoCtlSeamFlag_ReadOff,
	DrMdoCtlSeamFlag_ReadInProgress,
	DrMdoCtlSeamFlag_ReadSafe,
	DrMdoCtlSeamFlag_OffScreen,
	DrMdoCtlSeamFlag_ResourceInitialized,
	DrMdoCtlSeamFlag_InstShadowAnimation,
	DrMdoCtlSeamFlag_RenderReadSafe,
	DrMdoCtlSeamFlag_RenderReadInProgress,
	DrMdoCtlSeamFlag_RenderReadTimeout,
	DrMdoCtlSeamFlag_InitialSetup,
	DrMdoCtlSeamFlag_ReadQueueFull,
	DrMdoCtlSeamFlag_ReadTimeout,
	DrMdoCtlSeamFlag_ReadError,
	DrMdoCtlSeamFlag_ReadErrorWait,
	DrMdoCtlSeamFlag_Release,
	DrMdoCtlSeamFlag_ShadowCacheReset,
	DrMdoCtlSeamFlag_ReleasePendingEven,
	DrMdoCtlSeamFlag_ReleasePendingOdd,
	DrMdoCtlSeamFlag_COUNT,
};

MM_ENUM_BITMAP(DrMdoCtlSeamFlag, DrMdoCtlSeamFlags);

class DrMdoCtlSeam : public ml::DrMdoCtlObj
{
public:
	explicit DrMdoCtlSeam(uint8 InViewIndex);
	virtual ~DrMdoCtlSeam() override;
	void Initialize(const void* InBinData, const char* InFilePath);
	void FinalizeSeam();
	void ReleaseResources();
	bool BeginUpdate();
	void EndUpdate();
	void UpdateFirst();
	void UpdateTextures();
	void UpdateGeometry();
	ml::DrMdoSeamTexture* AllocTexture();
	void FreeTexture(ml::DrMdoSeamTexture* InTexture);
	ml::DrMdoSeamTextureList* AllocTextureList();
	void FreeTextureList(ml::DrMdoSeamTextureList* InTextureList);
	ml::DrMdoSeamGeometryList* AllocGeometryList();
	void FreeGeometryList(ml::DrMdoSeamGeometryList* InGeometryList);
	ml::DrMdoPosPartData* GetInstPartData();
	ml::DrMdoSeamEtcPartData* GetEtcPartData();

protected:
	static constexpr uint32 READ_ERROR_MAX = 4;

	const ml::bin::DrMdoCtlSeamData* BinSeamData = nullptr;
	ml::DrMdoSeamTexture* TexturesBuffer = nullptr;
	mm::IntrusiveList<ml::DrMdoSeamTexture> FreeTextures;
	mm::IntrusiveList<ml::DrMdoSeamTexture> ActiveTextures;
	ml::DrMdoSeamTextureList* TextureListsBuffer = nullptr;
	mm::IntrusiveList<ml::DrMdoSeamTextureList> FreeTextureLists;
	mm::IntrusiveList<ml::DrMdoSeamTextureList> ActiveTextureLists;
	ml::DrMdoSeamGeometryList* GeometryListsBuffer = nullptr;
	mm::IntrusiveList<ml::DrMdoSeamGeometryList> FreeGeometryLists;
	mm::IntrusiveList<ml::DrMdoSeamGeometryList> ActiveGeometryLists;
	ml::DrMdoSeamBaseChunk* BaseChunksBuffer = nullptr;
	mm::IntrusiveList<ml::DrMdoSeamBaseChunk> FreeBaseChunks;
	mm::IntrusiveList<ml::DrMdoSeamBaseChunk> ActiveBaseChunks;
	ml::DrMdoSeamLowChunk* LowChunksBuffer = nullptr;
	mm::IntrusiveList<ml::DrMdoSeamLowChunk> FreeLowChunks;
	mm::IntrusiveList<ml::DrMdoSeamLowChunk> ActiveLowChunks;
	ml::DrMdoSeamInstChunk* InstChunksBuffer = nullptr;
	mm::IntrusiveList<ml::DrMdoSeamInstChunk> FreeInstChunks;
	mm::IntrusiveList<ml::DrMdoSeamInstChunk> ActiveInstChunks;
	ml::DrMdoSeamMpfChunk* MpfChunksBuffer = nullptr;
	mm::IntrusiveList<ml::DrMdoSeamMpfChunk> FreeMpfChunks;
	mm::IntrusiveList<ml::DrMdoSeamMpfChunk> ActiveMpfChunks;
	ml::DrMdoSeamEnvChunk* EnvChunksBuffer = nullptr;
	mm::IntrusiveList<ml::DrMdoSeamEnvChunk> FreeEnvChunks;
	mm::IntrusiveList<ml::DrMdoSeamEnvChunk> ActiveEnvChunks;
	ml::DrMdoSeamLightChunk* LightChunksBuffer = nullptr;
	mm::IntrusiveList<ml::DrMdoSeamLightChunk> FreeLightChunks;
	mm::IntrusiveList<ml::DrMdoSeamLightChunk> ActiveLightChunks;
	mm::Bitmap32 LoadedBaseChunksBitmap;
	mm::Bitmap32 RenderedBaseChunksBitmap;
	mm::Bitmap32 LoadedLowChunksBitmap;
	mm::Bitmap32 LoadedInstChunksBitmap;
	mm::Bitmap32 LoadedMpfChunksBitmap;
	mm::Bitmap32 LoadedEnvChunksBitmap;
	mm::Bitmap32 LoadedLightChunksBitmap;
	uint32 LoadedBaseChunkCount = 0;
	uint32 LoadedLowChunkCount = 0;
	uint32 LoadedInstChunkCount = 0;
	uint32 LoadedMpfChunkCount = 0;
	uint32 LoadedEnvChunkCount = 0;
	uint32 LoadedLightChunkCount = 0;
	uint32 GeometryListResourceCount = 0;
	uint32 TextureResourceCount = 0;
	uint32 TextureListResourceCount = 0;
	uint32 BaseResourceCount = 0;
	uint32 LowResourceCount = 0;
	uint32 InstResourceCount = 0;
	uint32 MpfResourceCount = 0;
	uint32 EnvResourceCount = 0;
	uint32 LightResourceCount = 0;
	uint16* GeometryListResourceTable = nullptr;
	uint16* TextureResourceTable = nullptr;
	uint16* TextureListResourceTable = nullptr;
	grlib::Buffer3* ModelUniformBlock = nullptr;
	uint16 ReadSafeFrameCounter = 0;
	float ReadTimeoutElapsed = 0.0f;
	uint16 RenderReadSafeFrameCounter = 0;
	float RenderReadTimeoutElapsed = 0.0f;
	uint16 ReleaseFrameCounter = 0;
	uint16 InitialFrameCounter = 0;
	float ReadErrorWaitRemaining = 0.0f;
	float HighResTextureReadSkipRemaining = 0.0f;
	float CameraPosResetElapsed = 0.0f;
	ml::DrMdoCtlSeamFlags SeamFlags;
	ml::DrMdoZSortObjSeam* SortObj = nullptr;
	ml::DrMdoZSortObjSeamEnv* EnvSortObj = nullptr;
	ml::DrEnvLightPack* EnvLightPack = nullptr;
	ml::DrEnvVolumePack* EnvVolumePack = nullptr;
	ml::DrCalcClipVolumeList* ClipVolumeList = nullptr;
	ml::DrCalcClipPlaneList* ClipPlaneList = nullptr;
	cloud::ModelData* CloudModelData = nullptr;
	mm::InlineVector<ml::DrGlobalIBLPack*, 32> GlobalIBLPacks;
	ml::DrMdoSeamLodFadeInstanceManager* LodFadeInstanceManager = nullptr;
	ml::DrMdoPosPartData InstPartData;
	ml::DrMdoSeamEtcPartData EtcPartData;
	ml::DrMdoSeamChildModelData* ChildModelData = nullptr;
	const ml::bin::DrMdoSeamIBLPackData* BinIBLPackData = nullptr;
	uint32 LightEnvPackGroup = 1;
	uint32 ActiveReadTypeBitmap = 0;
	uint64 BaseShadowCacheTileBitmap = 0;
	uint64 InstShadowCacheTileBitmap = 0;
	uint16 BaseShadowCacheReadUpdateFrameCounter = 0;
	uint16 BaseShadowCacheReadUpdateTileId = 0;
	uint16 InstShadowCacheReadUpdateFrameCounter = 0;
	uint16 InstShadowCacheReadUpdateTileId = 0;
	bool bShadowCacheModelRegistered = false;
	bool bMpfModelRegistered = false;
	uint16 ReadErrorIndex = 0;
	ml::DrMdoSeamReadType ReadErrorTypes[READ_ERROR_MAX];
	uint32 ReadErrorSizes[READ_ERROR_MAX];
	ml::DrMdoSeamReadFileManager ReadFileManager;
	ml::DrMdoSeamReadManager ReadManager;
	ml::DrMdoSeamReadMemManager ReadMemManager;
	mm::InlineVector<ml::DrMdoSeamReadActive, ml::SEAM_READ_MAX> ActiveReads;
	void* SeamWorkBuffer = nullptr;
	mm::Str128 StreamingFilePath;
};

MM_NAMESPACE_END()
