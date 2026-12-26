#include "ObjGrandChar.h"

#include "DataBinary.h"
#include "InputUtil.h"
#include "ObjData.h"
#include "ObjGrand.h"
#include "Query.h"
#include "QueryGrand.h"

#include "mm/PackedBufferBuilder.h"

idcoli::ObjGrandChar::ObjGrandChar()
{
}

idcoli::ObjGrandChar::~ObjGrandChar()
{
	Finalize();
}

void idcoli::ObjGrandChar::Update()
{
	idcoli::AABB::Invalidate(AABB);

	for (uint32 i = 0; i < PartCount; ++i)
	{
		idcoli::AABB PartAABB;

		idcoli::AABB::Create(PartAABB, Parts[i].InstanceData.AABBMin, Parts[i].InstanceData.AABBMax);

		idcoli::AABB::AddAABB(AABB, PartAABB);
	}
}

void idcoli::ObjGrandChar::Initialize(const void* InBinData, idcoli::ObjData* InParentObj)
{
	Finalize();

	const idcoli::bin::ColliderHeader* BinData = mm::Cast<idcoli::bin::ColliderHeader>(InBinData);
	const idcoli::bin::Collider* BinCollider = mm::Mem::Offset<idcoli::bin::Collider>(BinData, BinData->DataOffset);
	const idcoli::bin::GrandPartData* BinPartDatas = mm::Mem::Offset<idcoli::bin::GrandPartData>(BinData, BinCollider->GrandPartsOffset);
	const idcoli::bin::GrandPartInfo* BinPartInfos = mm::PtrCast<idcoli::bin::GrandPartInfo>(&BinPartDatas[BinCollider->GrandPartCount]);

	ParentObj = InParentObj;

	mm::PackedBufferBuilder Builder;

	Builder.Reserve<idcoli::ObjGrandCharPart>(BinCollider->GrandPartCount);

	for (uint32 i = 0; i < BinCollider->GrandPartCount; ++i)
	{
		const idcoli::bin::GrandPartInfo* BinPartInfo = &BinPartInfos[i];
		const void* BinGrandData = mm::Mem::Offset(BinData, BinPartInfo->DataOffset);

		Builder.Reserve<idcoli::ObjGrand>();

		idcoli::ObjGrand::Reserve(Builder, BinGrandData);
	}

	WorkBuffer = Builder.Allocate(MM_TAG_ALLOC(idcoli::Mem_Proc));

	Parts = Builder.AddMany<idcoli::ObjGrandCharPart>(BinCollider->GrandPartCount);
	PartCount = BinCollider->GrandPartCount;

	const idcoli::bin::PrimitivePartData* BinPrimitivePartDatas = mm::Mem::Offset<idcoli::bin::PrimitivePartData>(BinData, BinCollider->PrimitivePartsOffset);
	const idcoli::bin::PrimitivePartInfo* BinPrimitivePartInfos = mm::PtrCast<idcoli::bin::PrimitivePartInfo>(&BinPrimitivePartDatas[BinCollider->PrimitivePartCount]);

	uint32 PartIndex = 0;

	for (uint32 i = 0; i < BinCollider->PrimitivePartCount; ++i)
	{
		const idcoli::bin::PrimitivePartInfo* BinPrimitivePartInfo = &BinPrimitivePartInfos[i];

		if (BinPrimitivePartInfo->Type == idcoli::bin::PrimitiveType_Poli)
		{
			idcoli::ObjGrandCharPart& Part = Parts[PartIndex++];

			Part.BinPartData = &BinPartDatas[BinPrimitivePartInfo->GrandPartIndex];
			Part.BinPartInfo = &BinPartInfos[BinPrimitivePartInfo->GrandPartIndex];
			Part.BinGrandData = mm::Mem::Offset(BinData, Part.BinPartInfo->DataOffset);

			Part.GrandObj = Builder.Add<idcoli::ObjGrand>();
			Part.GrandObj->Setup(Builder, Part.BinGrandData);
		}
	}

	idcoli::AABB::Create(AABB, mm::Vec3(-1.0f), mm::Vec3::One);
}

void idcoli::ObjGrandChar::Finalize()
{
	for (uint32 i = 0; i < PartCount; ++i)
	{
		mm::SafeDestruct(Parts[i].GrandObj);
	}

	Parts = nullptr;
	PartCount = 0;

	mm::SafeFree(idcoli::Mem_Proc, WorkBuffer);
}

idcoli::ObjData* idcoli::ObjGrandChar::GetParentObj() const
{
	return ParentObj;
}

idcoli::ObjGrandCharPart* idcoli::ObjGrandChar::GetPart(uint32 InIndex)
{
	return &Parts[InIndex];
}

bool idcoli::ObjGrandChar::TestSphere(idcoli::Result& InResult, const idcoli::Input& InInput) const
{
	if (not IsTestValid(InResult, InInput))
	{
		return false;
	}

	bool bAnyHit = false;

	for (uint32 i = 0; i < PartCount; ++i)
	{
		idcoli::ObjGrandCharPart& Part = Parts[i];

		if (Part.GrandObj->IsActive())
		{
			idcoli::QueryGrand GrandQuery(&Part.GrandObj->GetWork(), &Part.InstanceData);
			idcoli::Input Input = idcoli::InputUtil::MakeSphere(InInput, &Part.InstanceData);

			bAnyHit |= GrandQuery.TestSphere(InResult, Input, false);

			if (bAnyHit and InResult.Type == idcoli::ResultType_Check)
			{
				break;
			}
		}
	}

	return bAnyHit;
}

bool idcoli::ObjGrandChar::TestCapsule(idcoli::Result& InResult, const idcoli::Input& InInput) const
{
	if (not IsTestValid(InResult, InInput))
	{
		return false;
	}

	bool bAnyHit = false;

	for (uint32 i = 0; i < PartCount; ++i)
	{
		idcoli::ObjGrandCharPart& Part = Parts[i];

		if (Part.GrandObj->IsActive())
		{
			idcoli::QueryGrand GrandQuery(&Part.GrandObj->GetWork(), &Part.InstanceData);
			idcoli::Input Input = idcoli::InputUtil::MakeCapsule(InInput, &Part.InstanceData);

			bAnyHit |= GrandQuery.TestCapsule(InResult, Input, false);

			if (bAnyHit and InResult.Type == idcoli::ResultType_Check)
			{
				break;
			}
		}
	}

	return bAnyHit;
}

bool idcoli::ObjGrandChar::TestLine(idcoli::Result& InResult, const idcoli::Input& InInput) const
{
	if (not IsTestValid(InResult, InInput))
	{
		return false;
	}

	bool bAnyHit = false;

	for (uint32 i = 0; i < PartCount; ++i)
	{
		idcoli::ObjGrandCharPart& Part = Parts[i];

		if (Part.GrandObj->IsActive())
		{
			idcoli::QueryGrand GrandQuery(&Part.GrandObj->GetWork(), &Part.InstanceData);
			idcoli::Input Input = idcoli::InputUtil::MakeLine(InInput, &Part.InstanceData);

			bAnyHit |= GrandQuery.TestLine(InResult, Input);

			if (bAnyHit and InResult.Type == idcoli::ResultType_Check)
			{
				break;
			}
		}
	}

	return bAnyHit;
}

bool idcoli::ObjGrandChar::TestWallSphere(idcoli::Result& InResult, const idcoli::Input& InInput) const
{
	if (not IsTestValid(InResult, InInput))
	{
		return false;
	}

	bool bAnyHit = false;

	for (uint32 i = 0; i < PartCount; ++i)
	{
		idcoli::ObjGrandCharPart& Part = Parts[i];

		if (Part.GrandObj->IsActive())
		{
			idcoli::QueryGrand GrandQuery(&Part.GrandObj->GetWork(), &Part.InstanceData);
			idcoli::Input Input = idcoli::InputUtil::MakeSphere(InInput, &Part.InstanceData);

			bAnyHit |= GrandQuery.TestSphere(InResult, Input, true);

			if (bAnyHit and InResult.Type == idcoli::ResultType_Check)
			{
				break;
			}
		}
	}

	return bAnyHit;
}

bool idcoli::ObjGrandChar::TestWallCapsule(idcoli::Result& InResult, const idcoli::Input& InInput) const
{
	if (not IsTestValid(InResult, InInput))
	{
		return false;
	}

	bool bAnyHit = false;

	for (uint32 i = 0; i < PartCount; ++i)
	{
		idcoli::ObjGrandCharPart& Part = Parts[i];

		if (Part.GrandObj->IsActive())
		{
			idcoli::QueryGrand GrandQuery(&Part.GrandObj->GetWork(), &Part.InstanceData);
			idcoli::Input Input = idcoli::InputUtil::MakeCapsule(InInput, &Part.InstanceData);

			bAnyHit |= GrandQuery.TestCapsule(InResult, Input, true);

			if (bAnyHit and InResult.Type == idcoli::ResultType_Check)
			{
				break;
			}
		}
	}

	return bAnyHit;
}

bool idcoli::ObjGrandChar::IsTestValid(const idcoli::Result& InResult, const idcoli::Input& InInput) const
{
	if (ParentObj->GetMaterial()->PropertyBitmap & InResult.OffMaterialPropertyBitmap)
	{
		return false;
	}

	if (not ParentObj->IsActive())
	{
		return false;
	}

	if (InResult.IgnoreObj == ParentObj)
	{
		return false;
	}

	if (not idcoli::AABB::IntersectsAABB(AABB, InInput.AABB))
	{
		return false;
	}

	return true;
}
