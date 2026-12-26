#include "ObjGrand.h"

#include "GrandBinary.h"
#include "Primitive.h"
#include "QueryGrand.h"

#include "mm/PackedBufferBuilder.h"

void idcoli::ObjGrand::Reserve(mm::PackedBufferBuilder& InBuilder, const void* InBinData)
{
	const idcoli::bin::GrandHeader* BinHeader = mm::Cast<idcoli::bin::GrandHeader>(InBinData);

	InBuilder.Reserve<const DirectX::XMFLOAT4*>(BinHeader->PointTablesCount);
	InBuilder.Reserve<const idcoli::bin::Normal*>(BinHeader->NormalTablesCount);
	InBuilder.Reserve<const DirectX::XMFLOAT3*>(BinHeader->ForceTablesCount);
	InBuilder.Reserve<uint32>(BinHeader->PoliIndexTablesCount);
	InBuilder.Reserve<uint32>(BinHeader->InstanceIndexTablesCount);
	InBuilder.Reserve<uint32>(BinHeader->TreeNodeIndexTablesCount);

	if (BinHeader->PartsCount)
	{
		InBuilder.Reserve<idcoli::Tree>();
		InBuilder.Reserve<idcoli::Tree>();
		InBuilder.Reserve<idcoli::GrandPart>(BinHeader->PartsCount);
	}
}

idcoli::ObjGrand::ObjGrand()
{
	Type = idcoli::ObjType_Grand;
}

idcoli::ObjGrand::~ObjGrand()
{
	Finalize();
}

void idcoli::ObjGrand::Update()
{
	if (Work.PartCount)
	{
		uint8 PartDblNext = 1 - Work.PartDblNow;

		idcoli::Tree* PartTree = Work.PartTree_Dbl[PartDblNext];

		PartTree->Begin();

		for (uint32 i = 0; i < Work.PartCount; ++i)
		{
			idcoli::GrandPart& Part = Work.Parts[i];

			UpdatePart(Part);

			idcoli::AABB AABB;

			idcoli::AABB::Create(AABB, Part.InstanceData.AABBMin, Part.InstanceData.AABBMax);

			PartTree->Add(&Part.TreeObj_Dbl[PartDblNext], AABB);
		}

		PartTree->End();

		Work.PartDblNow = PartDblNext;
	}
}

void idcoli::ObjGrand::Initialize(const void* InBinData)
{
	Finalize();

	mm::PackedBufferBuilder Builder;

	Reserve(Builder, InBinData);

	WorkBuffer = Builder.Allocate(MM_TAG_ALLOC(idcoli::Mem_Proc));

	Setup(Builder, InBinData);
}

void idcoli::ObjGrand::Finalize()
{
	mm::SafeDestruct(Work.PartTree_Dbl[0]);
	mm::SafeDestruct(Work.PartTree_Dbl[1]);

	mm::SafeFree(idcoli::Mem_Proc, WorkBuffer);
}

void idcoli::ObjGrand::Setup(mm::PackedBufferBuilder& InBuilder, const void* InBinData)
{
	const idcoli::bin::GrandHeader* BinHeader = mm::Cast<idcoli::bin::GrandHeader>(InBinData);

	Work.BinHeader = BinHeader;
	Work.PointTables = InBuilder.AddMany<const DirectX::XMFLOAT4*>(BinHeader->PointTablesCount);
	Work.NormalTables = InBuilder.AddMany<const idcoli::bin::Normal*>(BinHeader->NormalTablesCount);
	Work.ForceTables = InBuilder.AddMany<const DirectX::XMFLOAT3*>(BinHeader->ForceTablesCount);
	Work.PoliIndexTables = InBuilder.AddMany<uint32>(BinHeader->PoliIndexTablesCount);
	Work.InstanceIndexTables = InBuilder.AddMany<uint32>(BinHeader->InstanceIndexTablesCount);
	Work.TreeNodeIndexTables = InBuilder.AddMany<uint32>(BinHeader->TreeNodeIndexTablesCount);

	if (BinHeader->PartsCount)
	{
		Work.PartTree_Dbl[0] = InBuilder.Add<idcoli::Tree>();
		Work.PartTree_Dbl[1] = InBuilder.Add<idcoli::Tree>();
		Work.Parts = InBuilder.AddMany<idcoli::GrandPart>(BinHeader->PartsCount);
	}
	else
	{
		Work.PartTree_Dbl[0] = nullptr;
		Work.PartTree_Dbl[1] = nullptr;
		Work.Parts = nullptr;
	}

	Work.PartCount = BinHeader->PartsCount;
	Work.PartDblNow = 0;

	Work.InstanceTrees = mm::Mem::Offset<idcoli::bin::InstanceTree>(BinHeader, BinHeader->InstanceTreesOffset);
	Work.Polis = mm::Mem::Offset<idcoli::bin::Poli>(BinHeader, BinHeader->PolisOffset);
	Work.InstanceDatas = mm::Mem::Offset<idcoli::bin::InstanceData>(BinHeader, BinHeader->InstancesOffset);
	Work.InstanceInfos = mm::PtrCast<idcoli::bin::InstanceInfo>(&Work.InstanceDatas[BinHeader->InstancesCount]);
	Work.Materials = mm::Mem::Offset<idcoli::Material>(BinHeader, BinHeader->MaterialsOffset);
	Work.TreeNodeBounds = mm::Mem::Offset<idcoli::bin::TreeNodeBounds>(BinHeader, BinHeader->TreeNodeBoundsOffset);
	Work.TreeNodes = mm::Mem::Offset<idcoli::bin::TreeNode>(BinHeader, BinHeader->TreeNodesOffset);

	if (BinHeader->SubTreesOffset)
	{
		Work.SubTrees = mm::Mem::Offset<idcoli::bin::SubTree>(BinHeader, BinHeader->SubTreesOffset);
		Work.SubTreesCount = BinHeader->SubTreesCount;
	}
	else
	{
		Work.SubTrees = nullptr;
		Work.SubTreesCount = 0;
	}

	for (uint32 i = 0; i < BinHeader->PointTablesCount; ++i)
	{
		const idcoli::bin::Table* Table = mm::Mem::Offset<idcoli::bin::Table>(BinHeader, BinHeader->PointTablesOffset, i);

		Work.PointTables[i] = mm::Mem::Offset<DirectX::XMFLOAT4>(BinHeader, BinHeader->PointsOffset, Table->First);
	}

	for (uint32 i = 0; i < BinHeader->NormalTablesCount; ++i)
	{
		const idcoli::bin::Table* Table = mm::Mem::Offset<idcoli::bin::Table>(BinHeader, BinHeader->NormalTablesOffset, i);

		Work.NormalTables[i] = mm::Mem::Offset<idcoli::bin::Normal>(BinHeader, BinHeader->NormalsOffset, Table->First);
	}

	for (uint32 i = 0; i < BinHeader->ForceTablesCount; ++i)
	{
		const idcoli::bin::Table* Table = mm::Mem::Offset<idcoli::bin::Table>(BinHeader, BinHeader->ForceTablesOffset, i);

		Work.ForceTables[i] = mm::Mem::Offset<DirectX::XMFLOAT3>(BinHeader, BinHeader->ForcesOffset, Table->First);
	}

	for (uint32 i = 0; i < BinHeader->PoliIndexTablesCount; ++i)
	{
		Work.PoliIndexTables[i] = *mm::Mem::Offset<uint32>(BinHeader, BinHeader->PoliIndexTablesOffset, i);
	}

	for (uint32 i = 0; i < BinHeader->InstanceIndexTablesCount; ++i)
	{
		Work.InstanceIndexTables[i] = *mm::Mem::Offset<uint32>(BinHeader, BinHeader->InstanceIndexTablesOffset, i);
	}

	for (uint32 i = 0; i < BinHeader->TreeNodeIndexTablesCount; ++i)
	{
		Work.TreeNodeIndexTables[i] = *mm::Mem::Offset<uint32>(BinHeader, BinHeader->TreeNodeIndexTablesOffset, i);
	}

	if (BinHeader->PartsCount)
	{
		const idcoli::bin::PartData* PartDatas = mm::Mem::Offset<idcoli::bin::PartData>(BinHeader, BinHeader->PartsOffset);
		const idcoli::bin::PartInfo* PartInfos = mm::PtrCast<idcoli::bin::PartInfo>(&PartDatas[BinHeader->PartsCount]);

		for (uint32 i = 0; i < BinHeader->PartsCount; ++i)
		{
			idcoli::GrandPart& Part = Work.Parts[i];
			const idcoli::bin::PartData* PartData = &PartDatas[i];
			const idcoli::bin::PartInfo* PartInfo = &PartInfos[i];

			Part.TreeObj_Dbl[0].Data = &Part;
			Part.TreeObj_Dbl[1].Data = &Part;
			Part.Data = PartData;
			Part.Name = mm::Mem::Offset<char>(BinHeader, PartInfo->NameOffset);
			Part.PendingMatrix_Dbl[0] = PartData->Matrix;
			Part.PendingMatrix_Dbl[1] = PartData->Matrix;
			Part.Matrix = PartData->Matrix;
			Part.InstanceInfo.TreeIndex = PartInfo->TreeIndex;
			Part.InstanceInfo.PartId = PartInfo->PartId;
			Part.Flags.Set(idcoli::GrandMoveObjFlag_PendingMatrixEven + idcoli::DblNow);

			UpdatePart(Part);
		}
	}
}

void idcoli::ObjGrand::UpdatePart(idcoli::GrandPart& InPart)
{
	if (InPart.Flags.Test(idcoli::GrandMoveObjFlag_PendingMatrixEven + idcoli::DblNow))
	{
		InPart.Matrix = InPart.PendingMatrix_Dbl[idcoli::DblNow];

		idcoli::Primitive::CreateInstance(InPart.InstanceData, InPart.Matrix, InPart.Data->BoundsMax, InPart.Data->BoundsMin);

		InPart.Flags.Clear(idcoli::GrandMoveObjFlag_PendingMatrixEven + idcoli::DblNow);
	}
}

bool idcoli::ObjGrand::TestSphere(idcoli::Result& InResult, const idcoli::Input& InInput, bool bInWall) const
{
	if (not IsActive())
	{
		return false;
	}

	idcoli::QueryGrand GrandQuery(&GetWork());

	return GrandQuery.TestSphere(InResult, InInput, bInWall);
}

bool idcoli::ObjGrand::TestCapsule(idcoli::Result& InResult, const idcoli::Input& InInput, bool bInWall) const
{
	if (not IsActive())
	{
		return false;
	}

	idcoli::QueryGrand GrandQuery(&GetWork());

	return GrandQuery.TestCapsule(InResult, InInput, bInWall);
}

bool idcoli::ObjGrand::TestWallSphere(idcoli::Result& InResult, const idcoli::Input& InInput, bool bInMoveObj) const
{
	if (not IsActive())
	{
		return false;
	}

	idcoli::QueryGrand GrandQuery(&GetWork());

	return GrandQuery.TestWallSphere(InResult, InInput, bInMoveObj);
}

bool idcoli::ObjGrand::TestWallCapsule(idcoli::Result& InResult, const idcoli::Input& InInput, bool bInMoveObj) const
{
	if (not IsActive())
	{
		return false;
	}

	idcoli::QueryGrand GrandQuery(&GetWork());

	return GrandQuery.TestWallCapsule(InResult, InInput, bInMoveObj);
}

bool idcoli::ObjGrand::TestLine(idcoli::Result& InResult, const idcoli::Input& InInput) const
{
	if (not IsActive())
	{
		return false;
	}

	idcoli::QueryGrand GrandQuery(&GetWork());

	return GrandQuery.TestLine(InResult, InInput);
}

void idcoli::ObjGrand::SetPartMatrix(uint32 InIndex, const mm::Mat44& InMatrix)
{
	Work.Parts[InIndex].PendingMatrix_Dbl[idcoli::DblNext] = InMatrix;
	Work.Parts[InIndex].Flags.Set(idcoli::GrandMoveObjFlag_PendingMatrixEven + idcoli::DblNext);
}

void idcoli::ObjGrand::SetPartUserData(uint32 InIndex, void* InUserData)
{
	Work.Parts[InIndex].UserData = InUserData;
}

idcoli::AABB idcoli::ObjGrand::GetAABB() const
{
	const idcoli::bin::Bounds* Bounds;

	if (Work.BinHeader->Flags & idcoli::bin::GrandFlag_BoundsOffset)
	{
		Bounds = mm::Mem::Offset<idcoli::bin::Bounds>(Work.BinHeader, Work.BinHeader->BoundsOffset);
	}
	else
	{
		Bounds = mm::Mem::Offset<idcoli::bin::Bounds>(Work.BinHeader, Work.BinHeader->InstanceTreesOffset - sizeof(idcoli::bin::Bounds));
	}

	idcoli::AABB AABB;

	AABB.Max = Bounds->Max;
	AABB.Min = Bounds->Min;

	return AABB;
}

int32 idcoli::ObjGrand::GetPartIndex(const char* InName) const
{
	for (uint32 i = 0; i < Work.PartCount; ++i)
	{
		if (mm::String::Equals(Work.Parts[i].Name, InName))
		{
			return i;
		}
	}

	return -1;
}

const idcoli::GrandWork& idcoli::ObjGrand::GetWork() const
{
	return Work;
}
