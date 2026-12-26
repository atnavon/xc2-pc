#pragma once

#include "ml.h"

#include "IDeviceFileEvent.h"

#include "mm/Function.h"
#include "mm/InlineString.h"
#include "mm/IntrusiveList.h"

MM_NAMESPACE(ml)

enum DrStreamingListFlag : uint8
{
	DrStreamingListFlag_Release,
	DrStreamingListFlag_EtcRead,
	DrStreamingListFlag_TexturesRead,
	DrStreamingListFlag_TexturesCreated,
	DrStreamingListFlag_ResourceEtc,
	DrStreamingListFlag_ResourceGeometry,
	DrStreamingListFlag_ResourceShader,
	DrStreamingListFlag_ResourceTextureList,
	DrStreamingListFlag_ResourceMidResTextures,
	DrStreamingListFlag_DataReadFailed,
	DrStreamingListFlag_DataReadPending,
	DrStreamingListFlag_DataReadPendingComplete,
	DrStreamingListFlag_DataReadComplete,
	DrStreamingListFlag_SizeMode,
	DrStreamingListFlag_ResourceHighResTextures,
	DrStreamingListFlag_EtcReadyEven,
	DrStreamingListFlag_EtcReadyOdd,
	DrStreamingListFlag_TexturesReadyEven,
	DrStreamingListFlag_TexturesReadyOdd,
	DrStreamingListFlag_PendingUseModeEven,
	DrStreamingListFlag_PendingUseModeOdd,
	DrStreamingListFlag_FileReadPending,
	DrStreamingListFlag_FileReadError,
	DrStreamingListFlag_PendingReleaseEven,
	DrStreamingListFlag_PendingReleaseOdd,
	DrStreamingListFlag_COUNT,
};

MM_ENUM_BITMAP(DrStreamingListFlag, DrStreamingListFlags);

enum DrStreamingListUseMode : uint32
{
	DrStreamingListUseMode_LowRes,
	DrStreamingListUseMode_MidRes,
	DrStreamingListUseMode_HighRes,
	DrStreamingListUseMode_COUNT,
};

enum DrStreamingListResourceFlag : uint8
{
	DrStreamingListResourceFlag_HighResRead,
	DrStreamingListResourceFlag_HighResPermanent,
	DrStreamingListResourceFlag_HighResReadyEven,
	DrStreamingListResourceFlag_HighResReadyOdd,
	DrStreamingListResourceFlag_HighResEnabled,
	DrStreamingListResourceFlag_COUNT,
};

MM_ENUM_BITMAP(DrStreamingListResourceFlag, DrStreamingListResourceFlags);

struct DrStreamingListResource
{
	const void* Buffer = nullptr;
	uint32 Size = false;
	ml::DrStreamingListResourceFlags Flags;
};

class DrStreamingList : public mm::NoCopy, public ml::IDeviceFileEvent
{
public:
	explicit DrStreamingList(const char* InDataFilePath, uint32 InPathHash);
	explicit DrStreamingList(const char* InDataFilePath, uint32 InPathHash, const ml::bin::DrStreamingData* InBinStreamingData);
	virtual ~DrStreamingList() override;
	virtual void IDeviceFileEvent_OnFileEvent(const ml::DeviceFileEventInfo& InInfo) override;
	void Initialize(const ml::bin::DrStreamingData* InBinStreamingData, bool bInCompleteRead);
	void Finalize();
	void SetData(const ml::bin::DrStreamingData* InBinStreamingData);
	void SetUseMode(ml::DrStreamingListUseMode InUseMode);
	void AddRef();
	void Release();
	void Update();
	void AfterUpdate();
	void UpdateDataRead();
	void UpdateTextures();
	bool IsMatch(const char* InDataFilePath, uint32 InPathHash);
	bool IsRelease() const;
	bool IsPendingRelease() const;
	bool IsUseModeReady(ml::DrStreamingListUseMode InUseMode);
	bool RequiresTextureUpdate() const;
	bool HasEtcResources() const;
	bool HasGeometryResource() const;
	bool HasShadersResource() const;
	bool HasLowResTexturesResource() const;
	bool AreEtcResourcesReady() const;
	bool AreTexturesReady() const;
	const ml::DrStreamingListResource& GetGeometryResource() const;
	const ml::DrStreamingListResource& GetShadersResource() const;
	const ml::DrStreamingListResource& GetLowResTexturesResource() const;
	uint32 GetTextureCount() const;
	grlib::Texture* GetTexture(uint32 InIndex) const;
	void CompleteDataRead();
	bool AsyncUpdate_HeaderReadCheck();
	bool AsyncUpdate_HeaderReadWait();
	bool AsyncUpdate_DataReadWait();
	bool AsyncUpdate_DataReadCompleteWait();
	bool AsyncUpdate_DataReadError();
	bool AsyncUpdate_EtcReadCheck();
	bool AsyncUpdate_EtcReadWait();
	bool AsyncUpdate_EtcReadError();
	bool AsyncUpdate_MidResTextureReadCheck();
	bool AsyncUpdate_MidResTextureReadWait();
	bool AsyncUpdate_MidResTextureReadError();
	bool AsyncUpdate_HighResTextureReadCheck();
	bool AsyncUpdate_HighResTextureReadWait();
	bool AsyncUpdate_HighResTextureReadError();
	bool AsyncUpdate_RetryWait();

private:
	static constexpr float LOW_RES_RELEASE_THRESHOLD = 3600.0f;
	static constexpr float MID_RES_RELEASE_THRESHOLD = 1800.0f;
	static constexpr float HIGH_RES_RELEASE_THRESHOLD = 800.0f;

	MM_INTRUSIVE_LIST_OBJ(ml::DrStreamingList);
	ml::DrStreamingListFlags Flags;
	mm::MemberFunction<bool (ml::DrStreamingList::*)()> UpdateCallback;
	mm::MemberFunction<bool (ml::DrStreamingList::*)()> DataReadCompleteCallback;
	mm::MemberFunction<bool (ml::DrStreamingList::*)()> RetryWaitCallback;
	ml::DrStreamingBuffer* DataBufferObj = nullptr;
	ml::DrStreamingBuffer* ActiveBufferObj = nullptr;
	ml::DrStreamingListResource* Resources = nullptr;
	ml::DrStreamingBuffer* EtcBufferObj = nullptr;
	ml::DrStreamingBuffer* MidResTexturesBufferObj = nullptr;
	ml::DrStreamingBuffer** HighResTexturesBufferObjs = nullptr;
	ml::DrStreamingBlock* BlockInfos = nullptr;
	ml::DrStreamingResource* ResourceInfos = nullptr;
	ml::DeviceFileHandle* ActiveFileReadHandle = nullptr;
	ml::DrStreamingListUseMode UseMode = ml::DrStreamingListUseMode_LowRes;
	ml::DrStreamingListUseMode PendingUseMode_Dbl[2] = {};
	uint16 ResourceCount = 0;
	uint16 EtcResourceCount = 0;
	uint16 TextureCount = 0;
	uint16 EtcBlockIndex = 0;
	uint16 MidResTextureBlockIndex = 0;
	uint16 GeometryResourceIndex = 0;
	uint16 ShadersResourceIndex = 0;
	uint16 LowResTexturesResourceIndex = 0;
	uint16 FirstTextureResourceIndex = 0;
	uint16 LastTextureResourceIndex = 0;
	uint16 ReadHighResTextureResourceIndex = 0;
	int16 RefCount = 1;
	grlib::Texture* Textures = nullptr;
	void* WorkBuffer = nullptr;
	mm::Str256 DataFilePath;
	uint32 PathHash = 0;
	float WaitElapsed = 0.0f;
	uint32 ErrorSize = 0;
	float RetryWaitRemaining = 0.0f;
	float ReleaseElapsed[ml::DrStreamingListUseMode_COUNT] = {};
};

struct DrStreamingResource
{
	ml::bin::DrStreamingResourceType Type;
	uint16 HighResTextureBlockIndexPlusOne;
	uint32 Offset;
	uint32 Size;
};

struct DrStreamingBlock
{
	uint32 Offset;
	uint32 Size;
};

MM_NAMESPACE_END()
