#include "DrMdoSeamReadManager.h"

#include "DeviceFile.h"
#include "DrMdoCtlSeamBinary.h"

void ml::DrMdoSeamReadManager::Reserve(mm::PackedBufferBuilder& InBuilder, const ml::bin::DrMdoCtlSeamData* InBinSeamData)
{
	mm::Bitmap32::Reserve(InBuilder, InBinSeamData->BaseGeometryListResourceCount);
	mm::Bitmap32::Reserve(InBuilder, InBinSeamData->GeometryListResourceCount);
	mm::Bitmap32::Reserve(InBuilder, InBinSeamData->TextureResourceCount);
	mm::Bitmap32::Reserve(InBuilder, InBinSeamData->InstInstanceListResourceCount);
	mm::Bitmap32::Reserve(InBuilder, InBinSeamData->MpfInstanceListResourceCount);
	mm::Bitmap32::Reserve(InBuilder, InBinSeamData->MpfPoliListResourceCount);
}

ml::DrMdoSeamReadManager::DrMdoSeamReadManager()
{
}

ml::DrMdoSeamReadManager::~DrMdoSeamReadManager()
{
}

void ml::DrMdoSeamReadManager::Initialize(mm::PackedBufferBuilder& InBuilder, const ml::bin::DrMdoCtlSeamData* InBinSeamData)
{
	RequestedBaseGeometryListBitmap.Initialize(InBuilder, InBinSeamData->BaseGeometryListResourceCount);
	RequestedGeometryListBitmap.Initialize(InBuilder, InBinSeamData->GeometryListResourceCount);
	RequestedMidResTextureBitmap.Initialize(InBuilder, InBinSeamData->TextureResourceCount);
	RequestedInstInstanceListBitmap.Initialize(InBuilder, InBinSeamData->InstInstanceListResourceCount);
	RequestedMpfInstanceListBitmap.Initialize(InBuilder, InBinSeamData->MpfInstanceListResourceCount);
	RequestedMpfPoliListBitmap.Initialize(InBuilder, InBinSeamData->MpfPoliListResourceCount);
}

void ml::DrMdoSeamReadManager::BeginUpdate()
{
	RequestedBaseChunkIndices.Clear();

	RequestedLowChunkIndices.Clear();

	RequestedInstChunkIndices.Clear();

	RequestedMpfChunkIndices.Clear();

	RequestedEnvChunkIndices.Clear();

	RequestedBaseGeometryLists.Clear();
	RequestedBaseGeometryListIndexMin = NO_INDEX;
	RequestedBaseGeometryListIndexMax = 0;
	RequestedBaseGeometryListBitmap.Clear();

	RequestedGeometryListIndexMin = NO_INDEX;
	RequestedGeometryListIndexMax = 0;
	RequestedGeometryListBitmap.Clear();

	RequestedMidResTextureIndexMin = NO_INDEX;
	RequestedMidResTextureIndexMax = 0;
	RequestedMidResTextureBitmap.Clear();

	RequestedHighResTextureIndices.Clear();

	RequestedTextureListIndices.Clear();

	RequestedInstInstanceLists.Clear();
	RequestedInstInstanceListIndexMin = NO_INDEX;
	RequestedInstInstanceListIndexMax = 0;
	RequestedInstInstanceListBitmap.Clear();

	RequestedMpfInstanceLists.Clear();
	RequestedMpfInstanceListIndexMin = NO_INDEX;
	RequestedMpfInstanceListIndexMax = 0;
	RequestedMpfInstanceListBitmap.Clear();

	RequestedMpfPoliLists.Clear();
	RequestedMpfPoliListIndexMin = NO_INDEX;
	RequestedMpfPoliListIndexMax = 0;
	RequestedMpfPoliListBitmap.Clear();

	RequestedLightChunkIndices.Clear();

	ExtraReadPos.Clear();
}

void ml::DrMdoSeamReadManager::EndUpdate(ml::DrMdoSeamReadPending* OutPendingReads, uint32& OutPendingReadCount, bool& bOutRead, bool& bOutRenderRead, ml::DrMdoSeamReadLevel InReadLevel, const ml::DrMdoSeamReadActive* InActiveReads, uint32 InActiveReadCount)
{
	bool LevelUses[ml::DrMdoSeamReadLevel_COUNT] = {};

	LevelUses[ml::DrMdoSeamReadLevel_Base] |= not RequestedBaseChunkIndices.IsEmpty();
	LevelUses[ml::DrMdoSeamReadLevel_Base] |= not RequestedLowChunkIndices.IsEmpty();
	LevelUses[ml::DrMdoSeamReadLevel_Base] |= not RequestedInstChunkIndices.IsEmpty();
	LevelUses[ml::DrMdoSeamReadLevel_Base] |= not RequestedMpfChunkIndices.IsEmpty();
	LevelUses[ml::DrMdoSeamReadLevel_Base] |= not RequestedEnvChunkIndices.IsEmpty();
	LevelUses[ml::DrMdoSeamReadLevel_Base] |= RequestedBaseGeometryListIndexMin != NO_INDEX;
	LevelUses[ml::DrMdoSeamReadLevel_Base] |= RequestedInstInstanceListIndexMin != NO_INDEX;
	LevelUses[ml::DrMdoSeamReadLevel_Base] |= RequestedMpfInstanceListIndexMin != NO_INDEX;
	LevelUses[ml::DrMdoSeamReadLevel_Base] |= RequestedMpfPoliListIndexMin != NO_INDEX;
	LevelUses[ml::DrMdoSeamReadLevel_Base] |= not RequestedLightChunkIndices.IsEmpty();
	LevelUses[ml::DrMdoSeamReadLevel_GeometryLists] |= RequestedGeometryListIndexMin != NO_INDEX;
	LevelUses[ml::DrMdoSeamReadLevel_TextureLists] |= not RequestedTextureListIndices.IsEmpty();
	LevelUses[ml::DrMdoSeamReadLevel_MidResTextures] |= RequestedMidResTextureIndexMin != NO_INDEX;

	bOutRead = false;
	bOutRenderRead = false;

	for (uint32 i = 0; i < ml::DrMdoSeamReadLevel_COUNT; ++i)
	{
		if (LevelUses[i])
		{
			if (i <= InReadLevel)
			{
				bOutRead = true;
			}

			bOutRenderRead = true;
		}
	}

	OutPendingReadCount = 0;

	uint32 PendingReadMax = ml::SEAM_READ_MAX - InActiveReadCount;

	if (OutPendingReadCount >= PendingReadMax)
	{
		return;
	}

	auto HasActiveRead = [InActiveReads, InActiveReadCount](ml::DrMdoSeamReadType InResourceType, uint16 InResourceIndex)
	{
		for (uint32 i = 0; i < InActiveReadCount; ++i)
		{
			if (InActiveReads[i].ResourceType == InResourceType and InActiveReads[i].ResourceIndex == InResourceIndex)
			{
				return true;
			}
		}

		return false;
	};

	auto AddPendingRead = [OutPendingReads, &OutPendingReadCount](ml::DrMdoSeamReadType InResourceType, uint16 InResourceIndex, void* InOwner = nullptr)
	{
		ml::DrMdoSeamReadPending& Read = OutPendingReads[OutPendingReadCount++];

		Read.ResourceType = InResourceType;
		Read.ResourceIndex = InResourceIndex;
		Read.Owner = InOwner;

		return Read;
	};

	int32 NewActiveReadCount = 0;

	if (not RequestedEnvChunkIndices.IsEmpty())
	{
		for (uint32 i = 0; i < RequestedEnvChunkIndices.GetSize(); ++i)
		{
			if (not HasActiveRead(ml::DrMdoSeamReadType_EnvChunk, RequestedEnvChunkIndices[i]))
			{
				AddPendingRead(ml::DrMdoSeamReadType_EnvChunk, RequestedEnvChunkIndices[i]);
			}

			NewActiveReadCount++;

			if (OutPendingReadCount >= PendingReadMax)
			{
				return;
			}
		}
	}

	if (not RequestedBaseChunkIndices.IsEmpty())
	{
		for (uint32 i = 0; i < RequestedBaseChunkIndices.GetSize(); ++i)
		{
			if (not HasActiveRead(ml::DrMdoSeamReadType_BaseChunk, RequestedBaseChunkIndices[i]))
			{
				AddPendingRead(ml::DrMdoSeamReadType_BaseChunk, RequestedBaseChunkIndices[i]);
			}

			NewActiveReadCount++;

			if (OutPendingReadCount >= PendingReadMax)
			{
				return;
			}
		}

		if (NewActiveReadCount > 1)
		{
			return;
		}
	}

	if (not RequestedInstChunkIndices.IsEmpty())
	{
		for (uint32 i = 0; i < RequestedInstChunkIndices.GetSize(); ++i)
		{
			if (not HasActiveRead(ml::DrMdoSeamReadType_InstChunk, RequestedInstChunkIndices[i]))
			{
				AddPendingRead(ml::DrMdoSeamReadType_InstChunk, RequestedInstChunkIndices[i]);
			}

			NewActiveReadCount++;

			if (OutPendingReadCount >= PendingReadMax)
			{
				return;
			}
		}

		if (NewActiveReadCount > 1)
		{
			return;
		}
	}

	if (not RequestedLowChunkIndices.IsEmpty())
	{
		for (uint32 i = 0; i < RequestedLowChunkIndices.GetSize(); ++i)
		{
			if (not HasActiveRead(ml::DrMdoSeamReadType_LowChunk, RequestedLowChunkIndices[i]))
			{
				AddPendingRead(ml::DrMdoSeamReadType_LowChunk, RequestedLowChunkIndices[i]);
			}

			NewActiveReadCount++;

			if (OutPendingReadCount >= PendingReadMax)
			{
				return;
			}
		}

		if (NewActiveReadCount > 1)
		{
			return;
		}
	}

	if (not RequestedMpfChunkIndices.IsEmpty())
	{
		for (uint32 i = 0; i < RequestedMpfChunkIndices.GetSize(); ++i)
		{
			if (not HasActiveRead(ml::DrMdoSeamReadType_MpfChunk, RequestedMpfChunkIndices[i]))
			{
				AddPendingRead(ml::DrMdoSeamReadType_MpfChunk, RequestedMpfChunkIndices[i]);
			}

			NewActiveReadCount++;

			if (OutPendingReadCount >= PendingReadMax)
			{
				return;
			}
		}

		if (NewActiveReadCount > 1)
		{
			return;
		}
	}

	if (not RequestedLightChunkIndices.IsEmpty())
	{
		for (uint32 i = 0; i < RequestedLightChunkIndices.GetSize(); ++i)
		{
			if (not HasActiveRead(ml::DrMdoSeamReadType_LightChunk, RequestedLightChunkIndices[i]))
			{
				AddPendingRead(ml::DrMdoSeamReadType_LightChunk, RequestedLightChunkIndices[i]);
			}

			NewActiveReadCount++;

			if (OutPendingReadCount >= PendingReadMax)
			{
				return;
			}
		}

		if (NewActiveReadCount > 1)
		{
			return;
		}
	}

	if (not RequestedTextureListIndices.IsEmpty())
	{
		for (uint32 i = 0; i < RequestedTextureListIndices.GetSize(); ++i)
		{
			if (not HasActiveRead(ml::DrMdoSeamReadType_TextureList, RequestedTextureListIndices[i]))
			{
				AddPendingRead(ml::DrMdoSeamReadType_TextureList, RequestedTextureListIndices[i]);
			}

			NewActiveReadCount++;

			if (OutPendingReadCount >= PendingReadMax)
			{
				return;
			}
		}

		if (NewActiveReadCount > 2)
		{
			return;
		}
	}

	if (RequestedBaseGeometryListIndexMin != NO_INDEX)
	{
		for (uint32 i = RequestedBaseGeometryListIndexMin; i <= RequestedBaseGeometryListIndexMax; ++i)
		{
			if (RequestedBaseGeometryListBitmap.Test(i))
			{
				if (not HasActiveRead(ml::DrMdoSeamReadType_BaseGeometryList, i))
				{
					void* RequestOwner = nullptr;

					for (const ml::DrMdoSeamReadBaseSubRequest& Request : RequestedBaseGeometryLists)
					{
						if (mm::Math::IsWithin(i, Request.IndexMin, Request.IndexMax))
						{
							RequestOwner = Request.BaseChunk;

							break;
						}
					}

					if (RequestOwner)
					{
						AddPendingRead(ml::DrMdoSeamReadType_BaseGeometryList, i, RequestOwner);
					}
				}

				NewActiveReadCount++;

				if (OutPendingReadCount >= PendingReadMax)
				{
					return;
				}
			}
		}

		if (NewActiveReadCount > 3)
		{
			return;
		}
	}

	if (RequestedInstInstanceListIndexMin != NO_INDEX)
	{
		for (uint32 i = RequestedInstInstanceListIndexMin; i <= RequestedInstInstanceListIndexMax; ++i)
		{
			if (RequestedInstInstanceListBitmap.Test(i))
			{
				if (not HasActiveRead(ml::DrMdoSeamReadType_InstInstanceList, i))
				{
					void* RequestOwner = nullptr;

					for (const ml::DrMdoSeamReadInstSubRequest& Request : RequestedInstInstanceLists)
					{
						if (mm::Math::IsWithin(i, Request.IndexMin, Request.IndexMax))
						{
							RequestOwner = Request.InstChunk;

							break;
						}
					}

					if (RequestOwner)
					{
						AddPendingRead(ml::DrMdoSeamReadType_InstInstanceList, i, RequestOwner);
					}
				}

				NewActiveReadCount++;

				if (OutPendingReadCount >= PendingReadMax)
				{
					return;
				}
			}
		}
	}

	if (RequestedMpfPoliListIndexMin != NO_INDEX)
	{
		for (uint32 i = RequestedMpfPoliListIndexMin; i <= RequestedMpfPoliListIndexMax; ++i)
		{
			if (RequestedMpfPoliListBitmap.Test(i))
			{
				if (not HasActiveRead(ml::DrMdoSeamReadType_MpfPoliList, i))
				{
					void* RequestOwner = nullptr;

					for (const ml::DrMdoSeamReadMpfSubRequest& Request : RequestedMpfPoliLists)
					{
						if (mm::Math::IsWithin(i, Request.IndexMin, Request.IndexMax))
						{
							RequestOwner = Request.MpfChunk;

							break;
						}
					}

					if (RequestOwner)
					{
						AddPendingRead(ml::DrMdoSeamReadType_MpfPoliList, i, RequestOwner);
					}
				}

				NewActiveReadCount++;

				if (OutPendingReadCount >= PendingReadMax)
				{
					return;
				}
			}
		}
	}

	if (RequestedMpfInstanceListIndexMin != NO_INDEX)
	{
		for (uint32 i = RequestedMpfInstanceListIndexMin; i <= RequestedMpfInstanceListIndexMax; ++i)
		{
			if (RequestedMpfInstanceListBitmap.Test(i))
			{
				if (not HasActiveRead(ml::DrMdoSeamReadType_MpfInstanceList, i))
				{
					void* RequestOwner = nullptr;

					for (const ml::DrMdoSeamReadMpfSubRequest& Request : RequestedMpfInstanceLists)
					{
						if (mm::Math::IsWithin(i, Request.IndexMin, Request.IndexMax))
						{
							RequestOwner = Request.MpfChunk;

							break;
						}
					}

					if (RequestOwner)
					{
						AddPendingRead(ml::DrMdoSeamReadType_MpfInstanceList, i, RequestOwner);
					}
				}

				NewActiveReadCount++;

				if (OutPendingReadCount >= PendingReadMax)
				{
					return;
				}
			}
		}
	}

	if (RequestedGeometryListIndexMin != NO_INDEX)
	{
		for (uint32 i = RequestedGeometryListIndexMin; i <= RequestedGeometryListIndexMax; ++i)
		{
			if (RequestedGeometryListBitmap.Test(i))
			{
				if (not HasActiveRead(ml::DrMdoSeamReadType_GeometryList, i))
				{
					AddPendingRead(ml::DrMdoSeamReadType_GeometryList, i);
				}

				NewActiveReadCount++;

				if (OutPendingReadCount >= PendingReadMax)
				{
					return;
				}
			}
		}
	}

	if (RequestedMidResTextureIndexMin != NO_INDEX)
	{
		for (uint32 i = RequestedMidResTextureIndexMin; i <= RequestedMidResTextureIndexMax; ++i)
		{
			if (RequestedMidResTextureBitmap.Test(i))
			{
				if (not HasActiveRead(ml::DrMdoSeamReadType_MidResTexture, i))
				{
					AddPendingRead(ml::DrMdoSeamReadType_MidResTexture, i);
				}

				NewActiveReadCount++;

				if (OutPendingReadCount >= PendingReadMax)
				{
					return;
				}
			}
		}
	}

	if (OutPendingReadCount)
	{
		return;
	}

	for (uint32 i = 0; i < InActiveReadCount; ++i)
	{
		if (InActiveReads[i].ResourceType != ml::DrMdoSeamReadType_HighResTexture)
		{
			return;
		}
	}

	if (not RequestedHighResTextureIndices.IsEmpty())
	{
		for (uint32 i = 0; i < RequestedHighResTextureIndices.GetSize(); ++i)
		{
			if (not HasActiveRead(ml::DrMdoSeamReadType_HighResTexture, RequestedHighResTextureIndices[i]))
			{
				AddPendingRead(ml::DrMdoSeamReadType_HighResTexture, RequestedHighResTextureIndices[i]);
			}

			NewActiveReadCount++;

			if (OutPendingReadCount >= PendingReadMax)
			{
				return;
			}
		}
	}
}

void ml::DrMdoSeamReadManager::ClearHighResTextureReadRequests()
{
	RequestedHighResTextureIndices.Clear();
}

void ml::DrMdoSeamReadManager::SetReadPos(const mm::Vec3& InReadPos)
{
	ReadPos = InReadPos;
}

void ml::DrMdoSeamReadManager::AddExtraReadPos(const mm::Vec3& InReadPos)
{
	ExtraReadPos.Add(InReadPos);
}

mm::Vec3 ml::DrMdoSeamReadManager::GetReadPos() const
{
	return ReadPos;
}

mm::Vec3 ml::DrMdoSeamReadManager::GetReadPos(uint32 InIndex) const
{
	if (InIndex == 0)
	{
		return ReadPos;
	}
	else
	{
		return ExtraReadPos[InIndex - 1];
	}
}

uint32 ml::DrMdoSeamReadManager::GetReadPosCount() const
{
	return ExtraReadPos.GetSize() + 1;
}

mm::Vec3 ml::DrMdoSeamReadManager::GetExtraReadPos(uint32 InIndex) const
{
	return ExtraReadPos[InIndex];
}

uint32 ml::DrMdoSeamReadManager::GetExtraReadPosCount() const
{
	return ExtraReadPos.GetSize();
}

bool ml::DrMdoSeamReadManager::IsReadPosInRange(const mm::Vec3& InPosition, float InDistance) const
{
	if (mm::Vec3::Distance(ReadPos, InPosition) <= InDistance)
	{
		return true;
	}

	for (uint32 i = 0; i < ExtraReadPos.GetSize(); ++i)
	{
		if (mm::Vec3::Distance(ExtraReadPos[i], InPosition) <= InDistance)
		{
			return true;
		}
	}

	return false;
}

bool ml::DrMdoSeamReadManager::IsReadPosInBounds(const mm::Vec3& InBoundsMin, const mm::Vec3& InBoundsMax, float InDistance) const
{
	if (mm::Vec3::IsWithin(ReadPos, InBoundsMin, InBoundsMax, InDistance))
	{
		return true;
	}

	for (uint32 i = 0; i < ExtraReadPos.GetSize(); ++i)
	{
		if (mm::Vec3::IsWithin(ExtraReadPos[i], InBoundsMin, InBoundsMax, InDistance))
		{
			return true;
		}
	}

	return false;
}

void ml::DrMdoSeamReadManager::RequestRead_BaseChunk(uint16 InIndex)
{
	if (RequestedBaseChunkIndices.IsFull())
	{
		return;
	}

	RequestedBaseChunkIndices.Add(InIndex);
}

void ml::DrMdoSeamReadManager::RequestRead_LowChunk(uint16 InIndex)
{
	if (RequestedLowChunkIndices.IsFull())
	{
		return;
	}

	RequestedLowChunkIndices.Add(InIndex);
}

void ml::DrMdoSeamReadManager::RequestRead_InstChunk(uint16 InIndex)
{
	if (RequestedInstChunkIndices.IsFull())
	{
		return;
	}

	RequestedInstChunkIndices.Add(InIndex);
}

void ml::DrMdoSeamReadManager::RequestRead_MpfChunk(uint16 InIndex)
{
	if (RequestedMpfChunkIndices.IsFull())
	{
		return;
	}

	RequestedMpfChunkIndices.Add(InIndex);
}

void ml::DrMdoSeamReadManager::RequestRead_EnvChunk(uint32 InIndex)
{
	if (RequestedEnvChunkIndices.IsFull())
	{
		return;
	}

	RequestedEnvChunkIndices.Add(InIndex);
}

void ml::DrMdoSeamReadManager::RequestRead_BaseGeometryList(uint16 InIndex, ml::DrMdoSeamBaseChunk* InBaseChunk)
{
	RequestedBaseGeometryListBitmap.Set(InIndex);
	RequestedBaseGeometryListIndexMin = mm::Math::Min(RequestedBaseGeometryListIndexMin, InIndex);
	RequestedBaseGeometryListIndexMax = mm::Math::Max(RequestedBaseGeometryListIndexMax, InIndex);

	for (ml::DrMdoSeamReadBaseSubRequest& Request : RequestedBaseGeometryLists)
	{
		if (Request.BaseChunk == InBaseChunk)
		{
			Request.IndexMin = mm::Math::Min(Request.IndexMin, InIndex);
			Request.IndexMax = mm::Math::Max(Request.IndexMax, InIndex);

			return;
		}
	}

	if (RequestedBaseGeometryLists.IsFull())
	{
		return;
	}

	ml::DrMdoSeamReadBaseSubRequest& Request = RequestedBaseGeometryLists.Add();

	Request.BaseChunk = InBaseChunk;
	Request.IndexMin = InIndex;
	Request.IndexMax = InIndex;
}

void ml::DrMdoSeamReadManager::RequestRead_GeometryList(uint16 InIndex)
{
	RequestedGeometryListBitmap.Set(InIndex);
	RequestedGeometryListIndexMin = mm::Math::Min(RequestedGeometryListIndexMin, InIndex);
	RequestedGeometryListIndexMax = mm::Math::Max(RequestedGeometryListIndexMax, InIndex);
}

void ml::DrMdoSeamReadManager::RequestRead_MidResTexture(uint16 InIndex)
{
	RequestedMidResTextureBitmap.Set(InIndex);
	RequestedMidResTextureIndexMin = mm::Math::Min(RequestedMidResTextureIndexMin, InIndex);
	RequestedMidResTextureIndexMax = mm::Math::Max(RequestedMidResTextureIndexMax, InIndex);
}

void ml::DrMdoSeamReadManager::RequestRead_HighResTexture(uint16 InIndex)
{
	if (RequestedHighResTextureIndices.IsFull())
	{
		return;
	}

	for (uint16 Index : RequestedHighResTextureIndices)
	{
		if (Index == InIndex)
		{
			return;
		}
	}

	RequestedHighResTextureIndices.Add(InIndex);
}

void ml::DrMdoSeamReadManager::RequestRead_TextureList(uint16 InIndex)
{
	if (RequestedTextureListIndices.IsFull())
	{
		return;
	}

	for (uint16 Index : RequestedTextureListIndices)
	{
		if (Index == InIndex)
		{
			return;
		}
	}

	RequestedTextureListIndices.Add(InIndex);
}

void ml::DrMdoSeamReadManager::RequestRead_InstInstanceList(uint16 InIndex, ml::DrMdoSeamInstChunk* InInstChunk)
{
	RequestedInstInstanceListBitmap.Set(InIndex);
	RequestedInstInstanceListIndexMin = mm::Math::Min(RequestedInstInstanceListIndexMin, InIndex);
	RequestedInstInstanceListIndexMax = mm::Math::Max(RequestedInstInstanceListIndexMax, InIndex);

	for (ml::DrMdoSeamReadInstSubRequest& Request : RequestedInstInstanceLists)
	{
		if (Request.InstChunk == InInstChunk)
		{
			Request.IndexMin = mm::Math::Min(Request.IndexMin, InIndex);
			Request.IndexMax = mm::Math::Max(Request.IndexMax, InIndex);

			return;
		}
	}

	if (RequestedInstInstanceLists.IsFull())
	{
		return;
	}

	ml::DrMdoSeamReadInstSubRequest& Request = RequestedInstInstanceLists.Add();

	Request.InstChunk = InInstChunk;
	Request.IndexMin = InIndex;
	Request.IndexMax = InIndex;
}

void ml::DrMdoSeamReadManager::RequestRead_MpfInstanceList(uint16 InIndex, ml::DrMdoSeamMpfChunk* InMpfChunk)
{
	RequestedMpfInstanceListBitmap.Set(InIndex);
	RequestedMpfInstanceListIndexMin = mm::Math::Min(RequestedMpfInstanceListIndexMin, InIndex);
	RequestedMpfInstanceListIndexMax = mm::Math::Max(RequestedMpfInstanceListIndexMax, InIndex);

	for (ml::DrMdoSeamReadMpfSubRequest& Request : RequestedMpfInstanceLists)
	{
		if (Request.MpfChunk == InMpfChunk)
		{
			Request.IndexMin = mm::Math::Min(Request.IndexMin, InIndex);
			Request.IndexMax = mm::Math::Max(Request.IndexMax, InIndex);

			return;
		}
	}

	if (RequestedMpfInstanceLists.IsFull())
	{
		return;
	}

	ml::DrMdoSeamReadMpfSubRequest& Request = RequestedMpfInstanceLists.Add();

	Request.MpfChunk = InMpfChunk;
	Request.IndexMin = InIndex;
	Request.IndexMax = InIndex;
}

void ml::DrMdoSeamReadManager::RequestRead_MpfPoliList(uint16 InIndex, ml::DrMdoSeamMpfChunk* InMpfChunk)
{
	RequestedMpfPoliListBitmap.Set(InIndex);
	RequestedMpfPoliListIndexMin = mm::Math::Min(RequestedMpfPoliListIndexMin, InIndex);
	RequestedMpfPoliListIndexMax = mm::Math::Max(RequestedMpfPoliListIndexMax, InIndex);

	for (ml::DrMdoSeamReadMpfSubRequest& Request : RequestedMpfPoliLists)
	{
		if (Request.MpfChunk == InMpfChunk)
		{
			Request.IndexMin = mm::Math::Min(Request.IndexMin, InIndex);
			Request.IndexMax = mm::Math::Max(Request.IndexMax, InIndex);

			return;
		}
	}

	if (RequestedMpfPoliLists.IsFull())
	{
		return;
	}

	ml::DrMdoSeamReadMpfSubRequest& Request = RequestedMpfPoliLists.Add();

	Request.MpfChunk = InMpfChunk;
	Request.IndexMin = InIndex;
	Request.IndexMax = InIndex;
}

void ml::DrMdoSeamReadManager::RequestRead_LightChunk(uint16 InIndex)
{
	if (RequestedLightChunkIndices.IsFull())
	{
		return;
	}

	RequestedLightChunkIndices.Add(InIndex);
}
