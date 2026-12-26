#include "QueryGrand.h"

#include "InputUtil.h"
#include "Manager.h"
#include "ObjGrand.h"
#include "Query.h"

idcoli::QueryGrand::QueryGrand(const idcoli::GrandWork* InGrandWork)
{
	Work = InGrandWork;
	InstanceData = nullptr;
}

idcoli::QueryGrand::QueryGrand(const idcoli::GrandWork* InGrandWork, const idcoli::bin::InstanceData* InInstanceData)
{
	Work = InGrandWork;
	InstanceData = InInstanceData;
}

idcoli::QueryGrand::~QueryGrand()
{
}

bool idcoli::QueryGrand::TestSphere(idcoli::Result& InResult, const idcoli::Input& InInput, bool bInWall)
{
	Result = &InResult;
	Input = &InInput;

	BoundsCheckFunc = &idcoli::QueryGrand::BoundsBounds;
	PoliCheckFunc = &idcoli::QueryGrand::PoliSphere;
	InstCheckFunc = &idcoli::QueryGrand::InstSphere;
	InstTreeCheckFunc = &idcoli::QueryGrand::InstTreeSphere;
	LengthCheckFunc = bInWall ? &idcoli::QueryGrand::LengthWallSphere : &idcoli::QueryGrand::LengthSphere;

	if (InResult.Type == idcoli::ResultType_Check)
	{
		TreeCheckFunc = &idcoli::QueryGrand::TreeTestCheck;
		HitFunc = nullptr;
		HitInstFunc = nullptr;
		ForceFunc = &idcoli::QueryGrand::ForceNo;
		ForceInstFunc = &idcoli::QueryGrand::ForceNo;

		return TestCheck();
	}
	else
	{
		TreeCheckFunc = &idcoli::QueryGrand::TreeTestResult;

		if (InResult.Type == idcoli::ResultType_ResultOne)
		{
			HitFunc = InstanceData ? &idcoli::QueryGrand::HitNearInst : &idcoli::QueryGrand::HitNear;
			HitInstFunc = &idcoli::QueryGrand::HitNearInst;
		}
		else
		{
			HitFunc = InstanceData ? &idcoli::QueryGrand::HitInst : &idcoli::QueryGrand::Hit;
			HitInstFunc = &idcoli::QueryGrand::HitInst;
		}

		if (Result->bReturnForce)
		{
			ForceFunc = InstanceData ? &idcoli::QueryGrand::ForceInst : &idcoli::QueryGrand::Force;
			ForceInstFunc = &idcoli::QueryGrand::ForceInst;
		}
		else
		{
			ForceFunc = &idcoli::QueryGrand::ForceNo;
			ForceInstFunc = &idcoli::QueryGrand::ForceNo;
		}

		return TestResult();
	}
}

bool idcoli::QueryGrand::TestCapsule(idcoli::Result& InResult, const idcoli::Input& InInput, bool bInWall)
{
	Result = &InResult;
	Input = &InInput;

	BoundsCheckFunc = &idcoli::QueryGrand::BoundsBounds;
	PoliCheckFunc = &idcoli::QueryGrand::PoliCapsule;
	InstCheckFunc = &idcoli::QueryGrand::InstCapsule;
	InstTreeCheckFunc = &idcoli::QueryGrand::InstTreeCapsule;
	LengthCheckFunc = &idcoli::QueryGrand::LengthLine;
	LengthCheck2Func = bInWall  ? &idcoli::QueryGrand::LengthWallSphere : &idcoli::QueryGrand::LengthSphere;

	if (InResult.Type == idcoli::ResultType_Check)
	{
		TreeCheckFunc = &idcoli::QueryGrand::TreeTestCheck;
		HitFunc = nullptr;
		HitInstFunc = nullptr;
		ForceFunc = &idcoli::QueryGrand::ForceNo;
		ForceInstFunc = &idcoli::QueryGrand::ForceNo;

		return TestCheck();
	}
	else
	{
		TreeCheckFunc = &idcoli::QueryGrand::TreeTestResult;

		if (InResult.Type == idcoli::ResultType_ResultOne)
		{
			HitFunc = InstanceData ? &idcoli::QueryGrand::HitNearInst : &idcoli::QueryGrand::HitNear;
			HitInstFunc = &idcoli::QueryGrand::HitNearInst;
		}
		else
		{
			HitFunc = InstanceData ? &idcoli::QueryGrand::HitInst : &idcoli::QueryGrand::Hit;
			HitInstFunc = &idcoli::QueryGrand::HitInst;
		}

		if (Result->bReturnForce)
		{
			ForceFunc = InstanceData ? &idcoli::QueryGrand::ForceInst : &idcoli::QueryGrand::Force;
			ForceInstFunc = &idcoli::QueryGrand::ForceInst;
		}
		else
		{
			ForceFunc = &idcoli::QueryGrand::ForceNo;
			ForceInstFunc = &idcoli::QueryGrand::ForceNo;
		}

		return TestResult();
	}
}

bool idcoli::QueryGrand::TestLine(idcoli::Result& InResult, const idcoli::Input& InInput)
{
	Result = &InResult;
	Input = &InInput;

	BoundsCheckFunc = &idcoli::QueryGrand::BoundsLine;
	PoliCheckFunc = &idcoli::QueryGrand::PoliLine;
	InstCheckFunc = &idcoli::QueryGrand::InstLine;
	InstTreeCheckFunc = &idcoli::QueryGrand::InstTreeLine;
	LengthCheckFunc = &idcoli::QueryGrand::LengthLine;

	if (InResult.Type == idcoli::ResultType_Check)
	{
		TreeCheckFunc = &idcoli::QueryGrand::TreeTestCheck;
		HitFunc = nullptr;
		HitInstFunc = nullptr;
		ForceFunc = &idcoli::QueryGrand::ForceNo;
		ForceInstFunc = &idcoli::QueryGrand::ForceNo;

		return TestCheck();
	}
	else
	{
		TreeCheckFunc = &idcoli::QueryGrand::TreeTestResult;

		if (InResult.Type == idcoli::ResultType_ResultOne)
		{
			HitFunc = InstanceData ? &idcoli::QueryGrand::HitNearInst : &idcoli::QueryGrand::HitNear;
			HitInstFunc = &idcoli::QueryGrand::HitNearInst;
		}
		else
		{
			HitFunc = InstanceData ? &idcoli::QueryGrand::HitInst : &idcoli::QueryGrand::Hit;
			HitInstFunc = &idcoli::QueryGrand::HitInst;
		}

		if (Result->bReturnForce)
		{
			ForceFunc = InstanceData ? &idcoli::QueryGrand::ForceInst : &idcoli::QueryGrand::Force;
			ForceInstFunc = &idcoli::QueryGrand::ForceInst;
		}
		else
		{
			ForceFunc = &idcoli::QueryGrand::ForceNo;
			ForceInstFunc = &idcoli::QueryGrand::ForceNo;
		}

		return TestResult();
	}
}

bool idcoli::QueryGrand::TestWallSphere(idcoli::Result& InResult, const idcoli::Input& InInput, bool bInMoveObj)
{
	Result = &InResult;
	Input = &InInput;

	BoundsCheckFunc = &idcoli::QueryGrand::BoundsBounds;
	PoliCheckFunc = &idcoli::QueryGrand::PoliSphere;
	InstCheckFunc = &idcoli::QueryGrand::InstSphere;
	InstTreeCheckFunc = &idcoli::QueryGrand::InstTreeSphere;
	LengthCheckFunc = &idcoli::QueryGrand::LengthWallSphere;
	TreeCheckFunc = &idcoli::QueryGrand::TreeTestResult;

	if (InResult.Type == idcoli::ResultType_ResultOne)
	{
		HitFunc = InstanceData ? &idcoli::QueryGrand::HitNearInst : &idcoli::QueryGrand::HitNear;
		HitInstFunc = &idcoli::QueryGrand::HitNearInst;
	}
	else
	{
		HitFunc = InstanceData ? &idcoli::QueryGrand::HitInst : &idcoli::QueryGrand::Hit;
		HitInstFunc = &idcoli::QueryGrand::HitInst;
	}

	if (Result->bReturnForce)
	{
		ForceFunc = InstanceData ? &idcoli::QueryGrand::ForceInst : &idcoli::QueryGrand::Force;
		ForceInstFunc = &idcoli::QueryGrand::ForceInst;
	}
	else
	{
		ForceFunc = &idcoli::QueryGrand::ForceNo;
		ForceInstFunc = &idcoli::QueryGrand::ForceNo;
	}

	return TestWall(bInMoveObj);
}

bool idcoli::QueryGrand::TestWallCapsule(idcoli::Result& InResult, const idcoli::Input& InInput, bool bInMoveObj)
{
	Result = &InResult;
	Input = &InInput;

	BoundsCheckFunc = &idcoli::QueryGrand::BoundsBounds;
	PoliCheckFunc = &idcoli::QueryGrand::PoliCapsule;
	InstCheckFunc = &idcoli::QueryGrand::InstCapsule;
	InstTreeCheckFunc = &idcoli::QueryGrand::InstTreeCapsule;
	LengthCheckFunc = &idcoli::QueryGrand::LengthLine;
	LengthCheck2Func = &idcoli::QueryGrand::LengthWallSphere;
	TreeCheckFunc = &idcoli::QueryGrand::TreeTestResult;

	if (InResult.Type == idcoli::ResultType_ResultOne)
	{
		HitFunc = InstanceData ? &idcoli::QueryGrand::HitNearInst : &idcoli::QueryGrand::HitNear;
		HitInstFunc = &idcoli::QueryGrand::HitNearInst;
	}
	else
	{
		HitFunc = InstanceData ? &idcoli::QueryGrand::HitInst : &idcoli::QueryGrand::Hit;
		HitInstFunc = &idcoli::QueryGrand::HitInst;
	}

	if (Result->bReturnForce)
	{
		ForceFunc = InstanceData ? &idcoli::QueryGrand::ForceInst : &idcoli::QueryGrand::Force;
		ForceInstFunc = &idcoli::QueryGrand::ForceInst;
	}
	else
	{
		ForceFunc = &idcoli::QueryGrand::ForceNo;
		ForceInstFunc = &idcoli::QueryGrand::ForceNo;
	}

	return TestWall(bInMoveObj);
}

bool idcoli::QueryGrand::TestCheck()
{
	if (Work->SubTreesCount)
	{
		idcoli::Manager& Manager = idcoli::Manager::Get();

		for (uint32 i = 0; i < Work->SubTreesCount; ++i)
		{
			const idcoli::bin::SubTree* SubTree = &Work->SubTrees[i];

			if (not Manager.IsHidePartId(SubTree->PartId))
			{
				if (not (SubTree->Flags & idcoli::bin::SubTreeFlag_Condition) or Manager.IsSubTreeConditionId(SubTree->ConditionId))
				{
					if (TreeCheckFunc(this, SubTree->TreeNodeIndex))
					{
						return true;
					}
				}
			}
		}
	}
	else
	{
		if (TreeCheckFunc(this, 0))
		{
			return true;
		}
	}

	if (Work->PartCount)
	{
		idcoli::Tree* PartTree = Work->PartTree_Dbl[Work->PartDblNow];
		idcoli::TreeIterator Iter = PartTree->IterStart(Input->AABB);

		while (idcoli::GrandPart* IterPart = PartTree->IterNext<idcoli::GrandPart>(Iter))
		{
			Result->QueryObjUserData = IterPart->UserData;

			if (InstTreeCheckFunc(this, &IterPart->InstanceData, &IterPart->InstanceInfo))
			{
				return true;
			}
		}
	}

	return false;
}

bool idcoli::QueryGrand::TestResult()
{
	bool bAnyHit = false;

	if (Work->SubTreesCount)
	{
		idcoli::Manager& Manager = idcoli::Manager::Get();

		for (uint32 i = 0; i < Work->SubTreesCount; ++i)
		{
			const idcoli::bin::SubTree* SubTree = &Work->SubTrees[i];

			if (not Manager.IsHidePartId(SubTree->PartId))
			{
				if (not (SubTree->Flags & idcoli::bin::SubTreeFlag_Condition) or Manager.IsSubTreeConditionId(SubTree->ConditionId))
				{
					bAnyHit |= TreeCheckFunc(this, SubTree->TreeNodeIndex);
				}
			}
		}
	}
	else
	{
		bAnyHit |= TreeCheckFunc(this, 0);
	}

	if (Work->PartCount)
	{
		idcoli::Tree* PartTree = Work->PartTree_Dbl[Work->PartDblNow];
		idcoli::TreeIterator Iter = PartTree->IterStart(Input->AABB);

		while (idcoli::GrandPart* IterPart = PartTree->IterNext<idcoli::GrandPart>(Iter))
		{
			Result->QueryObjUserData = IterPart->UserData;

			bAnyHit |= InstTreeCheckFunc(this, &IterPart->InstanceData, &IterPart->InstanceInfo);
		}
	}

	return bAnyHit;
}

bool idcoli::QueryGrand::TestWall(bool bInMoveObj)
{
	bool bAnyHit = false;

	if (bInMoveObj)
	{
		if (Work->PartCount)
		{
			idcoli::Tree* PartTree = Work->PartTree_Dbl[Work->PartDblNow];
			idcoli::TreeIterator Iter = PartTree->IterStart(Input->AABB);

			while (idcoli::GrandPart* IterPart = PartTree->IterNext<idcoli::GrandPart>(Iter))
			{
				Result->QueryObjUserData = IterPart->UserData;

				bAnyHit |= InstTreeCheckFunc(this, &IterPart->InstanceData, &IterPart->InstanceInfo);
			}
		}
	}
	else
	{
		if (Work->SubTreesCount)
		{
			idcoli::Manager& Manager = idcoli::Manager::Get();

			for (uint32 i = 0; i < Work->SubTreesCount; ++i)
			{
				const idcoli::bin::SubTree* SubTree = &Work->SubTrees[i];

				if (not Manager.IsHidePartId(SubTree->PartId))
				{
					if (not (SubTree->Flags & idcoli::bin::SubTreeFlag_Condition) or Manager.IsSubTreeConditionId(SubTree->ConditionId))
					{
						bAnyHit |= TreeCheckFunc(this, SubTree->TreeNodeIndex);
					}
				}
			}
		}
		else
		{
			bAnyHit |= TreeCheckFunc(this, 0);
		}
	}

	return bAnyHit;
}

bool idcoli::QueryGrand::InstTreeCheck(const idcoli::Input& InInput, const idcoli::bin::InstanceData* InInstanceData, const idcoli::bin::InstanceInfo* InInstanceInfo)
{
	const idcoli::Input* PrevInput = Input;
	const idcoli::bin::InstanceData* PrevInstanceData = InstanceData;
	auto PrevHitFunc = HitFunc;
	auto PrevForceFunc = ForceFunc;

	Input = &InInput;
	InstanceData = InInstanceData;
	HitFunc = HitInstFunc;
	ForceFunc = ForceInstFunc;

	bool bHit = TreeCheckFunc(this, Work->InstanceTrees[InInstanceInfo->TreeIndex].TreeNodeIndex);

	Input = PrevInput;
	InstanceData = PrevInstanceData;
	HitFunc = PrevHitFunc;
	ForceFunc = PrevForceFunc;

	return bHit;
}

bool idcoli::QueryGrand::BoundsMinSize(const idcoli::AABB& InBounds)
{
	if (Input->MinSizeSqr != 0.0f)
	{
		if (mm::Vec3::LengthSqr((InBounds.Max - InBounds.Min) * 0.5f) <= Input->MinSizeSqr)
		{
			return false;
		}
	}

	return true;
}

bool idcoli::QueryGrand::BoundsLine(const idcoli::AABB& InBounds)
{
	if (not idcoli::AABB::IntersectsAABB(InBounds, Input->AABB))
	{
		return false;
	}

	if (not idcoli::AABB::IntersectsOBB(InBounds, Input->OBB))
	{
		return false;
	}

	return true;
}

bool idcoli::QueryGrand::BoundsBounds(const idcoli::AABB& InBounds)
{
	return idcoli::AABB::IntersectsAABB(InBounds, Input->AABB);
}

bool idcoli::QueryGrand::TreeTestCheck(uint32 InIndex)
{
	idcoli::AABB AABB;

	idcoli::AABB::Create(AABB, Work->TreeNodeBounds[InIndex].Min, Work->TreeNodeBounds[InIndex].Max);

	if (not BoundsCheckFunc(this, AABB))
	{
		return false;
	}

	const idcoli::bin::TreeNode* TreeNode = &Work->TreeNodes[InIndex];
	const uint16* Indices = mm::Mem::Offset<uint16>(Work->BinHeader, TreeNode->IndicesOffset);

	if (TreeNode->PoliCount)
	{
		uint32 Index = Work->PoliIndexTables[TreeNode->PoliTableIndex] + *Indices++;

		for (uint32 i = 0; i < TreeNode->PoliCount; ++i)
		{
			if (PoliCheckFunc(this, Index + i))
			{
				return true;
			}
		}
	}

	if (TreeNode->InstanceCount)
	{
		uint32 Index = *Indices++;

		for (uint32 i = 0; i < TreeNode->InstanceCount; ++i)
		{
			if (InstCheckFunc(this, Index + i))
			{
				return true;
			}
		}
	}

	if (TreeNode->TreeNodeCount)
	{
		uint32 Index = Work->TreeNodeIndexTables[TreeNode->TreeNodeTableIndex] + *Indices++;

		for (uint32 i = 0; i < TreeNode->TreeNodeCount; ++i)
		{
			if (TreeCheckFunc(this, Index + i))
			{
				return true;
			}
		}
	}

	return false;
}

bool idcoli::QueryGrand::TreeTestResult(uint32 InIndex)
{
	idcoli::AABB AABB;

	idcoli::AABB::Create(AABB, Work->TreeNodeBounds[InIndex].Min, Work->TreeNodeBounds[InIndex].Max);

	if (not BoundsCheckFunc(this, AABB))
	{
		return false;
	}

	bool bAnyHit = false;
	const idcoli::bin::TreeNode* TreeNode = &Work->TreeNodes[InIndex];
	const uint16* Indices = mm::Mem::Offset<uint16>(Work->BinHeader, TreeNode->IndicesOffset);

	if (TreeNode->PoliCount)
	{
		uint32 Index = Work->PoliIndexTables[TreeNode->PoliTableIndex] + *Indices++;

		for (uint32 i = 0; i < TreeNode->PoliCount; ++i)
		{
			bAnyHit |= PoliCheckFunc(this, Index + i);
		}
	}

	if (TreeNode->InstanceCount)
	{
		uint32 Index = *Indices++;

		for (uint32 i = 0; i < TreeNode->InstanceCount; ++i)
		{
			bAnyHit |= InstCheckFunc(this, Index + i);
		}
	}

	if (TreeNode->TreeNodeCount)
	{
		uint32 Index = Work->TreeNodeIndexTables[TreeNode->TreeNodeTableIndex] + *Indices++;

		for (uint32 i = 0; i < TreeNode->TreeNodeCount; ++i)
		{
			bAnyHit |= TreeCheckFunc(this, Index + i);
		}
	}

	return bAnyHit;
}

bool idcoli::QueryGrand::PoliLine(uint32 InIndex)
{
	idcoli::Hit Hit;
	const idcoli::bin::Poli* Poli = &Work->Polis[InIndex];

	Hit.Material = &Work->Materials[Poli->MaterialIndex];

	if (Hit.Material->PropertyBitmap & Result->OffMaterialPropertyBitmap)
	{
		return false;
	}

	if (not Poli->TriangleCount)
	{
		return false;
	}

	const uint16* NormalIndices = mm::Mem::Offset<uint16>(Work->BinHeader, Poli->IndicesOffset);
	const uint16* PointIndices = mm::Mem::Offset<uint16>(Work->BinHeader, Poli->IndicesOffset, Poli->TriangleCount);
	const idcoli::bin::Normal* NormalTable = Work->NormalTables[Poli->NormalTableIndex];
	const DirectX::XMFLOAT4* PointTable = Work->PointTables[Poli->PointTableIndex];
	mm::Vec3 P0 = PointTable[PointIndices[0]];

	for (uint32 i = 0; i < Poli->TriangleCount; ++i)
	{
		Hit.Normal = UnpackNormal(&NormalTable[NormalIndices[i]]);

		float CosAngle = mm::Vec3::Dot(Hit.Normal, Input->Vector);

		if (CosAngle == 0.0f)
		{
			continue;
		}

		float Alpha = mm::Vec3::Dot(Hit.Normal, P0 - Input->Position) / CosAngle;

		if (not LengthCheckFunc(this, Alpha))
		{
			continue;
		}

		Hit.Position = Input->Position + Input->Vector * Alpha;

		bool bHit = false;
		mm::Vec3 P1 = PointTable[PointIndices[i + 1]];
		mm::Vec3 P2 = PointTable[PointIndices[i + 2]];
		mm::Vec3 N01 = mm::Vec3::Cross(P0 - Hit.Position, P1 - Hit.Position);
		mm::Vec3 N12 = mm::Vec3::Cross(P1 - Hit.Position, P2 - Hit.Position);
		mm::Vec3 N20 = mm::Vec3::Cross(P2 - Hit.Position, P0 - Hit.Position);

		if (mm::Vec3::Dot(N12, N20) >= 0.0f and mm::Vec3::Dot(N12, N01) >= 0.0f)
		{
			bHit = true;
		}
		else
		{
			mm::Vec3 Points[3] =
			{
				P0,
				P1,
				P2,
			};

			for (uint32 j = 0; j < 3; ++j)
			{
				mm::Vec3 ClosestPoint;

				mm::Math::ClosestPointLinePoint(ClosestPoint, Points[(j + 0) % 3], Points[(j + 1) % 3], Hit.Position);

				if (mm::Vec3::DistanceSqr(ClosestPoint, Hit.Position) <= 0.0001f)
				{
					bHit = true;

					break;
				}
			}
		}

		if (bHit)
		{
			if (not HitFunc)
			{
				if (Result->UserCallback)
				{
					Result->UserCallback->HitCheck(Result->QueryObjUserData);
				}

				return true;
			}

			HitFunc(this, Hit, Poli, Input->Length * Alpha);

			return true;
		}
	}

	return false;
}

bool idcoli::QueryGrand::PoliSphere(uint32 InIndex)
{
	idcoli::Hit Hit;
	const idcoli::bin::Poli* Poli = &Work->Polis[InIndex];

	Hit.Material = &Work->Materials[Poli->MaterialIndex];

	if (Hit.Material->PropertyBitmap & Result->OffMaterialPropertyBitmap)
	{
		return false;
	}

	if (not Poli->TriangleCount)
	{
		return false;
	}

	const uint16* NormalIndices = mm::Mem::Offset<uint16>(Work->BinHeader, Poli->IndicesOffset);
	const uint16* PointIndices = mm::Mem::Offset<uint16>(Work->BinHeader, Poli->IndicesOffset, Poli->TriangleCount);
	const idcoli::bin::Normal* NormalTable = Work->NormalTables[Poli->NormalTableIndex];
	const DirectX::XMFLOAT4* PointTable = Work->PointTables[Poli->PointTableIndex];
	mm::Vec3 P0 = PointTable[PointIndices[0]];

	bool bAnyHit = false;
	bool bSkipClosingTriangle = false;

	for (uint32 i = 0; i < Poli->TriangleCount; ++i)
	{
		mm::Vec3 P1 = PointTable[PointIndices[i + 1]];
		mm::Vec3 P2 = PointTable[PointIndices[i + 2]];

		Hit.Normal = UnpackNormal(&NormalTable[NormalIndices[i]]);

		float Alpha = mm::Vec3::Dot(Hit.Normal, Input->Position - P0);

		if (not LengthCheckFunc(this, Alpha))
		{
			bSkipClosingTriangle = true;

			continue;
		}

		Hit.Position = Input->Position - Hit.Normal * Alpha;

		mm::Vec3 N01 = mm::Vec3::Cross(P0 - Hit.Position, P1 - Hit.Position);
		mm::Vec3 N12 = mm::Vec3::Cross(P1 - Hit.Position, P2 - Hit.Position);
		mm::Vec3 N20 = mm::Vec3::Cross(P2 - Hit.Position, P0 - Hit.Position);

		if (mm::Vec3::Dot(N12, N20) >= 0.0f and mm::Vec3::Dot(N12, N01) >= 0.0f)
		{
			if (not HitFunc)
			{
				if (Result->UserCallback)
				{
					Result->UserCallback->HitCheck(Result->QueryObjUserData);
				}

				return true;
			}

			HitFunc(this, Hit, Poli, mm::Math::Abs(Alpha));

			bAnyHit = true;
			bSkipClosingTriangle = true;
		}
		else
		{
			mm::Math::ClosestPointLinePoint(Hit.Position, P1, P2, Input->Position);

			mm::Vec3 Vector = Input->Position - Hit.Position;
			float DistanceSqr = mm::Vec3::LengthSqr(Vector);

			if (DistanceSqr < Input->Param2)
			{
				if (not HitFunc)
				{
					if (Result->UserCallback)
					{
						Result->UserCallback->HitCheck(Result->QueryObjUserData);
					}

					return true;
				}

				if (Result->HitEdgeBitmap and Result->HitCount < Result->HitBufferSize)
				{
					mm::Bit::Set(Result->HitEdgeBitmap, Result->HitCount);
				}

				float Distance = 0.0f;

				if (DistanceSqr >= 0.0001f)
				{
					Distance = mm::Math::Sqrt(DistanceSqr);
					Hit.Normal = Vector / Distance;
				}

				HitFunc(this, Hit, Poli, Distance);

				mm::Math::ClosestPointLinePoint(Hit.Position, P0, P1, Input->Position);

				Vector = Input->Position - Hit.Position;
				DistanceSqr = mm::Vec3::LengthSqr(Vector);

				if (DistanceSqr < Input->Param2)
				{
					if (not HitFunc)
					{
						if (Result->UserCallback)
						{
							Result->UserCallback->HitCheck(Result->QueryObjUserData);
						}

						return true;
					}

					if (Result->HitEdgeBitmap and Result->HitCount < Result->HitBufferSize)
					{
						mm::Bit::Set(Result->HitEdgeBitmap, Result->HitCount);
					}

					Distance = 0.0f;

					if (DistanceSqr >= 0.0001f)
					{
						Distance = mm::Math::Sqrt(DistanceSqr);
						Hit.Normal = Vector / Distance;
					}

					HitFunc(this, Hit, Poli, Distance);
				}

				bAnyHit = true;
				bSkipClosingTriangle = true;
			}
			else
			{
				bSkipClosingTriangle = false;
			}
		}
	}

	if (not bSkipClosingTriangle)
	{
		if (PointIndices[Poli->TriangleCount + 1] != PointIndices[1])
		{
			mm::Math::ClosestPointLinePoint(Hit.Position, P0, PointTable[PointIndices[Poli->TriangleCount + 1]], Input->Position);

			mm::Vec3 Vector = Input->Position - Hit.Position;
			float DistanceSqr = mm::Vec3::LengthSqr(Vector);

			if (DistanceSqr < Input->Param2)
			{
				if (not HitFunc)
				{
					if (Result->UserCallback)
					{
						Result->UserCallback->HitCheck(Result->QueryObjUserData);
					}

					return true;
				}

				if (Result->HitEdgeBitmap and Result->HitCount < Result->HitBufferSize)
				{
					mm::Bit::Set(Result->HitEdgeBitmap, Result->HitCount);
				}

				float Distance = mm::Math::Sqrt(DistanceSqr);

				if (Distance >= 0.0001f)
				{
					Hit.Normal = Vector / Distance;
				}
				else
				{
					Hit.Normal = mm::Vec3::UnitY;
				}

				HitFunc(this, Hit, Poli, Distance);

				bAnyHit = true;
			}
		}
	}

	return bAnyHit;
}

bool idcoli::QueryGrand::PoliCapsule(uint32 InIndex)
{
	idcoli::Hit Hit;
	const idcoli::bin::Poli* Poli = &Work->Polis[InIndex];

	Hit.Material = &Work->Materials[Poli->MaterialIndex];

	if (Hit.Material->PropertyBitmap & Result->OffMaterialPropertyBitmap)
	{
		return false;
	}

	if (not Poli->TriangleCount)
	{
		return false;
	}

	const uint16* NormalIndices = mm::Mem::Offset<uint16>(Work->BinHeader, Poli->IndicesOffset);
	const uint16* PointIndices = mm::Mem::Offset<uint16>(Work->BinHeader, Poli->IndicesOffset, Poli->TriangleCount);
	const idcoli::bin::Normal* NormalTable = Work->NormalTables[Poli->NormalTableIndex];
	const DirectX::XMFLOAT4* PointTable = Work->PointTables[Poli->PointTableIndex];
	mm::Vec3 P0 = PointTable[PointIndices[0]];

	bool bAnyHit = false;
	bool bSkipClosingTriangle = false;

	for (uint32 i = 0; i < Poli->TriangleCount; ++i)
	{
		mm::Vec3 P1 = PointTable[PointIndices[i + 1]];
		mm::Vec3 P2 = PointTable[PointIndices[i + 2]];

		Hit.Normal = UnpackNormal(&NormalTable[NormalIndices[i]]);

		float CosAngle = mm::Vec3::Dot(Hit.Normal, Input->Vector);

		if (CosAngle != 0.0f)
		{
			float AlphaLine = mm::Vec3::Dot(Hit.Normal, P0 - Input->Position) / CosAngle;

			if (LengthCheckFunc(this, AlphaLine))
			{
				Hit.Position = Input->Position + Input->Vector * AlphaLine;

				mm::Vec3 N01 = mm::Vec3::Cross(P0 - Hit.Position, P1 - Hit.Position);
				mm::Vec3 N12 = mm::Vec3::Cross(P1 - Hit.Position, P2 - Hit.Position);
				mm::Vec3 N20 = mm::Vec3::Cross(P2 - Hit.Position, P0 - Hit.Position);

				if (mm::Vec3::Dot(N12, N20) >= 0.0f and mm::Vec3::Dot(N12, N01) >= 0.0f)
				{
					if (not HitFunc)
					{
						if (Result->UserCallback)
						{
							Result->UserCallback->HitCheck(Result->QueryObjUserData);
						}

						return true;
					}

					HitFunc(this, Hit, Poli, Input->Length * AlphaLine);

					return true;
				}
			}
		}

		bool bEdgeCheck = false;
		bool bCapHit = false;

		for (uint32 j = 0; j < 2; ++j)
		{
			mm::Vec3 SpherePos;

			if (j == 0)
			{
				SpherePos = Input->Pos1;
			}
			else
			{
				SpherePos = Input->Pos2;
			}

			float AlphaSphere = mm::Vec3::Dot(Hit.Normal, SpherePos - P0);

			if (not LengthCheck2Func(this, AlphaSphere))
			{
				continue;
			}

			Hit.Position = SpherePos - Hit.Normal * AlphaSphere;

			mm::Vec3 N01 = mm::Vec3::Cross(P0 - Hit.Position, P1 - Hit.Position);
			mm::Vec3 N12 = mm::Vec3::Cross(P1 - Hit.Position, P2 - Hit.Position);
			mm::Vec3 N20 = mm::Vec3::Cross(P2 - Hit.Position, P0 - Hit.Position);

			if (mm::Vec3::Dot(N12, N20) >= 0.0f and mm::Vec3::Dot(N12, N01) >= 0.0f)
			{
				if (not HitFunc)
				{
					if (Result->UserCallback)
					{
						Result->UserCallback->HitCheck(Result->QueryObjUserData);
					}

					return true;
				}

				HitFunc(this, Hit, Poli, mm::Math::Abs(AlphaSphere));

				bCapHit = true;
				bAnyHit = true;
				bSkipClosingTriangle = true;

				break;
			}

			bEdgeCheck = true;
		}

		if (not bCapHit)
		{
			if (bEdgeCheck)
			{
				mm::Vec3 ClosestShapePoint;

				mm::Math::ClosestPointsLineLine(ClosestShapePoint, Hit.Position, Input->Pos1, Input->Pos2, P1, P2);

				mm::Vec3 Vector = ClosestShapePoint - Hit.Position;
				float DistanceSqr = mm::Vec3::LengthSqr(Vector);

				if (DistanceSqr < Input->Param2)
				{
					if (not HitFunc)
					{
						if (Result->UserCallback)
						{
							Result->UserCallback->HitCheck(Result->QueryObjUserData);
						}

						return true;
					}

					if (Result->HitEdgeBitmap and Result->HitCount < Result->HitBufferSize)
					{
						mm::Bit::Set(Result->HitEdgeBitmap, Result->HitCount);
					}

					float Distance = mm::Math::Sqrt(DistanceSqr);

					if (Distance >= 0.0001f)
					{
						Hit.Normal = Vector / Distance;
					}
					else
					{
						Hit.Normal = mm::Vec3::UnitY;
					}

					HitFunc(this, Hit, Poli, Distance);

					mm::Math::ClosestPointsLineLine(ClosestShapePoint, Hit.Position, Input->Pos1, Input->Pos2, P0, P1);

					Vector = ClosestShapePoint - Hit.Position;
					DistanceSqr = mm::Vec3::LengthSqr(Vector);

					if (DistanceSqr < Input->Param2)
					{
						if (not HitFunc)
						{
							if (Result->UserCallback)
							{
								Result->UserCallback->HitCheck(Result->QueryObjUserData);
							}

							return true;
						}

						if (Result->HitEdgeBitmap and Result->HitCount < Result->HitBufferSize)
						{
							mm::Bit::Set(Result->HitEdgeBitmap, Result->HitCount);
						}

						Distance = mm::Math::Sqrt(DistanceSqr);

						if (Distance >= 0.0001f)
						{
							Hit.Normal = Vector / Distance;
						}
						else
						{
							Hit.Normal = mm::Vec3::UnitY;
						}

						HitFunc(this, Hit, Poli, Distance);
					}

					bAnyHit = true;
					bSkipClosingTriangle = true;
				}
				else
				{
					bSkipClosingTriangle = false;
				}
			}
			else
			{
				bSkipClosingTriangle = false;
			}
		}
	}

	if (not bSkipClosingTriangle)
	{
		if (PointIndices[Poli->TriangleCount + 1] != PointIndices[1])
		{
			mm::Vec3 ClosestShapePoint;

			mm::Math::ClosestPointsLineLine(ClosestShapePoint, Hit.Position, Input->Pos1, Input->Pos2, P0, PointTable[PointIndices[Poli->TriangleCount + 1]]);

			mm::Vec3 Vector = ClosestShapePoint - Hit.Position;
			float DistanceSqr = mm::Vec3::LengthSqr(Vector);

			if (DistanceSqr < Input->Param2)
			{
				if (not HitFunc)
				{
					if (Result->UserCallback)
					{
						Result->UserCallback->HitCheck(Result->QueryObjUserData);
					}

					return true;
				}

				if (Result->HitEdgeBitmap and Result->HitCount < Result->HitBufferSize)
				{
					mm::Bit::Set(Result->HitEdgeBitmap, Result->HitCount);
				}

				float Distance = mm::Math::Sqrt(DistanceSqr);

				if (Distance >= 0.0001f)
				{
					Hit.Normal = Vector / Distance;
				}
				else
				{
					Hit.Normal = mm::Vec3::UnitY;
				}

				HitFunc(this, Hit, Poli, Distance);

				bAnyHit = true;
			}
		}
	}

	return bAnyHit;
}

bool idcoli::QueryGrand::InstLine(uint32 InIndex)
{
	return InstTreeLine(&Work->InstanceDatas[InIndex], &Work->InstanceInfos[InIndex]);
}

bool idcoli::QueryGrand::InstSphere(uint32 InIndex)
{
	return InstTreeSphere(&Work->InstanceDatas[InIndex], &Work->InstanceInfos[InIndex]);
}

bool idcoli::QueryGrand::InstCapsule(uint32 InIndex)
{
	return InstTreeCapsule(&Work->InstanceDatas[InIndex], &Work->InstanceInfos[InIndex]);
}

bool idcoli::QueryGrand::InstTreeLine(const idcoli::bin::InstanceData* InInstanceData, const idcoli::bin::InstanceInfo* InInstanceInfo)
{
	if (idcoli::Manager::Get().IsHidePartId(InInstanceInfo->PartId))
	{
		return false;
	}

	idcoli::AABB AABB;

	idcoli::AABB::Create(AABB, InInstanceData->AABBMin, InInstanceData->AABBMax);

	if (not BoundsLine(AABB))
	{
		return false;
	}

	if (not BoundsMinSize(AABB))
	{
		return false;
	}

	idcoli::Input InstInput = idcoli::InputUtil::MakeLine(*Input, InInstanceData);

	return InstTreeCheck(InstInput, InInstanceData, InInstanceInfo);
}

bool idcoli::QueryGrand::InstTreeSphere(const idcoli::bin::InstanceData* InInstanceData, const idcoli::bin::InstanceInfo* InInstanceInfo)
{
	if (idcoli::Manager::Get().IsHidePartId(InInstanceInfo->PartId))
	{
		return false;
	}

	idcoli::AABB AABB;

	idcoli::AABB::Create(AABB, InInstanceData->AABBMin, InInstanceData->AABBMax);

	if (not BoundsBounds(AABB))
	{
		return false;
	}

	if (not BoundsMinSize(AABB))
	{
		return false;
	}

	idcoli::Input InstInput = idcoli::InputUtil::MakeSphere(*Input, InInstanceData);

	return InstTreeCheck(InstInput, InInstanceData, InInstanceInfo);
}

bool idcoli::QueryGrand::InstTreeCapsule(const idcoli::bin::InstanceData* InInstanceData, const idcoli::bin::InstanceInfo* InInstanceInfo)
{
	if (idcoli::Manager::Get().IsHidePartId(InInstanceInfo->PartId))
	{
		return false;
	}

	idcoli::AABB AABB;

	idcoli::AABB::Create(AABB, InInstanceData->AABBMin, InInstanceData->AABBMax);

	if (not BoundsBounds(AABB))
	{
		return false;
	}

	if (not BoundsMinSize(AABB))
	{
		return false;
	}

	idcoli::Input InstInput = idcoli::InputUtil::MakeCapsule(*Input, InInstanceData);

	return InstTreeCheck(InstInput, InInstanceData, InInstanceInfo);
}

bool idcoli::QueryGrand::LengthLine(float InLength)
{
	return InLength >= 0.0f and InLength <= 1.0f;
}

bool idcoli::QueryGrand::LengthSphere(float InLength)
{
	return mm::Math::Abs(InLength) <= Input->Param1;
}

bool idcoli::QueryGrand::LengthWallSphere(float InLength)
{
	return InLength >= 0.0f and InLength < Input->Param1;
}

void idcoli::QueryGrand::HitNear(idcoli::Hit& InHit, const idcoli::bin::Poli* InPoli, float InDistance)
{
	if (InDistance < Result->HitDistance)
	{
		ForceFunc(this, InHit, InPoli);

		Result->Hit = InHit;
		Result->bHit = true;
		Result->HitDistance = InDistance;
		Result->HitUserData = Result->QueryObjUserData;
	}
}

void idcoli::QueryGrand::HitNearInst(idcoli::Hit& InHit, const idcoli::bin::Poli* InPoli, float InDistance)
{
	float Distance = InDistance * mm::Mat44::Length(InstanceData->WorldMatrix);

	if (Distance < Result->HitDistance)
	{
		InHit.Position = mm::Mat44::TransformPos(InstanceData->WorldMatrix, InHit.Position);
		InHit.Normal = mm::Vec3::Normalize(mm::Mat44::TransformDir(InstanceData->WorldMatrix, InHit.Normal));

		ForceFunc(this, InHit, InPoli);

		Result->Hit = InHit;
		Result->bHit = true;
		Result->HitDistance = Distance;
		Result->HitUserData = Result->QueryObjUserData;
	}
}

void idcoli::QueryGrand::Hit(idcoli::Hit& InHit, const idcoli::bin::Poli* InPoli, float InDistance)
{
	ForceFunc(this, InHit, InPoli);

	if (Result->HitCount < Result->HitBufferSize)
	{
		if (Result->HitPositionBuffer)
		{
			Result->HitPositionBuffer[Result->HitCount] = InHit.Position;
		}

		if (Result->HitNormalBuffer)
		{
			Result->HitNormalBuffer[Result->HitCount] = InHit.Normal;
		}

		if (Result->HitForceBuffer)
		{
			Result->HitForceBuffer[Result->HitCount] = InHit.Force;
		}

		if (Result->HitMaterialBuffer)
		{
			Result->HitMaterialBuffer[Result->HitCount] = InHit.Material;
		}

		Result->HitCount++;
		Result->bHit = true;
	}

	if (Result->UserCallback)
	{
		Result->UserCallback->HitResult(Result->QueryObjUserData, InHit);
	}
}

void idcoli::QueryGrand::HitInst(idcoli::Hit& InHit, const idcoli::bin::Poli* InPoli, float InDistance)
{
	InHit.Position = mm::Mat44::TransformPos(InstanceData->WorldMatrix, InHit.Position);
	InHit.Normal = mm::Vec3::Normalize(mm::Mat44::TransformDir(InstanceData->WorldMatrix, InHit.Normal));

	ForceFunc(this, InHit, InPoli);

	if (Result->HitCount < Result->HitBufferSize)
	{
		if (Result->HitPositionBuffer)
		{
			Result->HitPositionBuffer[Result->HitCount] = InHit.Position;
		}

		if (Result->HitNormalBuffer)
		{
			Result->HitNormalBuffer[Result->HitCount] = InHit.Normal;
		}

		if (Result->HitForceBuffer)
		{
			Result->HitForceBuffer[Result->HitCount] = InHit.Force;
		}

		if (Result->HitMaterialBuffer)
		{
			Result->HitMaterialBuffer[Result->HitCount] = InHit.Material;
		}

		Result->HitCount++;
		Result->bHit = true;
	}

	if (Result->UserCallback)
	{
		Result->UserCallback->HitResult(Result->QueryObjUserData, InHit);
	}
}

void idcoli::QueryGrand::ForceNo(idcoli::Hit& InHit, const idcoli::bin::Poli* InPoli)
{
}

void idcoli::QueryGrand::Force(idcoli::Hit& InHit, const idcoli::bin::Poli* InPoli)
{
	if (InHit.Material->Flags & idcoli::MaterialFlag_Force)
	{
		uint16 ForceIndex = *mm::Mem::Offset<uint16>(Work->BinHeader, InPoli->IndicesOffset, InPoli->TriangleCount + InPoli->TriangleCount + 2);
		const DirectX::XMFLOAT3* ForceTable = Work->ForceTables[InPoli->PointTableIndex];

		InHit.Force = ForceTable[ForceIndex];
	}
	else
	{
		InHit.Force = mm::Vec3::Zero;
	}
}

void idcoli::QueryGrand::ForceInst(idcoli::Hit& InHit, const idcoli::bin::Poli* InPoli)
{
	if (InHit.Material->Flags & idcoli::MaterialFlag_Force)
	{
		uint16 ForceIndex = *mm::Mem::Offset<uint16>(Work->BinHeader, InPoli->IndicesOffset, InPoli->TriangleCount + InPoli->TriangleCount + 2);
		const DirectX::XMFLOAT3* ForceTable = Work->ForceTables[InPoli->PointTableIndex];

		InHit.Force = mm::Mat44::TransformDir(InstanceData->WorldMatrix, ForceTable[ForceIndex]);
	}
	else
	{
		InHit.Force = mm::Vec3::Zero;
	}
}

mm::Vec3 idcoli::QueryGrand::UnpackNormal(const idcoli::bin::Normal* InNormal)
{
	mm::Vec3 Normal;

	Normal.X = InNormal->X / 16384.0f;
	Normal.Y = InNormal->Y / 16384.0f;
	Normal.Z = InNormal->Z / 16384.0f;

	return Normal;
}
