#include "ObjChar.h"

#include "DataBinary.h"
#include "Query.h"

idcoli::ObjChar::ObjChar(idcoli::Tree* InTree)
	: idcoli::ObjData(InTree)
{
	Type = idcoli::ObjType_Character;

	idcoli::Primitive::CreateBase(BasePrimitiveType, PrimitiveType, Primitive, Matrix, Size);
}

idcoli::ObjChar::~ObjChar()
{
}

void idcoli::ObjChar::Update()
{
	if (IsActive())
	{
		SizeUpdate();
	}
}

void idcoli::ObjChar::CreateSphere(float InRadius)
{
	Size = mm::Vec3(InRadius);
	BasePrimitiveType = idcoli::PrimitiveType_Sphere;
}

void idcoli::ObjChar::CreateCapsule(float InHeight, float InRadius, bool bInInvert)
{
	Size = mm::Vec3(InRadius, InHeight, InRadius);

	if (bInInvert)
	{
		BasePrimitiveType = idcoli::PrimitiveType_InvertedCapsule;
		Flags.Set(idcoli::ObjFlag_Invert);
	}
	else
	{
		BasePrimitiveType = idcoli::PrimitiveType_Capsule;
		Flags.Clear(idcoli::ObjFlag_Invert);
	}
}

void idcoli::ObjChar::CreateBox(const mm::Vec3& InSize, bool bInInvert)
{
	Size = InSize;

	if (bInInvert)
	{
		BasePrimitiveType = idcoli::PrimitiveType_InvertedBox;
		Flags.Set(idcoli::ObjFlag_Invert);
	}
	else
	{
		BasePrimitiveType = idcoli::PrimitiveType_Box;
		Flags.Clear(idcoli::ObjFlag_Invert);
	}
}

void idcoli::ObjChar::CreateCharacter(float InHeight, float InRadius)
{
	Size = mm::Vec3(InRadius, InHeight, InRadius);
	BasePrimitiveType = idcoli::PrimitiveType_CharCapsule;
}

void idcoli::ObjChar::SetAdsorption(float InAdsorption)
{
	Adsorption = InAdsorption;
}

float idcoli::ObjChar::GetAdsorption() const
{
	return Adsorption;
}

bool idcoli::ObjChar::TestCheckSphere(idcoli::Result& InResult, const idcoli::Input& InInput) const
{
	if (not IsTestValid(InResult, InInput))
	{
		return false;
	}

	if (IsMultiPart())
	{
		for (uint32 i = 0; i < BinCollider->TestPartIndicesCount; ++i)
		{
			uint16 PartIndex = *mm::Mem::Offset<uint16>(BinData, BinCollider->TestPartIndicesOffset, i);

			if (idcoli::Primitive::TestCheckSphere(InResult, InInput, Parts[PartIndex].PrimitiveType, Parts[PartIndex].Primitive))
			{
				return true;
			}
		}

		return false;
	}
	else
	{
		return idcoli::Primitive::TestCheckSphere(InResult, InInput, PrimitiveType, Primitive);
	}
}

bool idcoli::ObjChar::TestCheckCapsule(idcoli::Result& InResult, const idcoli::Input& InInput) const
{
	if (not IsTestValid(InResult, InInput))
	{
		return false;
	}

	if (IsMultiPart())
	{
		for (uint32 i = 0; i < BinCollider->TestPartIndicesCount; ++i)
		{
			uint16 PartIndex = *mm::Mem::Offset<uint16>(BinData, BinCollider->TestPartIndicesOffset, i);

			if (idcoli::Primitive::TestCheckCapsule(InResult, InInput, Parts[PartIndex].PrimitiveType, Parts[PartIndex].Primitive))
			{
				return true;
			}
		}

		return false;
	}
	else
	{
		return idcoli::Primitive::TestCheckCapsule(InResult, InInput, PrimitiveType, Primitive);
	}
}

bool idcoli::ObjChar::TestCheckBox(idcoli::Result& InResult, const idcoli::Input& InInput) const
{
	if (not IsTestValid(InResult, InInput))
	{
		return false;
	}

	if (IsMultiPart())
	{
		for (uint32 i = 0; i < BinCollider->TestPartIndicesCount; ++i)
		{
			uint16 PartIndex = *mm::Mem::Offset<uint16>(BinData, BinCollider->TestPartIndicesOffset, i);

			if (idcoli::Primitive::TestCheckBox(InResult, InInput, Parts[PartIndex].PrimitiveType, Parts[PartIndex].Primitive))
			{
				return true;
			}
		}

		return false;
	}
	else
	{
		return idcoli::Primitive::TestCheckBox(InResult, InInput, PrimitiveType, Primitive);
	}
}

bool idcoli::ObjChar::TestCheckLine(idcoli::Result& InResult, const idcoli::Input& InInput) const
{
	if (not IsTestValid(InResult, InInput))
	{
		return false;
	}

	if (IsMultiPart())
	{
		for (uint32 i = 0; i < BinCollider->TestPartIndicesCount; ++i)
		{
			uint16 PartIndex = *mm::Mem::Offset<uint16>(BinData, BinCollider->TestPartIndicesOffset, i);

			if (idcoli::Primitive::TestCheckLine(InResult, InInput, Parts[PartIndex].PrimitiveType, Parts[PartIndex].Primitive))
			{
				return true;
			}
		}

		return false;
	}
	else
	{
		return idcoli::Primitive::TestCheckLine(InResult, InInput, PrimitiveType, Primitive);
	}
}

bool idcoli::ObjChar::TestResultSphere(idcoli::Result& InResult, const idcoli::Input& InInput) const
{
	if (not IsTestValid(InResult, InInput))
	{
		return false;
	}

	if (IsMultiPart())
	{
		bool bAnyHit = false;

		for (uint32 i = 0; i < BinCollider->TestPartIndicesCount; ++i)
		{
			uint16 PartIndex = *mm::Mem::Offset<uint16>(BinData, BinCollider->TestPartIndicesOffset, i);

			bAnyHit |= idcoli::Primitive::TestResultSphere(InResult, InInput, Parts[PartIndex].PrimitiveType, Parts[PartIndex].Primitive);
		}

		return bAnyHit;
	}
	else
	{
		return idcoli::Primitive::TestResultSphere(InResult, InInput, PrimitiveType, Primitive);
	}
}

bool idcoli::ObjChar::TestResultCapsule(idcoli::Result& InResult, const idcoli::Input& InInput) const
{
	if (not IsTestValid(InResult, InInput))
	{
		return false;
	}

	if (IsMultiPart())
	{
		bool bAnyHit = false;

		for (uint32 i = 0; i < BinCollider->TestPartIndicesCount; ++i)
		{
			uint16 PartIndex = *mm::Mem::Offset<uint16>(BinData, BinCollider->TestPartIndicesOffset, i);

			bAnyHit |= idcoli::Primitive::TestResultCapsule(InResult, InInput, Parts[PartIndex].PrimitiveType, Parts[PartIndex].Primitive);
		}

		return bAnyHit;
	}
	else
	{
		return idcoli::Primitive::TestResultCapsule(InResult, InInput, PrimitiveType, Primitive);
	}
}

bool idcoli::ObjChar::TestResultLine(idcoli::Result& InResult, const idcoli::Input& InInput) const
{
	if (not IsTestValid(InResult, InInput))
	{
		return false;
	}

	if (IsMultiPart())
	{
		bool bAnyHit = false;

		for (uint32 i = 0; i < BinCollider->TestPartIndicesCount; ++i)
		{
			uint16 PartIndex = *mm::Mem::Offset<uint16>(BinData, BinCollider->TestPartIndicesOffset, i);

			bAnyHit |= idcoli::Primitive::TestResultLine(InResult, InInput, Parts[PartIndex].PrimitiveType, Parts[PartIndex].Primitive);
		}

		return bAnyHit;
	}
	else
	{
		return idcoli::Primitive::TestResultLine(InResult, InInput, PrimitiveType, Primitive);
	}
}

bool idcoli::ObjChar::TestTypeSphere(idcoli::Result& InResult, const idcoli::Input& InInput, idcoli::CheckType InType) const
{
	if (not IsTestValid(InResult, InInput))
	{
		return false;
	}

	if (IsMultiPart())
	{
		bool bAnyHit = false;

		if (InType == idcoli::CheckType_WallShape)
		{
			for (uint32 i = 0; i < BinCollider->ShapePartIndicesCount; ++i)
			{
				uint16 PartIndex = *mm::Mem::Offset<uint16>(BinData, BinCollider->ShapePartIndicesOffset, i);

				bAnyHit |= idcoli::Primitive::TestResultSphere(InResult, InInput, Parts[PartIndex].PrimitiveType, Parts[PartIndex].Primitive);
			}

			for (uint32 i = 0; i < BinCollider->WallPartIndicesCount; ++i)
			{
				uint16 PartIndex = *mm::Mem::Offset<uint16>(BinData, BinCollider->WallPartIndicesOffset, i);

				bAnyHit |= idcoli::Primitive::TestResultSphere(InResult, InInput, Parts[PartIndex].PrimitiveType, Parts[PartIndex].Primitive);
			}
		}
		else if (InType == idcoli::CheckType_Floor)
		{
			for (uint32 i = 0; i < BinCollider->TestPartIndicesCount; ++i)
			{
				uint16 PartIndex = *mm::Mem::Offset<uint16>(BinData, BinCollider->TestPartIndicesOffset, i);

				bAnyHit |= idcoli::Primitive::TestResultSphere(InResult, InInput, Parts[PartIndex].PrimitiveType, Parts[PartIndex].Primitive);
			}
		}

		return bAnyHit;
	}
	else
	{
		if (InType == idcoli::CheckType_WallBase and not IsInvert())
		{
			return false;
		}
		else if (InType == idcoli::CheckType_WallShape and IsInvert())
		{
			return false;
		}

		return idcoli::Primitive::TestResultSphere(InResult, InInput, PrimitiveType, Primitive);
	}
}

bool idcoli::ObjChar::TestTypeCapsule(idcoli::Result& InResult, const idcoli::Input& InInput, idcoli::CheckType InType) const
{
	if (not IsTestValid(InResult, InInput))
	{
		return false;
	}

	if (IsMultiPart())
	{
		bool bAnyHit = false;

		if (InType == idcoli::CheckType_WallShape)
		{
			for (uint32 i = 0; i < BinCollider->ShapePartIndicesCount; ++i)
			{
				uint16 PartIndex = *mm::Mem::Offset<uint16>(BinData, BinCollider->ShapePartIndicesOffset, i);

				bAnyHit |= idcoli::Primitive::TestResultCapsule(InResult, InInput, Parts[PartIndex].PrimitiveType, Parts[PartIndex].Primitive);
			}

			for (uint32 i = 0; i < BinCollider->WallPartIndicesCount; ++i)
			{
				uint16 PartIndex = *mm::Mem::Offset<uint16>(BinData, BinCollider->WallPartIndicesOffset, i);

				bAnyHit |= idcoli::Primitive::TestResultCapsule(InResult, InInput, Parts[PartIndex].PrimitiveType, Parts[PartIndex].Primitive);
			}
		}
		else if (InType == idcoli::CheckType_Floor)
		{
			for (uint32 i = 0; i < BinCollider->TestPartIndicesCount; ++i)
			{
				uint16 PartIndex = *mm::Mem::Offset<uint16>(BinData, BinCollider->TestPartIndicesOffset, i);

				bAnyHit |= idcoli::Primitive::TestResultCapsule(InResult, InInput, Parts[PartIndex].PrimitiveType, Parts[PartIndex].Primitive);
			}
		}

		return bAnyHit;
	}
	else
	{
		if (InType == idcoli::CheckType_WallBase and not IsInvert())
		{
			return false;
		}
		else if (InType == idcoli::CheckType_WallShape and IsInvert())
		{
			return false;
		}

		return idcoli::Primitive::TestResultCapsule(InResult, InInput, PrimitiveType, Primitive);
	}
}

bool idcoli::ObjChar::TestTypeLine(idcoli::Result& InResult, const idcoli::Input& InInput, idcoli::CheckType InType) const
{
	if (not IsTestValid(InResult, InInput))
	{
		return false;
	}

	if (IsMultiPart())
	{
		bool bAnyHit = false;

		if (InType == idcoli::CheckType_WallShape)
		{
			for (uint32 i = 0; i < BinCollider->ShapePartIndicesCount; ++i)
			{
				uint16 PartIndex = *mm::Mem::Offset<uint16>(BinData, BinCollider->ShapePartIndicesOffset, i);

				bAnyHit |= idcoli::Primitive::TestResultLine(InResult, InInput, Parts[PartIndex].PrimitiveType, Parts[PartIndex].Primitive);
			}
		}
		else if (InType == idcoli::CheckType_WallBase)
		{
			for (uint32 i = 0; i < BinCollider->WallPartIndicesCount; ++i)
			{
				uint16 PartIndex = *mm::Mem::Offset<uint16>(BinData, BinCollider->WallPartIndicesOffset, i);

				bAnyHit |= idcoli::Primitive::TestResultLine(InResult, InInput, Parts[PartIndex].PrimitiveType, Parts[PartIndex].Primitive);
			}
		}
		else if (InType == idcoli::CheckType_Floor)
		{
			for (uint32 i = 0; i < BinCollider->TestPartIndicesCount; ++i)
			{
				uint16 PartIndex = *mm::Mem::Offset<uint16>(BinData, BinCollider->TestPartIndicesOffset, i);

				bAnyHit |= idcoli::Primitive::TestResultLine(InResult, InInput, Parts[PartIndex].PrimitiveType, Parts[PartIndex].Primitive);
			}
		}

		return bAnyHit;
	}
	else
	{
		if (InType == idcoli::CheckType_WallBase and not IsInvert())
		{
			return false;
		}
		else if (InType == idcoli::CheckType_WallShape and IsInvert())
		{
			return false;
		}

		return idcoli::Primitive::TestResultLine(InResult, InInput, PrimitiveType, Primitive);
	}
}

bool idcoli::ObjChar::IsTestValid(const idcoli::Result& InResult, const idcoli::Input& InInput) const
{
	if (Material.PropertyBitmap & InResult.OffMaterialPropertyBitmap)
	{
		return false;
	}

	if (not IsState(idcoli::ObjState_CollisionChar))
	{
		return false;
	}

	if (IsReleaseAll())
	{
		return false;
	}

	if (InInput.MinSizeSqr != 0.0f and mm::Vec3::LengthSqr((AABB.Max - AABB.Min) * 0.5f) <= InInput.MinSizeSqr)
	{
		return false;
	}

	return true;
}

void idcoli::ObjChar::SetSweepPriority(uint32 InPriority)
{
	SweepPriority = InPriority;
}

bool idcoli::ObjChar::SweepUpdate()
{
	if (not IsActive())
	{
		return false;
	}

	bool bAnyUpdate = false;

	for (uint32 i = 0; i < idcoli::SWEEP_AXIS_COUNT; ++i)
	{
		bAnyUpdate |= SweepUpdate(i);
	}

	Flags.Set(idcoli::ObjFlag_SweepUpdate);

	return bAnyUpdate;
}

bool idcoli::ObjChar::SweepUpdate(uint32 InAxis)
{
	idcoli::ObjChar* NewNextObj = nullptr;
	idcoli::ObjChar* IterObj = SweepPrev[InAxis];

	while (IterObj)
	{
		if (AABB.Min[idcoli::SWEEP_AABB_AXIS[InAxis]] >= IterObj->AABB.Min[idcoli::SWEEP_AABB_AXIS[InAxis]])
		{
			break;
		}

		NewNextObj = IterObj;
		IterObj = IterObj->SweepPrev[InAxis];
	}

	if (NewNextObj)
	{
		if (SweepNext[InAxis])
		{
			SweepNext[InAxis]->SweepPrev[InAxis] = SweepPrev[InAxis];
		}

		SweepPrev[InAxis]->SweepNext[InAxis] = SweepNext[InAxis];

		if (NewNextObj->SweepPrev[InAxis])
		{
			NewNextObj->SweepPrev[InAxis]->SweepNext[InAxis] = this;
		}

		SweepPrev[InAxis] = NewNextObj->SweepPrev[InAxis];
		SweepNext[InAxis] = NewNextObj;

		NewNextObj->SweepPrev[InAxis] = this;

		return true;
	}

	idcoli::ObjChar* NewPrevObj = nullptr;

	IterObj = SweepNext[InAxis];

	while (IterObj)
	{
		if (AABB.Min[idcoli::SWEEP_AABB_AXIS[InAxis]] <= IterObj->AABB.Min[idcoli::SWEEP_AABB_AXIS[InAxis]])
		{
			break;
		}

		NewPrevObj = IterObj;
		IterObj = IterObj->SweepNext[InAxis];
	}

	if (NewPrevObj)
	{
		if (SweepPrev[InAxis])
		{
			SweepPrev[InAxis]->SweepNext[InAxis] = SweepNext[InAxis];
		}

		SweepNext[InAxis]->SweepPrev[InAxis] = SweepPrev[InAxis];

		if (NewPrevObj->SweepNext[InAxis])
		{
			NewPrevObj->SweepNext[InAxis]->SweepPrev[InAxis] = this;
		}

		SweepNext[InAxis] = NewPrevObj->SweepNext[InAxis];
		SweepPrev[InAxis] = NewPrevObj;

		NewPrevObj->SweepNext[InAxis] = this;

		return true;
	}

	return false;
}

void idcoli::ObjChar::SweepTreeMax(uint32 InAxis)
{
	if (IsActive())
	{
		SweepMax[InAxis] = AABB.Max[idcoli::SWEEP_AABB_AXIS[InAxis]];

		if (SweepPrev[InAxis])
		{
			SweepMax[InAxis] = mm::Math::Max(SweepMax[InAxis], SweepPrev[InAxis]->SweepMax[InAxis]);
		}
	}
	else
	{
		if (SweepPrev[InAxis])
		{
			SweepMax[InAxis] = SweepPrev[InAxis]->SweepMax[InAxis];
		}
	}
}

void idcoli::ObjChar::SweepPush(idcoli::ObjChar* InObj)
{
	for (uint32 i = 0; i < idcoli::SWEEP_AXIS_COUNT; ++i)
	{
		SweepPush(InObj, i);
	}
}

void idcoli::ObjChar::SweepPush(idcoli::ObjChar* InObj, uint32 InAxis)
{
	if (InObj)
	{
		SweepPrev[InAxis] = InObj;

		if (InObj->SweepNext[InAxis])
		{
			InObj->SweepNext[InAxis]->SweepPrev[InAxis] = this;
		}

		SweepNext[InAxis] = InObj->SweepNext[InAxis];

		InObj->SweepNext[InAxis] = this;
	}
	else
	{
		SweepPrev[InAxis] = nullptr;
		SweepNext[InAxis] = nullptr;
	}

	SweepMax[InAxis] = 0.0f;
}

void idcoli::ObjChar::SweepPop()
{
	for (uint32 i = 0; i < idcoli::SWEEP_AXIS_COUNT; ++i)
	{
		SweepPop(i);
	}
}

void idcoli::ObjChar::SweepPop(uint32 InAxis)
{
	if (SweepNext[InAxis])
	{
		SweepNext[InAxis]->SweepPrev[InAxis] = SweepPrev[InAxis];
	}

	if (SweepPrev[InAxis])
	{
		SweepPrev[InAxis]->SweepNext[InAxis] = SweepNext[InAxis];
	}

	SweepPrev[InAxis] = nullptr;
	SweepNext[InAxis] = nullptr;
}

idcoli::SweepIterator idcoli::ObjChar::SweeepIterStart(uint32 InAxis, float InContactOffset)
{
	idcoli::SweepIterator Iter;

	Iter.SweepPrev = SweepPrev[InAxis];
	Iter.SweepNext = SweepNext[InAxis];
	Iter.Axis = InAxis;
	Iter.AABBAxis = idcoli::SWEEP_AABB_AXIS[InAxis];
	Iter.ContactOffset = InContactOffset;

	return Iter;
}

idcoli::ObjChar* idcoli::ObjChar::SweepIterNext(idcoli::SweepIterator& InIter)
{
	while (idcoli::ObjChar* SweepObj = InIter.SweepNext)
	{
		InIter.SweepNext = SweepObj->SweepNext[InIter.Axis];

		if (SweepObj->IsSweepUpdate())
		{
			if ((AABB.Max[InIter.AABBAxis] + InIter.ContactOffset) >= SweepObj->AABB.Min[InIter.AABBAxis])
			{
				if (SweepPriority <= SweepObj->SweepPriority)
				{
					return SweepObj;
				}
			}
			else
			{
				InIter.SweepNext = nullptr;
			}
		}
	}

	while (idcoli::ObjChar* SweepObj = InIter.SweepPrev)
	{
		InIter.SweepPrev = SweepObj->SweepPrev[InIter.Axis];

		if (SweepObj->IsSweepUpdate())
		{
			if ((AABB.Min[InIter.AABBAxis] - InIter.ContactOffset) <= SweepObj->AABB.Max[InIter.AABBAxis])
			{
				if (SweepPriority <= SweepObj->SweepPriority)
				{
					return SweepObj;
				}
			}
			else if ((AABB.Min[InIter.AABBAxis] - InIter.ContactOffset) > SweepObj->SweepMax[InIter.Axis])
			{
				InIter.SweepPrev = nullptr;
			}
		}
	}

	return nullptr;
}

idcoli::ObjChar* idcoli::ObjChar::GetSweepNext(uint32 InAxis) const
{
	return SweepNext[InAxis];
}

idcoli::ObjChar* idcoli::ObjChar::GetSweepPrev(uint32 InAxis) const
{
	return SweepPrev[InAxis];
}

bool idcoli::ObjChar::IsSweepUpdate() const
{
	return Flags.Test(idcoli::ObjFlag_SweepUpdate);
}

uint32 idcoli::ObjChar::GetSweepPriority() const
{
	return SweepPriority;
}
