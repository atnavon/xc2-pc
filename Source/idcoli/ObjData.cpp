#include "ObjData.h"

#include "DataBinary.h"
#include "Manager.h"
#include "ObjGrandChar.h"

#include "mm/PackedBufferBuilder.h"

idcoli::ObjData::ObjData(idcoli::Tree* InTree)
	: idcoli::ObjBase(InTree)
{
}

idcoli::ObjData::~ObjData()
{
	DestroyData();
}

void idcoli::ObjData::Release()
{
	idcoli::ObjBase::Release();

	if (Flags.Test(idcoli::ObjFlag_GrandChar))
	{
		Flags.Clear(idcoli::ObjFlag_GrandChar);

		mm::SafeRelease(GrandCharObj);
	}
}

void idcoli::ObjData::SizeUpdate()
{
	if (PartCount)
	{
		UpdatePrimitives();
	}
	else
	{
		idcoli::ObjBase::SizeUpdate();
	}
}

bool idcoli::ObjData::CreateData(const void* InBinData)
{
	DestroyData();

	const idcoli::bin::ColliderHeader* BinHeader = mm::Cast<idcoli::bin::ColliderHeader>(InBinData);

	if (BinHeader->Magic != idcoli::bin::CHCL_MAGIC)
	{
		return false;
	}

	if (BinHeader->Version != 10002)
	{
		return false;
	}

	BinData = BinHeader;
	BinCollider = mm::Mem::Offset<idcoli::bin::Collider>(BinData, BinData->DataOffset);

	PartCount = BinCollider->PrimitivePartCount;
	BoneCount = BinCollider->BoneCount;

	mm::PackedBufferBuilder Builder;

	Builder.Reserve<mm::Mat44>(BoneCount);

	if (not (BinData->Flags & idcoli::bin::ColliderFlag_SinglePart))
	{
		Flags.Set(idcoli::ObjFlag_MultiPart);

		Builder.Reserve<idcoli::DataPart>(PartCount);
	}
	else
	{
		Flags.Clear(idcoli::ObjFlag_MultiPart);
	}

	if (BinData->Flags & idcoli::bin::ColliderFlag_GrandChar)
	{
		Flags.Set(idcoli::ObjFlag_GrandChar);
	}
	else
	{
		Flags.Clear(idcoli::ObjFlag_GrandChar);
	}

	WorkBuffer = Builder.Allocate(MM_TAG_ALLOC(idcoli::Mem_Proc));

	BoneMatrices = Builder.AddMany<mm::Mat44>(BoneCount);

	if (not (BinData->Flags & idcoli::bin::ColliderFlag_SinglePart))
	{
		Parts = Builder.AddMany<idcoli::DataPart>(PartCount);
	}

	BinBones = mm::Mem::Offset<idcoli::bin::ColliderBone>(BinData, BinCollider->BonesOffset);

	for (uint32 i = 0; i < BoneCount; ++i)
	{
		BoneMatrices[i] = BinBones[i].Matrix;
	}

	BinPartDatas = mm::Mem::Offset<idcoli::bin::PrimitivePartData>(BinData, BinCollider->PrimitivePartsOffset);
	BinPartInfos = mm::PtrCast<idcoli::bin::PrimitivePartInfo>(&BinPartDatas[PartCount]);

	if (not (BinData->Flags & idcoli::bin::ColliderFlag_SinglePart))
	{
		switch (BinPartInfos[0].Type)
		{
			case idcoli::bin::PrimitiveType_Sphere:
				PrimitiveType = idcoli::PrimitiveType_Sphere;
				break;
			case idcoli::bin::PrimitiveType_Capsule:
				PrimitiveType = idcoli::PrimitiveType_Capsule;
				break;
			case idcoli::bin::PrimitiveType_BoneCapsule:
				PrimitiveType = idcoli::PrimitiveType_Capsule;
				break;
			case idcoli::bin::PrimitiveType_Box:
				PrimitiveType = idcoli::PrimitiveType_Box;
				break;
			case idcoli::bin::PrimitiveType_Base:
				PrimitiveType = idcoli::PrimitiveType_CharCapsule;
				break;
			case idcoli::bin::PrimitiveType_Poli:
				PrimitiveType = idcoli::PrimitiveType_Poli;
				break;
			case idcoli::bin::PrimitiveType_SubBase:
				PrimitiveType = idcoli::PrimitiveType_Sphere;
				break;
		}
	}

	if (BinData->Flags & idcoli::bin::ColliderFlag_GrandChar)
	{
		GrandCharObj = idcoli::Manager::Get().CreateGrandChar(BinData, this);

		uint32 GrandPartIndex = 0;

		for (uint32 i = 0; i < PartCount; ++i)
		{
			if (BinPartInfos[i].Type == idcoli::bin::PrimitiveType_Poli)
			{
				Parts[i].Primitive.Poli.Part = GrandCharObj->GetPart(GrandPartIndex++);
			}
		}
	}

	Flags.Clear(idcoli::ObjFlag_PrimitiveUpdate);

	UpdatePrimitives();

	Flags.Set(idcoli::ObjFlag_PrimitiveUpdate);

	return true;
}

void idcoli::ObjData::DestroyData()
{
	if (Flags.Test(idcoli::ObjFlag_GrandChar))
	{
		Flags.Clear(idcoli::ObjFlag_GrandChar);

		mm::SafeRelease(GrandCharObj);
	}

	mm::SafeFree(idcoli::Mem_Proc, WorkBuffer);

	Parts = nullptr;
	PartCount = 0;
	BoneCount = 0;
}

void idcoli::ObjData::UpdatePrimitives()
{
	idcoli::AABB::Invalidate(AABB);

	if (Flags.Test(idcoli::ObjFlag_MultiPart))
	{
		for (uint32 i = 0; i < PartCount; ++i)
		{
			idcoli::DataPart& Part = Parts[i];

			SetPrimitive(BinPartInfos[i].Type, Part.PrimitiveType, Part.Primitive, &BinPartDatas[i], &BinPartInfos[i]);
		}

		for (uint32 i = 0; i < PartCount; ++i)
		{
			idcoli::DataPart& Part = Parts[i];

			idcoli::Primitive::AddBounds(AABB, Part.PrimitiveType, Part.Primitive);

			if (BinPartInfos[i].Type == idcoli::bin::PrimitiveType_Base)
			{
				PrimitiveType = Part.PrimitiveType;

				if (PrimitiveType == idcoli::PrimitiveType_CharSphere)
				{
					Primitive.Sphere = Part.Primitive.Sphere;
				}
				else
				{
					Primitive.Capsule = Part.Primitive.Capsule;
				}
			}
		}
	}
	else
	{
		SetPrimitive(BinPartInfos[0].Type, PrimitiveType, Primitive, &BinPartDatas[0], &BinPartInfos[0]);

		idcoli::Primitive::AddBounds(AABB, PrimitiveType, Primitive);
	}
}

mm::Mat44 idcoli::ObjData::CalcNodeMatrix(const idcoli::bin::PrimitivePartData* InBinPartData, const idcoli::bin::PrimitivePartInfo* InBinPartInfo)
{
	mm::Mat44 NodeMatrix = Matrix;

	if (InBinPartInfo->Flags & idcoli::bin::PrimitiveFlag_Bone)
	{
		NodeMatrix = mm::Mat44::Mul(BoneMatrices[InBinPartInfo->BoneIndex], NodeMatrix);
	}

	if (InBinPartInfo->Flags & idcoli::bin::PrimitiveFlag_Matrix)
	{
		NodeMatrix = mm::Mat44::Mul(InBinPartData->Matrix, NodeMatrix);
	}

	return NodeMatrix;
}

mm::Mat44 idcoli::ObjData::CalcLinkNodeMatrix(const idcoli::bin::PrimitivePartInfo* InBinPartInfo)
{
	return mm::Mat44::Mul(BoneMatrices[InBinPartInfo->LinkBoneIndex], Matrix);
}

void idcoli::ObjData::SetPrimitive(idcoli::bin::PrimitiveType InType, idcoli::PrimitiveType& OutType, idcoli::Primitive& OutPrimitive, const idcoli::bin::PrimitivePartData* InBinPartData, const idcoli::bin::PrimitivePartInfo* InBinPartInfo)
{
	switch (InType)
	{
		case idcoli::bin::PrimitiveType_Sphere:
			SetPrimitiveSphere(OutType, OutPrimitive, InBinPartData, InBinPartInfo);
			break;
		case idcoli::bin::PrimitiveType_Capsule:
			SetPrimitiveCapsule(OutType, OutPrimitive, InBinPartData, InBinPartInfo);
			break;
		case idcoli::bin::PrimitiveType_BoneCapsule:
			SetPrimitiveBoneCapsule(OutType, OutPrimitive, InBinPartData, InBinPartInfo);
			break;
		case idcoli::bin::PrimitiveType_Box:
			SetPrimitiveBox(OutType, OutPrimitive, InBinPartData, InBinPartInfo);
			break;
		case idcoli::bin::PrimitiveType_Base:
			SetPrimitiveBase(OutType, OutPrimitive, InBinPartData, InBinPartInfo);
			break;
		case idcoli::bin::PrimitiveType_Poli:
			SetPrimitivePoli(OutType, OutPrimitive, InBinPartData, InBinPartInfo);
			break;
		case idcoli::bin::PrimitiveType_SubBase:
			SetPrimitiveSubBase(OutType, OutPrimitive, InBinPartData, InBinPartInfo);
			break;
	}
}

void idcoli::ObjData::SetPrimitiveSphere(idcoli::PrimitiveType& OutType, idcoli::Primitive& OutPrimitive, const idcoli::bin::PrimitivePartData* InBinPartData, const idcoli::bin::PrimitivePartInfo* InBinPartInfo)
{
	mm::Mat44 NodeMatrix = CalcNodeMatrix(InBinPartData, InBinPartInfo);

	idcoli::Primitive::CreateBaseSphere(OutType, OutPrimitive, NodeMatrix, InBinPartData->Size);
}

void idcoli::ObjData::SetPrimitiveCapsule(idcoli::PrimitiveType& OutType, idcoli::Primitive& OutPrimitive, const idcoli::bin::PrimitivePartData* InBinPartData, const idcoli::bin::PrimitivePartInfo* InBinPartInfo)
{
	mm::Mat44 NodeMatrix = CalcNodeMatrix(InBinPartData, InBinPartInfo);

	idcoli::Primitive::CreateBaseCapsule(OutType, OutPrimitive, NodeMatrix, InBinPartData->Size);
}

void idcoli::ObjData::SetPrimitiveBoneCapsule(idcoli::PrimitiveType& OutType, idcoli::Primitive& OutPrimitive, const idcoli::bin::PrimitivePartData* InBinPartData, const idcoli::bin::PrimitivePartInfo* InBinPartInfo)
{
	mm::Mat44 NodeMatrix = CalcNodeMatrix(InBinPartData, InBinPartInfo);
	mm::Mat44 LinkNodeMatrix = CalcLinkNodeMatrix(InBinPartInfo);

	idcoli::Primitive::CreateBaseBoneCapsule(OutType, OutPrimitive, NodeMatrix, LinkNodeMatrix, InBinPartData->Size);
}

void idcoli::ObjData::SetPrimitiveBox(idcoli::PrimitiveType& OutType, idcoli::Primitive& OutPrimitive, const idcoli::bin::PrimitivePartData* InBinPartData, const idcoli::bin::PrimitivePartInfo* InBinPartInfo)
{
	mm::Mat44 NodeMatrix = CalcNodeMatrix(InBinPartData, InBinPartInfo);

	idcoli::Primitive::CreateBaseBox(OutType, OutPrimitive, NodeMatrix, InBinPartData->Size);
}

void idcoli::ObjData::SetPrimitiveBase(idcoli::PrimitiveType& OutType, idcoli::Primitive& OutPrimitive, const idcoli::bin::PrimitivePartData* InBinPartData, const idcoli::bin::PrimitivePartInfo* InBinPartInfo)
{
	mm::Mat44 NodeMatrix = CalcNodeMatrix(InBinPartData, InBinPartInfo);

	idcoli::Primitive::CreateBaseCharacter(OutType, OutPrimitive, NodeMatrix, InBinPartData->Size);
}

void idcoli::ObjData::SetPrimitivePoli(idcoli::PrimitiveType& OutType, idcoli::Primitive& OutPrimitive, const idcoli::bin::PrimitivePartData* InBinPartData, const idcoli::bin::PrimitivePartInfo* InBinPartInfo)
{
	mm::Mat44 NodeMatrix = CalcNodeMatrix(InBinPartData, InBinPartInfo);

	idcoli::Primitive::CreateBasePoli(OutType, OutPrimitive, NodeMatrix, InBinPartData->Size);
}

void idcoli::ObjData::SetPrimitiveSubBase(idcoli::PrimitiveType& OutType, idcoli::Primitive& OutPrimitive, const idcoli::bin::PrimitivePartData* InBinPartData, const idcoli::bin::PrimitivePartInfo* InBinPartInfo)
{
	mm::Mat44 NodeMatrix = CalcNodeMatrix(InBinPartData, InBinPartInfo);

	idcoli::Primitive::CreateSubBaseCharacter(OutType, OutPrimitive, NodeMatrix, InBinPartData->Size, not Flags.Test(idcoli::ObjFlag_PrimitiveUpdate));
}

void idcoli::ObjData::SetBoneMatrix(uint32 InIndex, const mm::Mat44& InMatrix)
{
	BoneMatrices[InIndex] = InMatrix;
}

const idcoli::bin::ColliderHeader* idcoli::ObjData::GetBinData() const
{
	return BinData;
}

const idcoli::bin::Collider* idcoli::ObjData::GetBinCollider() const
{
	return BinCollider;
}

const idcoli::DataPart& idcoli::ObjData::GetPart(uint32 InIndex) const
{
	return Parts[InIndex];
}

const char* idcoli::ObjData::GetBoneName(uint32 InIndex) const
{
	return mm::Mem::Offset<char>(BinData, BinBones[InIndex].NameOffset);
}

uint32 idcoli::ObjData::GetBoneCount() const
{
	return BoneCount;
}

bool idcoli::ObjData::IsMultiPart() const
{
	return Flags.Test(idcoli::ObjFlag_MultiPart);
}
