#include "ResourceManager.h"

#include "Binary.h"
#include "ReadMemManager.h"
#include "Util.h"

#include "ml/DeviceFile.h"
#include "ml/WorkCpu.h"

#include "mm/PackedBufferBuilder.h"
#include "mm/Path.h"

navi::ResourceManager::ResourceManager(mm::MemHandle InMemHandle, uint32 InReadBufferSize, uint32 InWorkBufferSize)
{
	MemHandle = InMemHandle;

	mm::PackedBufferBuilder Builder;

	Builder.ReserveRaw(InReadBufferSize);
	Builder.ReserveRaw(InWorkBufferSize);

	WorkBuffer = Builder.Allocate(MM_TAG_ALLOC(InMemHandle));

	void* ReadBuffer = Builder.AddRaw(InReadBufferSize);

	ReadMemManager = mm::New<navi::ReadMemManager>(MM_TAG_ALLOC(InMemHandle), ReadBuffer, InReadBufferSize, InMemHandle);

	Worlds = Builder.AddMany<navi::World>(navi::LOD_MAX);
	CalcInfo = Builder.Add<navi::CalcInfo>();
	ReadInfo = Builder.Add<navi::ReadInfo>();

	for (uint32 i = 0; i < navi::LOD_MAX; ++i)
	{
		Worlds[i].ReadInfo = ReadInfo;
	}

	CalcInfo->LargeBitmapSize = 0x3000;
	CalcInfo->SmallBitmapSize = 0x20;
	CalcInfo->CostBufferSize = 0x30000;
	CalcInfo->StackBufferSize = 0x6000;
	CalcInfo->LargeBitmap = mm::Cast<uint32>(Builder.AddRaw(CalcInfo->LargeBitmapSize));
	CalcInfo->SmallBitmap = mm::Cast<uint32>(Builder.AddRaw(CalcInfo->SmallBitmapSize));
	CalcInfo->CostBuffer = mm::Cast<uint16>(Builder.AddRaw(CalcInfo->CostBufferSize));
	CalcInfo->StackBuffer1 = Builder.AddRaw(CalcInfo->StackBufferSize);
	CalcInfo->StackBuffer2 = Builder.AddRaw(CalcInfo->StackBufferSize);

	uint32 RemainingStart = Builder.GetSize();

	PathBuffer = Builder.AddRemaining();

	uint32 RemainingEnd = Builder.GetSize();

	PathBufferSize = RemainingEnd - RemainingStart;
}

navi::ResourceManager::~ResourceManager()
{
	for (uint32 i = 0; i < navi::TILE_READ_MAX; ++i)
	{
		if (ReadFileHandles[i])
		{
			ml::DeviceFile::CancelAsync(ReadFileHandles[i]);
		}
	}

	for (uint32 i = 0; i < mm::CountOf(ReadTiles); ++i)
	{
		if (ReadTiles[i].ReadBuffer)
		{
			ReadMemManager->FreeBufferObject(ReadTiles[i].ReadBuffer);
		}
	}

	mm::Delete(MemHandle, ReadMemManager);
	mm::Free(MemHandle, WorkBuffer);
}

void navi::ResourceManager::IDeviceFileEvent_OnFileEvent(const ml::DeviceFileEventInfo& InInfo)
{
	if (InInfo.Result == ml::DeviceFileResult_ReadSuccess)
	{
		for (uint32 i = 0; i < navi::TILE_READ_MAX; ++i)
		{
			if (InInfo.FileHandle == ReadFileHandles[i])
			{
				TileReadBitmap.Clear(i);
				ReadFileHandles[i] = nullptr;

				break;
			}
		}
	}
}

void navi::ResourceManager::Update()
{
	if (Flags.Test(navi::ResourceManagerFlag_Active))
	{
		UpdateRead();
	}
}

void navi::ResourceManager::Tail(const mm::Vec3& InReadPos, bool bInExtraRead, const mm::Vec3& InExtraReadPos, uint32 InWorldId)
{
	if (not BinHeader or Flags.Test(navi::ResourceManagerFlag_ReleaseResource))
	{
		UpdateNoResource(InWorldId);
	}
	else
	{
		UpdateResource(InReadPos, bInExtraRead, InExtraReadPos, InWorldId);
	}
}

void navi::ResourceManager::SetupResource(const void* InBinData, const char* InPath)
{
	BinHeader = mm::Cast<navi::bin::Header>(InBinData);

	MM_ASSERT(BinHeader->Magic == navi::bin::NVMS_MAGIC);

	if (BinHeader->Version != 0x1013)
	{
		BinHeader = nullptr;

		return;
	}

	DataPath = InPath;

	mm::Path::RemoveExtension(DataPath);

	DataPath.Append(".winvda");

	TileRequestBitmap.Clear();
	TileReadBitmap.Clear();

	Flags.Clear(navi::ResourceManagerFlag_ReleaseResource);
	Flags.Set(navi::ResourceManagerFlag_ResourceSetup);

	BinActiveWorldData = nullptr;
	BinActiveConnectionData = nullptr;

	for (uint32 i = 0; i < mm::CountOf(ReadTiles); ++i)
	{
		ReleaseReadTile(ReadTiles[i]);
	}

	for (uint32 i = 0; i < navi::TILE_READ_MAX; ++i)
	{
		if (ReadFileHandles[i])
		{
			ml::DeviceFile::CancelAsync(ReadFileHandles[i]);

			ReadFileHandles[i] = nullptr;
		}

		if (ActiveReadTiles[i])
		{
			CleanupReadTile(*ActiveReadTiles[i]);

			ActiveReadTiles[i] = nullptr;
		}
	}
}

void navi::ResourceManager::ReleaseResource()
{
	TileRequestBitmap.Clear();
	TileReadBitmap.Clear();

	Flags.Clear(navi::ResourceManagerFlag_Active);
	Flags.Set(navi::ResourceManagerFlag_ResourceSetup);
	Flags.Set(navi::ResourceManagerFlag_ReleaseResource);

	for (uint32 i = 0; i < mm::CountOf(ReadTiles); ++i)
	{
		ReleaseReadTile(ReadTiles[i]);
	}

	for (uint32 i = 0; i < navi::TILE_READ_MAX; ++i)
	{
		if (ReadFileHandles[i])
		{
			ml::DeviceFile::CancelAsync(ReadFileHandles[i]);

			ReadFileHandles[i] = nullptr;
		}

		if (ActiveReadTiles[i])
		{
			CleanupReadTile(*ActiveReadTiles[i]);

			ActiveReadTiles[i] = nullptr;
		}
	}
}

void navi::ResourceManager::UpdateNoResource(uint32 InWorldId)
{
	BinActiveWorldData = nullptr;
	BinActiveConnectionData = nullptr;
	BinHeader = nullptr;

	Flags.Clear(navi::ResourceManagerFlag_ReleaseResource);
	Flags.Clear(navi::ResourceManagerFlag_Active);
	Flags.Clear(navi::ResourceManagerFlag_Reset);
	Flags.Clear(navi::ResourceManagerFlag_ExtraRead);

	if (Flags.Test(navi::ResourceManagerFlag_ResourceSetup))
	{
		Flags.Clear(navi::ResourceManagerFlag_ResourceSetup);
		Flags.Set(navi::ResourceManagerFlag_Reset);
	}

	if (WorldId != InWorldId)
	{
		WorldId = InWorldId;

		Flags.Set(navi::ResourceManagerFlag_Reset);
	}

	if (Flags.Test(navi::ResourceManagerFlag_Reset))
	{
		for (uint32 i = 0; i < mm::CountOf(ReadTiles); ++i)
		{
			ReleaseReadTile(ReadTiles[i]);
		}
	}

	for (uint32 j = 0; j < navi::LOD_MAX; ++j)
	{
		Worlds[j] = navi::World();
		Worlds[j].ReadInfo = ReadInfo;
	}

	FreeReadTilesCount = 0;

	for (uint32 i = 0; i < mm::CountOf(ReadTiles); ++i)
	{
		UpdateReadTile(ReadTiles[i]);
	}
}

void navi::ResourceManager::UpdateResource(const mm::Vec3& InReadPos, bool bInExtraRead, const mm::Vec3& InExtraReadPos, uint32 InWorldId)
{
	for (uint32 i = 0; i < navi::TILE_READ_MAX; ++i)
	{
		if (TileRequestBitmap.Test(i) and not TileReadBitmap.Test(i))
		{
			if (ActiveReadTiles[i])
			{
				CompleteReadTile(*ActiveReadTiles[i]);

				ActiveReadTiles[i] = nullptr;
			}

			TileRequestBitmap.Clear(i);
		}
	}

	Flags.Clear(navi::ResourceManagerFlag_Reset);

	BinActiveWorldData = nullptr;
	BinActiveConnectionData = nullptr;

	if (Flags.Test(navi::ResourceManagerFlag_ResourceSetup))
	{
		Flags.Clear(navi::ResourceManagerFlag_ResourceSetup);
		Flags.Set(navi::ResourceManagerFlag_Reset);
	}

	if (WorldId != InWorldId)
	{
		WorldId = InWorldId;

		Flags.Set(navi::ResourceManagerFlag_Reset);
	}

	uint32 WorldIndex = NO_INDEX;

	for (uint32 i = 0; i < BinHeader->WorldCount; ++i)
	{
		const navi::bin::WorldData* BinWorldData = mm::Mem::Offset<navi::bin::WorldData>(BinHeader, BinHeader->WorldsOffset, i);

		if (BinWorldData->WorldId == InWorldId)
		{
			WorldIndex = i;

			break;
		}
	}

	if (Flags.Test(navi::ResourceManagerFlag_Reset))
	{
		for (uint32 i = 0; i < mm::CountOf(ReadTiles); ++i)
		{
			ReleaseReadTile(ReadTiles[i]);
		}
	}

	for (uint32 j = 0; j < navi::LOD_MAX; ++j)
	{
		Worlds[j] = navi::World();
		Worlds[j].ReadInfo = ReadInfo;
	}

	if (WorldIndex == NO_INDEX)
	{
		Flags.Clear(navi::ResourceManagerFlag_Active);
		Flags.Clear(navi::ResourceManagerFlag_ExtraRead);
		FreeReadTilesCount = 0;

		for (uint32 i = 0; i < mm::CountOf(ReadTiles); ++i)
		{
			UpdateReadTile(ReadTiles[i]);
		}
	}
	else
	{
		BinActiveWorldData = mm::Mem::Offset<navi::bin::WorldData>(BinHeader, BinHeader->WorldsOffset, WorldIndex);

		UpdateResourceInfo(InReadPos, bInExtraRead, InExtraReadPos);

		if (BinHeader->WorldConnectionsOffset)
		{
			BinActiveConnectionData = mm::Mem::Offset<navi::bin::WorldConnectionData>(BinHeader, BinHeader->WorldConnectionsOffset, WorldIndex);

			UpdateResourceConnect();
		}

		ReadInfo->BinWorldData = BinActiveWorldData;

		UpdateResourceTiles();
	}
}

void navi::ResourceManager::UpdateResourceInfo(const mm::Vec3& InReadPos, bool bInExtraRead, const mm::Vec3& InExtraReadPos)
{
	Flags.Set(navi::ResourceManagerFlag_Active);

	ReadInfo->Pos = InReadPos;
	ReadInfo->TileSize = BinActiveWorldData->TileSize;
	ReadInfo->TileSizeRcp = mm::Math::Rcp(ReadInfo->TileSize);

	ReadInfo->ReadGridPos = mm::Vec2i16(mm::Vec2(InReadPos - BinActiveWorldData->BoundsMin) * ReadInfo->TileSizeRcp) - mm::Vec2i16(navi::TILE_READ_GRID_MAX / 2);

	ReadInfo->BoundsMin = mm::Vec2(BinActiveWorldData->BoundsMin) + (mm::Vec2(ReadInfo->ReadGridPos) * ReadInfo->TileSize);
	ReadInfo->BoundsMax = ReadInfo->BoundsMin + mm::Vec2(navi::TILE_READ_GRID_MAX * ReadInfo->TileSize);

	ReadInfo->ReadGridMin = mm::Vec2i16::Max(ReadInfo->ReadGridPos, mm::Vec2i16::Zero);
	ReadInfo->ReadGridMax = mm::Vec2i16::Min(ReadInfo->ReadGridPos + mm::Vec2i16(navi::TILE_READ_GRID_MAX), mm::Vec2i16(BinActiveWorldData->GridSizeX, BinActiveWorldData->GridSizeY));

	FreeReadTilesCount = 0;

	Flags.Clear(navi::ResourceManagerFlag_ExtraRead);

	if (bInExtraRead)
	{
		ReadInfo->AddTileGridPos = mm::Vec2i16(mm::Vec2(InExtraReadPos - BinActiveWorldData->BoundsMin) * ReadInfo->TileSizeRcp);

		if (mm::Vec2i16::IsWithin(ReadInfo->AddTileGridPos, mm::Vec2i16::Zero, mm::Vec2i16(BinActiveWorldData->GridSizeX - 1, BinActiveWorldData->GridSizeY - 1)))
		{
			Flags.Set(navi::ResourceManagerFlag_ExtraRead);
		}
	}

	if (BinActiveWorldData->WaypointDataOffset)
	{
		const navi::bin::WaypointData* BinWaypointData = mm::Mem::Offset<navi::bin::WaypointData>(BinHeader, BinActiveWorldData->WaypointDataOffset);

		for (uint32 i = 0; i < navi::LOD_MAX; ++i)
		{
			Worlds[i].Waypoints.BinData = BinWaypointData;
			Worlds[i].Waypoints.BinWaypointInfos = mm::Mem::Offset<navi::bin::WaypointInfo>(BinWaypointData, BinWaypointData->WaypointInfosOffset);
			Worlds[i].Waypoints.BinLinks = mm::Mem::Offset<navi::bin::WaypointLink>(BinWaypointData, BinWaypointData->LinksOffset[i]);
			Worlds[i].Waypoints.BinTreeNodes = mm::Mem::Offset<navi::bin::WaypointTreeNode>(BinWaypointData, BinWaypointData->TreeNodesOffset);
			Worlds[i].Waypoints.BinTreeIndices = mm::Mem::Offset<uint16>(BinWaypointData, BinWaypointData->TreeIndicesOffset);
		}
	}
}

void navi::ResourceManager::UpdateResourceConnect()
{
	for (uint32 i = 0; i < navi::LOD_MAX; ++i)
	{
		if (BinActiveConnectionData->ConnectionDataOffset[i])
		{
			UpdateResourceConnect(Worlds[i].Connect, mm::Mem::Offset<navi::bin::ConnectionData>(BinHeader, BinActiveConnectionData->ConnectionDataOffset[i]));
		}
	}
}

void navi::ResourceManager::UpdateResourceConnect(navi::WorldConnect& InWorldConnect, const navi::bin::ConnectionData* InBinConnectData)
{
	InWorldConnect.GroupsCount = InBinConnectData->GroupsCount;
	InWorldConnect.BinData = InBinConnectData;
	InWorldConnect.BinTileIndices = mm::Mem::Offset<uint16>(InBinConnectData, InBinConnectData->TileIndicesOffset);
	InWorldConnect.BinTiles = mm::Mem::Offset<navi::bin::ConnectionTile>(InBinConnectData, InBinConnectData->TilesOffset);
	InWorldConnect.BinGroups = mm::Mem::Offset<navi::bin::ConnectionGroup>(InBinConnectData, InBinConnectData->GroupsOffset);
	InWorldConnect.BinConnections = mm::Mem::Offset<navi::bin::Connection>(InBinConnectData, InBinConnectData->ConnectionsOffset);
	InWorldConnect.BinLinks = mm::Mem::Offset<navi::bin::ConnectionLink>(InBinConnectData, InBinConnectData->LinksOffset);
	InWorldConnect.BinConnectionData = mm::Mem::Offset<uint8>(InBinConnectData, InBinConnectData->ConnectionDataOffset);

	if (InBinConnectData->GlobalGroupIdsMax)
	{
		InWorldConnect.BinGlobalGroupIds = mm::Mem::Offset<uint16>(InBinConnectData, InBinConnectData->GlobalGroupIdsOffset);
	}

	if (InBinConnectData->GlobalGroupIdsWithWaypointsMax)
	{
		InWorldConnect.BinGlobalGroupIdsWithWaypoints = mm::Mem::Offset<uint16>(InBinConnectData, InBinConnectData->GlobalGroupIdsWithWaypointsOffset);
	}
}

void navi::ResourceManager::UpdateResourceTiles()
{
	for (uint32 i = 0; i < mm::CountOf(ReadTiles); ++i)
	{
		navi::ReadTile& ReadTile = ReadTiles[i];

		UpdateReadTile(ReadTile);

		if (ReadTile.Flags.Test(navi::ReadTileFlag_Valid))
		{
			if (not ReadTile.Flags.TestAny(navi::ReadTileFlag_Read, navi::ReadTileFlag_Release))
			{
				bool bActive = false;

				for (uint32 j = 0; j < navi::LOD_MAX; ++j)
				{
					if (ReadTile.Lods[j].BinTile)
					{
						mm::Vec2i16 TileGridPos = mm::Vec2i16(ReadTile.Lods[j].BinTile->TileGridX, ReadTile.Lods[j].BinTile->TileGridY);
						mm::Vec2i16 ReadGridPos = TileGridPos - ReadInfo->ReadGridPos;

						if (mm::Vec2i16::IsWithin(ReadGridPos, mm::Vec2i16::Zero, mm::Vec2i16(navi::TILE_READ_GRID_MAX - 1)))
						{
							uint32 ReadIndex = mm::Math::Index2D(ReadGridPos.Y, ReadGridPos.X, navi::TILE_READ_GRID_MAX);

							navi::World& World = Worlds[j];

							World.ReadTileBitmap.Set(ReadIndex);
							World.Tiles[ReadGridPos.X][ReadGridPos.Y] = &ReadTile.Lods[j];
							World.FirstGlobalPoliIndex[ReadGridPos.X][ReadGridPos.Y] = World.GlobalPoliCount;
							World.GlobalPoliCount += ReadTile.Lods[j].BinTile->PolisCount;

							bActive = true;
						}

						if (Flags.Test(navi::ResourceManagerFlag_ExtraRead))
						{
							if (TileGridPos == ReadInfo->AddTileGridPos)
							{
								Worlds[j].AddTile = &ReadTile.Lods[j];

								bActive = true;
							}
						}
					}
				}

				if (bActive)
				{
					ReadTile.Flags.Set(navi::ReadTileFlag_Active);
				}
			}
		}
		else if (not ReadTile.Flags.Test(navi::ReadTileFlag_Read))
		{
			FreeReadTiles[FreeReadTilesCount++] = &ReadTile;
		}
	}
}

void navi::ResourceManager::UpdateRead()
{
	if (not BinActiveWorldData)
	{
		return;
	}

	uint32 FreeReadSlots = 0;

	for (uint32 i = 0; i < navi::TILE_READ_MAX; ++i)
	{
		if (not TileRequestBitmap.Test(i))
		{
			FreeReadSlots++;
		}
	}

	if (not FreeReadSlots)
	{
		return;
	}

	const uint16* BinTileIndices = mm::Mem::Offset<uint16>(BinHeader, BinActiveWorldData->TileIndicesOffset);

	for (uint32 y = 0; y < navi::TILE_READ_GRID_MAX; ++y)
	{
		for (uint32 x = 0; x < navi::TILE_READ_GRID_MAX; ++x)
		{
			if (not Worlds[0].Tiles[x][y])
			{
				mm::Vec2i16 TileGridPos = ReadInfo->ReadGridPos + mm::Vec2i16(x, y);

				if (mm::Vec2i16::IsWithin(TileGridPos, mm::Vec2i16::Zero, mm::Vec2i16(BinActiveWorldData->GridSizeX - 1, BinActiveWorldData->GridSizeY - 1)))
				{
					uint32 TileIndex = mm::Math::Index2D(TileGridPos.Y, TileGridPos.X, BinActiveWorldData->GridSizeX);

					if (BinTileIndices[TileIndex])
					{
						bool bReading = false;
						uint32 FreeReadIndex = NO_INDEX;

						for (uint32 i = 0; i < navi::TILE_READ_MAX; ++i)
						{
							if (ActiveReadTiles[i])
							{
								if (TileIndex == ActiveReadTiles[i]->TileIndex)
								{
									bReading = true;

									break;
								}
							}
							else if (FreeReadIndex == NO_INDEX)
							{
								if (not TileRequestBitmap.Test(i))
								{
									FreeReadIndex = i;
								}
							}
						}

						if (not bReading and FreeReadIndex != NO_INDEX)
						{
							const navi::bin::ReadTile* BinReadTile = mm::Mem::Offset<navi::bin::ReadTile>(BinHeader, BinHeader->ReadTilesOffset, BinTileIndices[TileIndex] - 1);

							ActiveReadTiles[FreeReadIndex] = BeginReadTile(BinReadTile, FreeReadIndex, TileIndex);

							--FreeReadSlots;

							if (not ActiveReadTiles[FreeReadIndex] or not FreeReadSlots)
							{
								return;
							}
						}
					}
				}
			}
		}
	}

	if (Flags.Test(navi::ResourceManagerFlag_ExtraRead))
	{
		if (not Worlds[0].AddTile)
		{
			if (mm::Vec2i16::IsWithin(ReadInfo->AddTileGridPos, mm::Vec2i16::Zero, mm::Vec2i16(BinActiveWorldData->GridSizeX - 1, BinActiveWorldData->GridSizeY - 1)))
			{
				uint32 TileIndex = mm::Math::Index2D(ReadInfo->AddTileGridPos.Y, ReadInfo->AddTileGridPos.X, BinActiveWorldData->GridSizeX);

				if (BinTileIndices[TileIndex])
				{
					bool bReading = false;
					uint32 FreeReadIndex = NO_INDEX;

					for (uint32 i = 0; i < navi::TILE_READ_MAX; ++i)
					{
						if (ActiveReadTiles[i])
						{
							if (TileIndex == ActiveReadTiles[i]->TileIndex)
							{
								bReading = true;

								break;
							}
						}
						else if (FreeReadIndex == NO_INDEX)
						{
							if (not TileRequestBitmap.Test(i))
							{
								FreeReadIndex = i;
							}
						}
					}

					if (not bReading and FreeReadIndex != NO_INDEX)
					{
						const navi::bin::ReadTile* BinReadTile = mm::Mem::Offset<navi::bin::ReadTile>(BinHeader, BinHeader->ReadTilesOffset, BinTileIndices[TileIndex] - 1);

						ActiveReadTiles[FreeReadIndex] = BeginReadTile(BinReadTile, FreeReadIndex, TileIndex);
					}
				}
			}
		}
	}
}

navi::ReadTile* navi::ResourceManager::BeginReadTile(const navi::bin::ReadTile* InBinReadTile, uint32 InReadIndex, uint32 InTileIndex)
{
	if (not FreeReadTilesCount)
	{
		return nullptr;
	}

	navi::ReadBuffer* ReadBuffer = ReadMemManager->GetBufferObject(InBinReadTile->DataSize);

	if (not ReadBuffer)
	{
		return nullptr;
	}

	navi::ReadTile* ReadTile = FreeReadTiles[FreeReadTilesCount - 1];

	ml::DeviceFileReadParams FileReadParams;

	FileReadParams.Buffer = ReadBuffer->Buffer;
	FileReadParams.BufferSize = InBinReadTile->DataSize;
	FileReadParams.ReadOffset = InBinReadTile->DataOffset;
	FileReadParams.ReadSize = InBinReadTile->DataSize;

	ReadFileHandles[InReadIndex] = ml::DeviceFile::ReadAsync(DataPath, FileReadParams, this, ml::FILE_PRIO_MIN + 1);

	ReadTile->ReadBuffer = ReadBuffer;
	ReadTile->BinReadTile = InBinReadTile;
	ReadTile->TileIndex = InTileIndex;
	ReadTile->Flags.Set(navi::ReadTileFlag_Read);

	TileRequestBitmap.Set(InReadIndex);
	TileReadBitmap.Set(InReadIndex);

	--FreeReadTilesCount;

	return ReadTile;
}

void navi::ResourceManager::CompleteReadTile(navi::ReadTile& InReadTile)
{
	if (InReadTile.BinReadTile->Flags & navi::bin::ReadTileFlag_Lod0)
	{
		SetupTile(InReadTile.Lods[0], InReadTile.ReadBuffer->Buffer);

		if (InReadTile.BinReadTile->Flags & navi::bin::ReadTileFlag_Lod1)
		{
			SetupTile(InReadTile.Lods[1], mm::Mem::Offset(InReadTile.ReadBuffer->Buffer, InReadTile.BinReadTile->DataSize - InReadTile.BinReadTile->Lod1DataSize));
		}
	}
	else if (InReadTile.BinReadTile->Flags & navi::bin::ReadTileFlag_Lod1)
	{
		SetupTile(InReadTile.Lods[1], InReadTile.ReadBuffer->Buffer);
	}

	InReadTile.ReleaseFrameCounter = 0;
	InReadTile.ReleaseElapsed = 0.0f;
	InReadTile.Flags.Clear();
	InReadTile.Flags.Set(navi::ReadTileFlag_Valid);
	InReadTile.Flags.Set(navi::ReadTileFlag_Active);
}

void navi::ResourceManager::UpdateReadTile(navi::ReadTile& InReadTile)
{
	if (InReadTile.Flags.Test(navi::ReadTileFlag_Valid))
	{
		if (InReadTile.Flags.Test(navi::ReadTileFlag_Release))
		{
			InReadTile.ReleaseFrameCounter++;

			if (InReadTile.ReleaseFrameCounter >= 4)
			{
				CleanupReadTile(InReadTile);
			}
		}
		else if (InReadTile.Flags.Test(navi::ReadTileFlag_Active))
		{
			InReadTile.ReleaseElapsed = 0.0f;
		}
		else
		{
			InReadTile.ReleaseElapsed += ml::TimeToFrame(ml::WorkCpu::GetFrameElapsedTime());

			if (InReadTile.ReleaseElapsed >= 16.0f)
			{
				InReadTile.Flags.Set(navi::ReadTileFlag_Release);
				InReadTile.ReleaseFrameCounter = 0;
			}
		}

		InReadTile.Flags.Clear(navi::ReadTileFlag_Active);
	}
}

void navi::ResourceManager::ReleaseReadTile(navi::ReadTile& InReadTile)
{
	InReadTile.Flags.Set(navi::ReadTileFlag_Release);
	InReadTile.ReleaseFrameCounter = 0;
}

void navi::ResourceManager::CleanupReadTile(navi::ReadTile& InReadTile)
{
	InReadTile.Flags.Clear();
	InReadTile.ReleaseFrameCounter = 0;
	InReadTile.ReleaseElapsed = 0.0f;

	for (uint32 i = 0; i < navi::LOD_MAX; ++i)
	{
		CleanupTile(InReadTile.Lods[i]);
	}

	if (InReadTile.ReadBuffer)
	{
		ReadMemManager->FreeBufferObject(InReadTile.ReadBuffer);

		InReadTile.ReadBuffer = nullptr;
	}
}

void navi::ResourceManager::SetupTile(navi::Tile& InTile, const void* InBinData)
{
	const navi::bin::Tile* BinTile = mm::Cast<navi::bin::Tile>(InBinData);

	MM_ASSERT(BinTile->Magic == navi::bin::NVPT_MAGIC);

	InTile.BinTile = BinTile;
	InTile.BinPolis = mm::Mem::Offset<navi::bin::Poli>(BinTile, BinTile->PolisOffset);
	InTile.BinPoints = mm::Mem::Offset<navi::bin::Point>(BinTile, BinTile->PointsOffset);
	InTile.BinSlopes = mm::Mem::Offset<navi::bin::Slope>(BinTile, BinTile->SlopesOffset);
	InTile.BinConnectGroupIndices = mm::Mem::Offset<uint8>(BinTile, BinTile->ConnectionGroupIndicesOffset);
	InTile.BinTreeNodes = mm::Mem::Offset<navi::bin::TreeNode>(BinTile, BinTile->TreeNodesOffset);
	InTile.BinTreeIndices = mm::Mem::Offset<uint16>(BinTile, BinTile->TreeIndicesOffset);
	InTile.BinWaypointGroups = mm::Mem::Offset<navi::bin::WaypointGroup>(BinTile, BinTile->WaypointGroupsOffset);
	InTile.BinWaypoints = mm::Mem::Offset<navi::bin::Waypoint>(BinTile, BinTile->WaypointsLinksOffset);
}

void navi::ResourceManager::CleanupTile(navi::Tile& InTile)
{
	InTile.BinTile = nullptr;
}

const navi::World* navi::ResourceManager::GetWorld(uint32 InLodIndex) const
{
	return &Worlds[InLodIndex];
}

navi::CalcInfo* navi::ResourceManager::GetCalcInfo()
{
	return CalcInfo;
}

const navi::ReadInfo* navi::ResourceManager::GetReadInfo() const
{
	return ReadInfo;
}

void* navi::ResourceManager::GetPathBuffer() const
{
	return PathBuffer;
}

uint32 navi::ResourceManager::GetPathBufferSize() const
{
	return PathBufferSize;
}

bool navi::ResourceManager::IsActive() const
{
	return Flags.Test(navi::ResourceManagerFlag_Active);
}

bool navi::ResourceManager::IsReset() const
{
	return Flags.Test(navi::ResourceManagerFlag_Reset);
}
