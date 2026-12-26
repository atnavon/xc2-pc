#pragma once

#include "navi.h"

#include "Common.h"

#include "ml/IDeviceFileEvent.h"

#include "mm/InlineString.h"

MM_NAMESPACE(navi)

enum ResourceManagerFlag : uint8
{
	ResourceManagerFlag_ReleaseResource,
	ResourceManagerFlag_Active,
	ResourceManagerFlag_Reset,
	ResourceManagerFlag_ResourceSetup,
	ResourceManagerFlag_ExtraRead,
	ResourceManagerFlag_COUNT,
};

MM_ENUM_BITMAP(ResourceManagerFlag, ResourceManagerFlags);

class ResourceManager : public mm::NoCopy, public ml::IDeviceFileEvent
{
public:
	explicit ResourceManager(mm::MemHandle InMemHandle, uint32 InReadBufferSize, uint32 InWorkBufferSize);
	virtual ~ResourceManager() override;
	virtual void IDeviceFileEvent_OnFileEvent(const ml::DeviceFileEventInfo& InInfo) override;
	void Update();
	void Tail(const mm::Vec3& InReadPos, bool bInExtraRead, const mm::Vec3& InExtraReadPos, uint32 InWorldId);
	void SetupResource(const void* InBinData, const char* InPath);
	void ReleaseResource();
	void UpdateNoResource(uint32 InWorldId);
	void UpdateResource(const mm::Vec3& InReadPos, bool bInExtraRead, const mm::Vec3& InExtraReadPos, uint32 InWorldId);
	void UpdateResourceInfo(const mm::Vec3& InReadPos, bool bInExtraRead, const mm::Vec3& InExtraReadPos);
	void UpdateResourceConnect();
	void UpdateResourceConnect(navi::WorldConnect& InWorldConnect, const navi::bin::ConnectionData* InBinConnectData);
	void UpdateResourceTiles();
	void UpdateRead();
	navi::ReadTile* BeginReadTile(const navi::bin::ReadTile* InBinReadTile, uint32 InReadIndex, uint32 InTileIndex);
	void CompleteReadTile(navi::ReadTile& InReadTile);
	void UpdateReadTile(navi::ReadTile& InReadTile);
	void ReleaseReadTile(navi::ReadTile& InReadTile);
	void CleanupReadTile(navi::ReadTile& InReadTile);
	void SetupTile(navi::Tile& InTile, const void* InBinData);
	void CleanupTile(navi::Tile& InTile);
	const navi::World* GetWorld(uint32 InLodIndex) const;
	navi::CalcInfo* GetCalcInfo();
	const navi::ReadInfo* GetReadInfo() const;
	void* GetPathBuffer() const;
	uint32 GetPathBufferSize() const;
	bool IsActive() const;
	bool IsReset() const;

private:
	navi::ResourceManagerFlags Flags;
	ml::DeviceFileHandle* ReadFileHandles[navi::TILE_READ_MAX] = {};
	navi::ReadTile* ActiveReadTiles[navi::TILE_READ_MAX] = {};
	mm::InlineBitmap<navi::TILE_READ_MAX> TileRequestBitmap;
	mm::InlineBitmap<navi::TILE_READ_MAX> TileReadBitmap;
	const navi::bin::Header* BinHeader = nullptr;
	const navi::bin::WorldData* BinActiveWorldData = nullptr;
	const navi::bin::WorldConnectionData* BinActiveConnectionData = nullptr;
	navi::World* Worlds;
	navi::CalcInfo* CalcInfo = nullptr;
	navi::ReadInfo* ReadInfo = nullptr;
	uint32 WorldId = 0;
	navi::ReadMemManager* ReadMemManager = nullptr;
	navi::ReadTile ReadTiles[(navi::TILE_READ_GRID_MAX * navi::TILE_READ_GRID_MAX) + 1];
	navi::ReadTile* FreeReadTiles[(navi::TILE_READ_GRID_MAX * navi::TILE_READ_GRID_MAX) + 1] = {};
	uint32 FreeReadTilesCount = 0;
	void* PathBuffer = nullptr;
	uint32 PathBufferSize = 0;
	mm::Str64 DataPath;
	void* WorkBuffer = nullptr;
	mm::MemHandle MemHandle;
};

MM_NAMESPACE_END()
