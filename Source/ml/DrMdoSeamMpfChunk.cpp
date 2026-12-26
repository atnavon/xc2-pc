#include "DrMdoSeamMpfChunk.h"

#include "DrCalcViewManager.h"
#include "DrManager.h"
#include "DrMdoCtlMat.h"
#include "DrMdoCtlSeamBinary.h"
#include "DrMdoMpfAutoData.h"
#include "DrMdoMpfBinary.h"
#include "DrMdoMpfInstData.h"
#include "DrMdoMpfRenderData.h"
#include "DrMdoSeamMpfBinary.h"
#include "DrMdoSeamMpfInstanceList.h"
#include "DrMdoSeamReadMemManager.h"
#include "DrPostParams.h"

ml::DrMdoSeamMpfChunk::DrMdoSeamMpfChunk(uint16 InIndex)
	: ml::DrMdoSeamResource(InIndex)
{
}

ml::DrMdoSeamMpfChunk::~DrMdoSeamMpfChunk()
{
	Finalize();
}

void ml::DrMdoSeamMpfChunk::FinalizeResource(ml::DrMdoSeamReadMemManager& InReadMemManager)
{
	if (BinChunk)
	{
		for (uint32 i = 0; i < BinChunk->EtcInstanceListCount; ++i)
		{
			if (InstanceListReadBitmap.Test(i))
			{
				InstanceListBuffer[i].ReleaseReadBuffer(InReadMemManager);
			}
		}
	}

	for (uint32 i = 0; i < PoliListCount; ++i)
	{
		InReadMemManager.FreeBufferObj(PoliListReadBufferObjs[i]);
	}

	Finalize();

	ml::DrMdoSeamResource::FinalizeResource(InReadMemManager);
}

void ml::DrMdoSeamMpfChunk::Initialize(const ml::bin::DrMdoSeamMpfChunk* InBinChunk, ml::DrMdoCtlMatWork* InMatWork, void* InMatWorkBuffer, ml::DrMdoMpfManager* InMpfManager)
{
	Flags.Clear();
	ReleaseElapsed = 0.0f;
	ReleaseFrameCounter = 0;
	InstanceListCount = 0;
	PoliListCount = 0;

	MatWork = InMatWork;
	MatWorkBuffer = InMatWorkBuffer;
	BinChunk = InBinChunk;

	MpfManager = InMpfManager;

	BinMpfData = mm::Mem::Offset<ml::bin::DrMdoMpfData>(InBinChunk, InBinChunk->MpfDataOffset);

	BinObjects = mm::Mem::Offset<ml::bin::DrMdoMpfObject>(BinMpfData, BinMpfData->ObjectsOffset);
	ObjectCount = BinMpfData->ObjectCount;

	mm::PackedBufferBuilder Builder;

	Builder.Reserve<ml::DrMdoMpfRenderData>();
	Builder.Reserve<ml::DrMdoMpfAutoData>();
	Builder.Reserve<ml::DrMdoMpfInstData>();

	Builder.Reserve<ml::DrMdoSeamMpfInstanceList>(BinChunk->EtcInstanceListCount);
	Builder.Reserve<ml::DrMdoSeamMpfInstanceList*>(BinChunk->EtcInstanceListCount);

	mm::Bitmap32::Reserve(Builder, BinChunk->EtcInstanceListCount);

	ml::DrMdoMpfRenderData::Reserve(Builder, ObjectCount);

	if (BinMpfData->AutoDataOffset)
	{
		const ml::bin::DrMdoMpfAutoData* BinAutoData = mm::Mem::Offset<ml::bin::DrMdoMpfAutoData>(BinMpfData, BinMpfData->AutoDataOffset);
		const ml::bin::DrMdoMpfAutoEtcPoliListData* BinEtcPoliListData = mm::Mem::Offset<ml::bin::DrMdoMpfAutoEtcPoliListData>(BinAutoData, BinAutoData->EtcPoliListDataOffset);

		ml::DrMdoMpfAutoData::Reserve(Builder, BinAutoData);

		Builder.Reserve<ml::DrMdoMpfAutoPoliList>(LOADED_POLI_LIST_MAX);
		Builder.Reserve<ml::DrMdoMpfAutoPoliList*>(LOADED_POLI_LIST_MAX);
		Builder.Reserve<ml::DrMdoSeamReadBuffer*>(LOADED_POLI_LIST_MAX);
		Builder.Reserve<uint16>(LOADED_POLI_LIST_MAX);

		mm::Bitmap32::Reserve(Builder, BinEtcPoliListData->ListCount);
		mm::Bitmap32::Reserve(Builder, BinEtcPoliListData->ListCount);
	}

	WorkBuffer = Builder.Allocate(MM_TAG_ALLOC(ml::DrManager::Get().GetWorkMem()));

	RenderData = Builder.Add<ml::DrMdoMpfRenderData>();

	if (BinMpfData->AutoDataOffset)
	{
		AutoData = Builder.Add<ml::DrMdoMpfAutoData>();
	}

	InstData = Builder.Add<ml::DrMdoMpfInstData>();

	InstanceListBuffer = Builder.AddMany<ml::DrMdoSeamMpfInstanceList>(BinChunk->EtcInstanceListCount);
	InstanceLists = Builder.AddMany<ml::DrMdoSeamMpfInstanceList*>(BinChunk->EtcInstanceListCount);

	InstanceListReadBitmap.Initialize(Builder, BinChunk->EtcInstanceListCount);

	InstData->Initialize(BinMpfData);
	RenderData->Initialize(Builder, BinObjects, ObjectCount, InMpfManager);

	if (BinMpfData->AutoDataOffset)
	{
		const ml::bin::DrMdoMpfAutoData* BinAutoData = mm::Mem::Offset<ml::bin::DrMdoMpfAutoData>(BinMpfData, BinMpfData->AutoDataOffset);
		const ml::bin::DrMdoMpfAutoEtcPoliListData* BinEtcPoliListData = mm::Mem::Offset<ml::bin::DrMdoMpfAutoEtcPoliListData>(BinAutoData, BinAutoData->EtcPoliListDataOffset);

		AutoData->Initialize(Builder, BinMpfData, BinAutoData);

		PoliListsBuffer = Builder.AddMany<ml::DrMdoMpfAutoPoliList>(LOADED_POLI_LIST_MAX);
		PoliLists = Builder.AddMany<ml::DrMdoMpfAutoPoliList*>(LOADED_POLI_LIST_MAX);
		PoliListReadBufferObjs = Builder.AddMany<ml::DrMdoSeamReadBuffer*>(LOADED_POLI_LIST_MAX);
		PoliListIndices = Builder.AddMany<uint16>(LOADED_POLI_LIST_MAX);

		PoliListUseBitmap.Initialize(Builder, BinEtcPoliListData->ListCount);
		PoliListReadBitmap.Initialize(Builder, BinEtcPoliListData->ListCount);

		AutoData->SetReadingPoliLists(true);
		Flags.Set(ml::DrMdoSeamMpfChunkFlag_ReadingPoliLists);

		for (uint32 i = 0; i < LOADED_POLI_LIST_MAX; ++i)
		{
			PoliLists[i] = &PoliListsBuffer[i];
		}
	}
}

void ml::DrMdoSeamMpfChunk::Finalize()
{
	mm::SafeDestruct(AutoData);
	mm::SafeDestruct(InstData);
	mm::SafeDestruct(RenderData);

	mm::SafeFree(ml::DrManager::Get().GetWorkMem(), MatWorkBuffer);
	mm::SafeFree(ml::DrManager::Get().GetWorkMem(), WorkBuffer);

	BinChunk = nullptr;
	MatWork = nullptr;
}

bool ml::DrMdoSeamMpfChunk::Update(const ml::DrCalcViewManager& InViewManager, ml::DrMdoSeamReadManager& InReadManager, bool bInUnload, float InReleaseDistance)
{
	if (not MatWork)
	{
		ReleaseElapsed = 0.0f;
		ReleaseFrameCounter = 0;

		return false;
	}

	if (not Flags.Test(ml::DrMdoSeamMpfChunkFlag_ReadingLists) and bInUnload)
	{
		return true;
	}

	const ml::bin::DrMdoSeamMpfChunkResource* BinChunkResource = mm::Cast<ml::bin::DrMdoSeamMpfChunkResource>(BinResource);
	bool bRelease = Flags.Test(ml::DrMdoSeamMpfChunkFlag_PendingRelease) or not InReadManager.IsReadPosInBounds(BinChunkResource->BoundsMin, BinChunkResource->BoundsMax, InReleaseDistance);

	if (ml::DrManager::Get().IsPartIdHide(BinChunkResource->PartId))
	{
		ReleaseElapsed = RELEASE_FRAME;
		bRelease = true;
	}

	if (bRelease)
	{
		if (ReleaseElapsed >= RELEASE_FRAME)
		{
			ReleaseFrameCounter++;
		}
		else
		{
			ReleaseElapsed += ml::DrManager::Get().GetSpeed();
		}

		if (ReleaseElapsed >= RELEASE_FRAME)
		{
			Flags.Set(ml::DrMdoSeamMpfChunkFlag_PendingRelease);
		}

		if (ReleaseFrameCounter >= RELEASE_FRAME_COUNT)
		{
			ReleaseFrameCounter = RELEASE_FRAME_COUNT;

			if (not Flags.Test(ml::DrMdoSeamMpfChunkFlag_ReadingLists))
			{
				return true;
			}
		}
	}
	else
	{
		ReleaseElapsed = 0.0f;
		ReleaseFrameCounter = 0;
	}

	Flags.Clear(ml::DrMdoSeamMpfChunkFlag_ReadingLists);

	return false;
}

ml::DrMdoRenderFlags ml::DrMdoSeamMpfChunk::UpdateRender(const ml::DrCalcViewManager& InViewManager, ml::DrMdoSeamReadManager& InReadManager, ml::DrMdoSeamReadMemManager& InReadMemManager, float InDeltaTime, grlib::InstanceBuffer2* InInstanceBuffer)
{
	RenderObjectCount = 0;

	if (ReleaseElapsed >= RELEASE_FRAME)
	{
		return ml::DrMdoRenderFlags();
	}

	UpdateInstanceLists(InReadManager, InReadMemManager);
	UpdatePoliLists(InReadManager, InReadMemManager);

	RenderData->Begin(InDeltaTime);

	for (uint32 i = 0; i < InstanceListCount; ++i)
	{
		InstData->UpdateRenderList(InViewManager, RenderData, InstanceLists[i]);
	}

	if (AutoData)
	{
		AutoData->UpdateRenderList(InViewManager, RenderData, MpfManager);
	}

	ml::DrMdoRenderFlags RenderFlags;

	for (uint32 i = 0; i < ObjectCount; ++i)
	{
		if (not RenderData->GetObjectInstanceCount(i))
		{
			continue;
		}

		RenderFlags.Set(ml::DrMdoRenderFlag_Opacity);
		RenderObjectCount++;

		if (mm::OneOf(BinObjects[i].Type, ml::bin::DrMdoMpfObjectType_Auto, ml::bin::DrMdoMpfObjectType_AutoBillboard))
		{
			RenderData->CreateAutoRenderList(i, InViewManager, InInstanceBuffer);
		}
		else
		{
			RenderData->CreateInstRenderList(i, InInstanceBuffer);
		}
	}

	return RenderFlags;
}

void ml::DrMdoSeamMpfChunk::UpdateInstanceLists(ml::DrMdoSeamReadManager& InReadManager, ml::DrMdoSeamReadMemManager& InReadMemManager)
{
	float DistanceScale = ml::DrManager::Get().GetPostParams().MpfDistanceScale;
	float ReadDistance = 0.0f;

	for (uint32 i = 0; i < ObjectCount; ++i)
	{
		ReadDistance = mm::Math::Max(ReadDistance, BinObjects[i].ViewDistance * (DistanceScale - 1.0f));
	}

	for (uint32 i = 0; i < BinChunk->EtcInstanceListCount; ++i)
	{
		if (not InstanceListReadBitmap.Test(i))
		{
			const ml::bin::DrMdoSeamMpfEtcInstanceList* BinEtcInstanceList = mm::Mem::Offset<ml::bin::DrMdoSeamMpfEtcInstanceList>(BinChunk, BinChunk->EtcInstanceListsOffset, i);

			if (InReadManager.IsReadPosInBounds(BinEtcInstanceList->BoundsMin, BinEtcInstanceList->BoundsMax, ReadDistance))
			{
				InReadManager.RequestRead_MpfInstanceList(BinEtcInstanceList->ResourceIndex, this);
			}
		}
	}

	for (uint32 i = 0; i < BinChunk->EtcInstanceListCount; ++i)
	{
		if (InstanceListReadBitmap.Test(i))
		{
			const ml::bin::DrMdoSeamMpfEtcInstanceList* BinEtcInstanceList = mm::Mem::Offset<ml::bin::DrMdoSeamMpfEtcInstanceList>(BinChunk, BinChunk->EtcInstanceListsOffset, i);

			if (not InReadManager.IsReadPosInBounds(BinEtcInstanceList->BoundsMin, BinEtcInstanceList->BoundsMax, ReadDistance))
			{
				InstanceListReadBitmap.Clear(i);

				InstanceListBuffer[i].ReleaseReadBuffer(InReadMemManager);

				for (uint32 j = 0; j < InstanceListCount; ++j)
				{
					if (InstanceLists[j] == &InstanceListBuffer[i])
					{
						for (uint32 k = j; k < InstanceListCount - 1U; ++k)
						{
							InstanceLists[k] = InstanceLists[k + 1];
						}

						--InstanceListCount;

						break;
					}
				}
			}
		}
	}
}

void ml::DrMdoSeamMpfChunk::UpdatePoliLists(ml::DrMdoSeamReadManager& InReadManager, ml::DrMdoSeamReadMemManager& InReadMemManager)
{
	if (not AutoData)
	{
		return;
	}

	const ml::bin::DrMdoMpfAutoData* BinAutoData = AutoData->GetBinAutoData();

	if (not BinAutoData)
	{
		return;
	}

	PoliListUseBitmap.Clear();

	bool bAnyRead = false;

	for (uint32 i = 0; i < InReadManager.GetReadPosCount(); ++i)
	{
		bAnyRead |= UpdatePoliListsRead(InReadManager, InReadManager.GetReadPos(i));
	}

	for (uint32 i = 0; i < PoliListCount; ++i)
	{
		uint32 ListIndex = PoliListIndices[i];

		if (PoliListUseBitmap.Test(ListIndex))
		{
			continue;
		}

		PoliListReadBitmap.Clear(ListIndex);

		InReadMemManager.FreeBufferObj(PoliListReadBufferObjs[i]);

		ml::DrMdoMpfAutoPoliList* PoliList = PoliLists[i];

		for (uint32 j = i; j < PoliListCount - 1U; ++j)
		{
			PoliLists[j] = PoliLists[j + 1];
			PoliListReadBufferObjs[j] = PoliListReadBufferObjs[j + 1];
			PoliListIndices[j] = PoliListIndices[j + 1];
		}

		PoliLists[PoliListCount - 1] = PoliList;

		--PoliListCount;
		--i;
	}

	AutoData->SetReadingPoliLists(bAnyRead);

	if (bAnyRead)
	{
		Flags.Set(ml::DrMdoSeamMpfChunkFlag_ReadingPoliLists);
	}
	else if (Flags.Test(ml::DrMdoSeamMpfChunkFlag_ReadingPoliLists))
	{
		AutoData->ResetCache();
		Flags.Clear(ml::DrMdoSeamMpfChunkFlag_ReadingPoliLists);
	}

	AutoData->SetPoliLists(PoliLists, PoliListCount);
}

bool ml::DrMdoSeamMpfChunk::UpdatePoliListsRead(ml::DrMdoSeamReadManager& InReadManager, const mm::Vec3& InReadPos)
{
	if (not AutoData)
	{
		return false;
	}

	const ml::bin::DrMdoMpfAutoData* BinAutoData = AutoData->GetBinAutoData();
	const ml::bin::DrMdoMpfAutoEtcPoliListData* BinEtcPoliListData = mm::Mem::Offset<ml::bin::DrMdoMpfAutoEtcPoliListData>(BinAutoData, BinAutoData->EtcPoliListDataOffset);

	float CellReadDistance = BinEtcPoliListData->CellReadDistance * 2.0f * ml::DrManager::Get().GetPostParams().MpfDistanceScale;
	float CellSizeRcp = 1.0f / BinEtcPoliListData->CellSize;

	int32 CellXMax = mm::Math::Trunc((InReadPos.X - BinEtcPoliListData->GridPosition.x + CellReadDistance) * CellSizeRcp);

	if (CellXMax < 0)
	{
		return false;
	}

	int32 CellYMax = mm::Math::Trunc((InReadPos.Z - BinEtcPoliListData->GridPosition.y + CellReadDistance) * CellSizeRcp);

	if (CellYMax < 0)
	{
		return false;
	}

	int32 CellXMin = mm::Math::Trunc((InReadPos.X - BinEtcPoliListData->GridPosition.x - CellReadDistance) * CellSizeRcp);

	if (CellXMin >= BinEtcPoliListData->GridWidth)
	{
		return false;
	}

	int32 CellYMin = mm::Math::Trunc((InReadPos.Z - BinEtcPoliListData->GridPosition.y - CellReadDistance) * CellSizeRcp);

	if (CellYMin >= BinEtcPoliListData->GridHeight)
	{
		return false;
	}

	CellXMin = mm::Math::Max(CellXMin, 0);
	CellYMin = mm::Math::Max(CellYMin, 0);
	CellXMax = mm::Math::Min(CellXMax, BinEtcPoliListData->GridWidth - 1);
	CellYMax = mm::Math::Min(CellYMax, BinEtcPoliListData->GridHeight - 1);

	bool bAnyRead = false;

	for (int32 X = CellXMin; X <= CellXMax; ++X)
	{
		for (int32 Y = CellYMin; Y <= CellYMax; ++Y)
		{
			uint32 CellIndex = mm::Math::Index2D(X, Y, BinEtcPoliListData->GridHeight);
			const ml::bin::DrMdoMpfAutoEtcPoliListCell* BinCell = mm::Mem::Offset<ml::bin::DrMdoMpfAutoEtcPoliListCell>(BinEtcPoliListData, BinEtcPoliListData->CellsOffset, CellIndex);

			for (uint32 i = 0; i < BinCell->ListCount; ++i)
			{
				uint16 ListIndex = *mm::Mem::Offset<uint16>(BinEtcPoliListData, BinCell->ListIndicesOffset, i);
				const ml::bin::DrMdoMpfAutoPoliList* BinList = mm::Mem::Offset<ml::bin::DrMdoMpfAutoPoliList>(BinEtcPoliListData, BinEtcPoliListData->ListsOffset, ListIndex);

				if (PoliListUseBitmap.Test(ListIndex))
				{
					continue;
				}

				if (not mm::Vec2::IsWithin(mm::Vec2(InReadPos), BinList->BoundsMin, BinList->BoundsMax, CellReadDistance))
				{
					continue;
				}

				if (not PoliListReadBitmap.Test(ListIndex) and PoliListCount < LOADED_POLI_LIST_MAX)
				{
					InReadManager.RequestRead_MpfPoliList(BinList->ResourceIndex, this);
					bAnyRead = true;
				}

				PoliListUseBitmap.Set(ListIndex);
			}
		}
	}

	return bAnyRead;
}

bool ml::DrMdoSeamMpfChunk::EndReadInstanceList(uint16 InResourceIndex, ml::DrMdoSeamReadBuffer* InReadBuffer)
{
	uint32 ListIndex = NO_INDEX;

	for (uint32 i = 0; i < BinChunk->EtcInstanceListCount; ++i)
	{
		const ml::bin::DrMdoSeamMpfEtcInstanceList* BinList = mm::Mem::Offset<ml::bin::DrMdoSeamMpfEtcInstanceList>(BinChunk, BinChunk->EtcInstanceListsOffset, i);

		if (BinList->ResourceIndex == InResourceIndex)
		{
			ListIndex = i;

			break;
		}
	}

	if (ListIndex == NO_INDEX)
	{
		return false;
	}

	InstanceListReadBitmap.Set(ListIndex);
	InstanceListBuffer[ListIndex].InitializeEtc(InReadBuffer);
	InstanceLists[InstanceListCount] = &InstanceListBuffer[ListIndex];

	InstanceListCount++;

	return true;
}

bool ml::DrMdoSeamMpfChunk::EndReadPoliList(uint16 InResourceIndex, ml::DrMdoSeamReadBuffer* InReadBuffer)
{
	if (not AutoData)
	{
		return false;
	}

	const ml::bin::DrMdoMpfAutoData* BinAutoData = AutoData->GetBinAutoData();
	const ml::bin::DrMdoMpfAutoEtcPoliListData* BinEtcPoliListData = mm::Mem::Offset<ml::bin::DrMdoMpfAutoEtcPoliListData>(BinAutoData, BinAutoData->EtcPoliListDataOffset);
	uint32 ListIndex = NO_INDEX;

	for (uint32 i = 0; i < BinEtcPoliListData->ListCount; ++i)
	{
		const ml::bin::DrMdoMpfAutoPoliList* BinList = mm::Mem::Offset<ml::bin::DrMdoMpfAutoPoliList>(BinEtcPoliListData, BinEtcPoliListData->ListsOffset, i);

		if (BinList->ResourceIndex == InResourceIndex)
		{
			ListIndex = i;

			break;
		}
	}

	if (ListIndex == NO_INDEX)
	{
		return false;
	}

	PoliListReadBitmap.Set(ListIndex);
	PoliListReadBufferObjs[PoliListCount] = InReadBuffer;
	PoliListIndices[PoliListCount] = ListIndex;

	const ml::bin::DrMdoMpfAutoPoliListData* BinPoliListData = mm::Cast<ml::bin::DrMdoMpfAutoPoliListData>(InReadBuffer->Buffer);
	ml::DrMdoMpfAutoPoliList* PoliList = PoliLists[PoliListCount];

	PoliList->BoundsMin = BinPoliListData->BoundsMin;
	PoliList->BoundsMax = BinPoliListData->BoundsMax;
	PoliList->BinPolis = mm::Mem::Offset<ml::bin::DrMdoMpfAutoPoli>(BinPoliListData, BinPoliListData->PolisOffset);
	PoliList->BinPoints = mm::Mem::Offset<DirectX::XMFLOAT2>(BinPoliListData, BinPoliListData->PointsOffset);
	PoliList->BinHeights = mm::Mem::Offset<DirectX::XMFLOAT3>(BinPoliListData, BinPoliListData->HeightsOffset);
	PoliList->BinNormals = mm::Mem::Offset<DirectX::XMFLOAT3>(BinPoliListData, BinPoliListData->NormalsOffset);
	PoliList->BinColors = mm::Mem::Offset<uint32>(BinPoliListData, BinPoliListData->ColorsOffset);

	if (BinPoliListData->TreeNodesOffset)
	{
		PoliList->BinTreeNodes = mm::Mem::Offset<ml::bin::DrMdoMpfAutoPoliTreeNode>(BinPoliListData, BinPoliListData->TreeNodesOffset);
		PoliList->BinPoliIndices = mm::Mem::Offset<uint32>(BinPoliListData, BinPoliListData->PoliIndicesOffset);
		PoliList->BinChildIndices = mm::Mem::Offset<int32>(BinPoliListData, BinPoliListData->ChildIndicesOffset);
		PoliList->BinCellData = mm::Mem::Offset<DirectX::XMFLOAT2>(BinPoliListData, BinPoliListData->CellDataOffset);
	}
	else
	{
		PoliList->BinTreeNodes = nullptr;
		PoliList->BinPoliIndices = nullptr;
		PoliList->BinChildIndices = nullptr;
		PoliList->BinCellData = nullptr;
	}

	if (BinPoliListData->SubTreeNodesOffset)
	{
		PoliList->BinSubTrees = mm::Mem::Offset<ml::bin::DrMdoMpfAutoSubPoliTree>(BinPoliListData, BinPoliListData->SubTreesOffset);
		PoliList->BinSubTreeNodes = mm::Mem::Offset<ml::bin::DrMdoMpfAutoSubTreeNode>(BinPoliListData, BinPoliListData->SubTreeNodesOffset);
		PoliList->BinSubIndices = mm::Mem::Offset<uint32>(BinPoliListData, BinPoliListData->SubIndicesOffset);
	}
	else
	{
		PoliList->BinSubTrees = nullptr;
		PoliList->BinSubTreeNodes = nullptr;
		PoliList->BinSubIndices = nullptr;
	}

	PoliListCount++;

	return true;
}

void ml::DrMdoSeamMpfChunk::SetReadingLists()
{
	Flags.Set(ml::DrMdoSeamMpfChunkFlag_ReadingLists);
}

ml::DrMdoCtlMatWork* ml::DrMdoSeamMpfChunk::GetMatWork()
{
	return MatWork;
}

uint32 ml::DrMdoSeamMpfChunk::GetObjectCount() const
{
	return ObjectCount;
}

uint32 ml::DrMdoSeamMpfChunk::GetRenderObjectCount() const
{
	return RenderObjectCount;
}

uint32 ml::DrMdoSeamMpfChunk::GetRenderInstanceCount(uint32 InObjectIndex) const
{
	return RenderData->GetObjectInstanceCount(InObjectIndex);
}

const ml::DrMdoMpfObjectRenderData& ml::DrMdoSeamMpfChunk::GetObjectRenderData(uint32 InObjectIndex) const
{
	return RenderData->GetObjectRenderData(InObjectIndex);
}
