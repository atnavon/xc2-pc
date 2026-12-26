#include "Query.h"

#include "InputUtil.h"
#include "Manager.h"
#include "ObjChar.h"
#include "ObjGrand.h"
#include "ObjGrandChar.h"
#include "ObjPhantom.h"
#include "Tree.h"

#include "mm/InlineVector.h"

idcoli::Query::Query()
{
}

idcoli::Query::~Query()
{
}

void idcoli::Query::Reset()
{
	Result.Hit.Force = mm::Vec3::Zero;
	Result.BackHit.Force = mm::Vec3::Zero;
	Result.bHit = false;
	Result.bBackHit = false;
	Result.HitDistance = 100000.0f;
	Result.BackHitDistance = -100000.0f;
	Result.HitCount = 0;
	Result.UserCallback = UserCallback;

	if (Result.HitEdgeBitmap)
	{
		mm::Bit::ClearAll(Result.HitEdgeBitmap, Result.HitBufferSize);
	}
}

void idcoli::Query::SetTestCheck()
{
	Result.Type = idcoli::ResultType_Check;
}

void idcoli::Query::SetTestResultOne()
{
	Result.Type = idcoli::ResultType_ResultOne;
}

void idcoli::Query::SetTestResultMany(uint32 InBufferSize, mm::Vec3* InPositionBuffer, mm::Vec3* InNormalBuffer, mm::Vec3* InForceBuffer, const idcoli::Material** InMaterialBuffer, uint32* InHitEdgeBitmap)
{
	Result.Type = idcoli::ResultType_ResultMany;
	Result.HitBufferSize = InBufferSize;
	Result.HitPositionBuffer = InPositionBuffer;
	Result.HitNormalBuffer = InNormalBuffer;
	Result.HitForceBuffer = InForceBuffer;
	Result.HitMaterialBuffer = InMaterialBuffer;
	Result.HitEdgeBitmap = InHitEdgeBitmap;
}

void idcoli::Query::SetTestChar(bool bInEnable)
{
	bTestChar = bInEnable;
}

void idcoli::Query::SetTestGrand(bool bInEnable)
{
	bTestGrand = bInEnable;
}

void idcoli::Query::SetTestGrandChar(bool bInEnable)
{
	bTestGrandChar = bInEnable;
}

void idcoli::Query::SetMinSize(float InMinSize)
{
	MinSizeSqr = mm::Math::Sqr(InMinSize);
}

void idcoli::Query::SetReturnForce(bool bInEnable)
{
	Result.bReturnForce = bInEnable;
}

void idcoli::Query::SetOffMaterialPropertyBitmap(uint32 InMask)
{
	Result.OffMaterialPropertyBitmap = InMask;
}

void idcoli::Query::SetUserCallback(idcoli::IQueryCallback* InCallback)
{
	UserCallback = InCallback;
}

bool idcoli::Query::TestSphere(const mm::Vec3& InCenter, float InRadius)
{
	idcoli::Input Input = idcoli::InputUtil::MakeSphere(InCenter, InRadius);

	Input.MinSizeSqr = MinSizeSqr;

	Reset();

	if (Result.Type == idcoli::ResultType_Check and not UserCallback)
	{
		if (bTestGrand)
		{
			for (idcoli::ObjGrand* GrandObj : idcoli::Manager::Get().GetGrandObjects())
			{
				if (GrandObj->TestSphere(Result, Input))
				{
					return true;
				}
			}
		}

		if (bTestGrandChar)
		{
			for (idcoli::ObjGrandChar* GrandCharObj : idcoli::Manager::Get().GetGrandCharObjects())
			{
				if (GrandCharObj->TestSphere(Result, Input))
				{
					return true;
				}
			}
		}

		if (bTestChar)
		{
			idcoli::Tree* CharacterTree = idcoli::Manager::Get().GetCharacterTree();
			idcoli::TreeIterator Iter = CharacterTree->IterStart(Input.AABB);

			while (idcoli::ObjChar* IterObj = CharacterTree->IterNext<idcoli::ObjChar>(Iter))
			{
				if (IterObj->TestCheckSphere(Result, Input))
				{
					return true;
				}
			}
		}

		return false;
	}
	else
	{
		bool bAnyHit = false;

		if (bTestGrand)
		{
			for (idcoli::ObjGrand* GrandObj : idcoli::Manager::Get().GetGrandObjects())
			{
				Result.QueryObj = GrandObj;
				Result.QueryObjUserData = GrandObj->GetUserData();

				bAnyHit |= GrandObj->TestSphere(Result, Input);
			}
		}

		if (bTestGrandChar)
		{
			for (idcoli::ObjGrandChar* GrandCharObj : idcoli::Manager::Get().GetGrandCharObjects())
			{
				Result.QueryObj = GrandCharObj->GetParentObj();
				Result.QueryObjUserData = GrandCharObj->GetParentObj()->GetUserData();

				bAnyHit |= GrandCharObj->TestSphere(Result, Input);
			}
		}

		if (bTestChar)
		{
			idcoli::Tree* CharacterTree = idcoli::Manager::Get().GetCharacterTree();
			idcoli::TreeIterator Iter = CharacterTree->IterStart(Input.AABB);

			while (idcoli::ObjChar* IterObj = CharacterTree->IterNext<idcoli::ObjChar>(Iter))
			{
				Result.QueryObj = IterObj;
				Result.QueryObjUserData = IterObj->GetUserData();

				if (Result.Type == idcoli::ResultType_Check)
				{
					bAnyHit |= IterObj->TestCheckSphere(Result, Input);
				}
				else
				{
					bAnyHit |= IterObj->TestResultSphere(Result, Input);
				}
			}
		}

		if (bAnyHit and Result.Type == idcoli::ResultType_ResultOne and UserCallback)
		{
			UserCallback->HitResult(Result.HitUserData, Result.Hit);
		}

		return bAnyHit;
	}
}

bool idcoli::Query::TestCapsule(const mm::Vec3& InBottom, const mm::Vec3& InTop, float InRadius)
{
	idcoli::Input Input = idcoli::InputUtil::MakeCapsule(InBottom, InTop, InRadius);

	Input.MinSizeSqr = MinSizeSqr;

	Reset();

	if (Result.Type == idcoli::ResultType_Check and not UserCallback)
	{
		if (bTestGrand)
		{
			for (idcoli::ObjGrand* GrandObj : idcoli::Manager::Get().GetGrandObjects())
			{
				if (GrandObj->TestCapsule(Result, Input))
				{
					return true;
				}
			}
		}

		if (bTestGrandChar)
		{
			for (idcoli::ObjGrandChar* GrandCharObj : idcoli::Manager::Get().GetGrandCharObjects())
			{
				if (GrandCharObj->TestCapsule(Result, Input))
				{
					return true;
				}
			}
		}

		if (bTestChar)
		{
			idcoli::Tree* CharacterTree = idcoli::Manager::Get().GetCharacterTree();
			idcoli::TreeIterator Iter = CharacterTree->IterStart(Input.AABB);

			while (idcoli::ObjChar* IterObj = CharacterTree->IterNext<idcoli::ObjChar>(Iter))
			{
				if (IterObj->TestCheckCapsule(Result, Input))
				{
					return true;
				}
			}
		}

		return false;
	}
	else
	{
		bool bAnyHit = false;

		if (bTestGrand)
		{
			for (idcoli::ObjGrand* GrandObj : idcoli::Manager::Get().GetGrandObjects())
			{
				Result.QueryObj = GrandObj;
				Result.QueryObjUserData = GrandObj->GetUserData();

				bAnyHit |= GrandObj->TestCapsule(Result, Input);
			}
		}

		if (bTestGrandChar)
		{
			for (idcoli::ObjGrandChar* GrandCharObj : idcoli::Manager::Get().GetGrandCharObjects())
			{
				Result.QueryObj = GrandCharObj->GetParentObj();
				Result.QueryObjUserData = GrandCharObj->GetParentObj()->GetUserData();

				bAnyHit |= GrandCharObj->TestCapsule(Result, Input);
			}
		}

		if (bTestChar)
		{
			idcoli::Tree* CharacterTree = idcoli::Manager::Get().GetCharacterTree();
			idcoli::TreeIterator Iter = CharacterTree->IterStart(Input.AABB);

			while (idcoli::ObjChar* IterObj = CharacterTree->IterNext<idcoli::ObjChar>(Iter))
			{
				Result.QueryObj = IterObj;
				Result.QueryObjUserData = IterObj->GetUserData();

				if (Result.Type == idcoli::ResultType_Check)
				{
					bAnyHit |= IterObj->TestCheckCapsule(Result, Input);
				}
				else
				{
					bAnyHit |= IterObj->TestResultCapsule(Result, Input);
				}
			}
		}

		if (bAnyHit and Result.Type == idcoli::ResultType_ResultOne and UserCallback)
		{
			UserCallback->HitResult(Result.HitUserData, Result.Hit);
		}

		return bAnyHit;
	}
}

bool idcoli::Query::TestLine(const mm::Vec3& InStart, const mm::Vec3& InEnd)
{
	idcoli::Input Input = idcoli::InputUtil::MakeLine(InStart, InEnd);

	if (Input.Length <= 0.0001f)
	{
		return false;
	}

	Input.MinSizeSqr = MinSizeSqr;

	Reset();

	if (Result.Type == idcoli::ResultType_Check and not UserCallback)
	{
		if (bTestGrand)
		{
			for (idcoli::ObjGrand* GrandObj : idcoli::Manager::Get().GetGrandObjects())
			{
				if (GrandObj->TestLine(Result, Input))
				{
					return true;
				}
			}
		}

		if (bTestGrandChar)
		{
			for (idcoli::ObjGrandChar* GrandCharObj : idcoli::Manager::Get().GetGrandCharObjects())
			{
				if (GrandCharObj->TestLine(Result, Input))
				{
					return true;
				}
			}
		}

		if (bTestChar)
		{
			idcoli::Tree* CharacterTree = idcoli::Manager::Get().GetCharacterTree();
			idcoli::TreeIterator Iter = CharacterTree->IterStart(Input.AABB);

			while (idcoli::ObjChar* IterObj = CharacterTree->IterNext<idcoli::ObjChar>(Iter))
			{
				if (IterObj->TestCheckLine(Result, Input))
				{
					return true;
				}
			}
		}

		return false;
	}
	else
	{
		bool bAnyHit = false;

		if (bTestGrand)
		{
			for (idcoli::ObjGrand* GrandObj : idcoli::Manager::Get().GetGrandObjects())
			{
				Result.QueryObj = GrandObj;
				Result.QueryObjUserData = GrandObj->GetUserData();

				bAnyHit |= GrandObj->TestLine(Result, Input);
			}
		}

		if (bTestGrandChar)
		{
			for (idcoli::ObjGrandChar* GrandCharObj : idcoli::Manager::Get().GetGrandCharObjects())
			{
				Result.QueryObj = GrandCharObj->GetParentObj();
				Result.QueryObjUserData = GrandCharObj->GetParentObj()->GetUserData();

				bAnyHit |= GrandCharObj->TestLine(Result, Input);
			}
		}

		if (bTestChar)
		{
			idcoli::Tree* CharacterTree = idcoli::Manager::Get().GetCharacterTree();
			idcoli::TreeIterator Iter = CharacterTree->IterStart(Input.AABB);

			while (idcoli::ObjChar* IterObj = CharacterTree->IterNext<idcoli::ObjChar>(Iter))
			{
				Result.QueryObj = IterObj;
				Result.QueryObjUserData = IterObj->GetUserData();

				if (Result.Type == idcoli::ResultType_Check)
				{
					bAnyHit |= IterObj->TestCheckLine(Result, Input);
				}
				else
				{
					bAnyHit |= IterObj->TestResultLine(Result, Input);
				}
			}
		}

		if (bAnyHit and Result.Type == idcoli::ResultType_ResultOne and UserCallback)
		{
			UserCallback->HitResult(Result.HitUserData, Result.Hit);
		}

		return bAnyHit;
	}
}

bool idcoli::Query::TestChar(idcoli::ObjChar* InCharObj, float InContactOffset)
{
	idcoli::Input Input;

	Reset();

	Result.IgnoreObj = InCharObj;

	switch (InCharObj->GetPrimitiveType())
	{
		case idcoli::PrimitiveType_Sphere:
		case idcoli::PrimitiveType_CharSphere:
		{
			const idcoli::PrimitiveSphere& Sphere = InCharObj->GetPrimitive().Sphere;

			Input = idcoli::InputUtil::MakeSphere(Sphere.Center, Sphere.Radius + InContactOffset);

			Input.MinSizeSqr = MinSizeSqr;

			if (Result.Type == idcoli::ResultType_Check and not UserCallback)
			{
				if (bTestGrand)
				{
					for (idcoli::ObjGrand* GrandObj : idcoli::Manager::Get().GetGrandObjects())
					{
						if (GrandObj->TestSphere(Result, Input))
						{
							return true;
						}
					}
				}

				if (bTestGrandChar)
				{
					for (idcoli::ObjGrandChar* GrandCharObj : idcoli::Manager::Get().GetGrandCharObjects())
					{
						if (GrandCharObj->TestSphere(Result, Input))
						{
							return true;
						}
					}
				}

				if (bTestChar)
				{
					idcoli::SweepIterator Iter = InCharObj->SweeepIterStart(0, InContactOffset);

					while (idcoli::ObjChar* IterObj = InCharObj->SweepIterNext(Iter))
					{
						if (IterObj->TestCheckSphere(Result, Input))
						{
							return true;
						}
					}
				}

				return false;
			}
			else
			{
				bool bAnyHit = false;

				if (bTestGrand)
				{
					for (idcoli::ObjGrand* GrandObj : idcoli::Manager::Get().GetGrandObjects())
					{
						Result.QueryObj = GrandObj;
						Result.QueryObjUserData = GrandObj->GetUserData();

						bAnyHit |= GrandObj->TestSphere(Result, Input);
					}
				}

				if (bTestGrandChar)
				{
					for (idcoli::ObjGrandChar* GrandCharObj : idcoli::Manager::Get().GetGrandCharObjects())
					{
						Result.QueryObj = GrandCharObj->GetParentObj();
						Result.QueryObjUserData = GrandCharObj->GetParentObj()->GetUserData();

						bAnyHit |= GrandCharObj->TestSphere(Result, Input);
					}
				}

				if (bTestChar)
				{
					idcoli::SweepIterator Iter = InCharObj->SweeepIterStart(0, InContactOffset);

					while (idcoli::ObjChar* IterObj = InCharObj->SweepIterNext(Iter))
					{
						Result.QueryObj = IterObj;
						Result.QueryObjUserData = IterObj->GetUserData();

						if (Result.Type == idcoli::ResultType_Check)
						{
							bAnyHit |= IterObj->TestCheckSphere(Result, Input);
						}
						else
						{
							bAnyHit |= IterObj->TestResultSphere(Result, Input);
						}
					}
				}

				if (bAnyHit and Result.Type == idcoli::ResultType_ResultOne and UserCallback)
				{
					UserCallback->HitResult(Result.HitUserData, Result.Hit);
				}

				return bAnyHit;
			}
		}
		case idcoli::PrimitiveType_Capsule:
		case idcoli::PrimitiveType_CharCapsule:
		{
			const idcoli::PrimitiveCapsule& Capsule = InCharObj->GetPrimitive().Capsule;

			Input = idcoli::InputUtil::MakeCapsule(Capsule.Bottom, Capsule.Top, Capsule.Radius + InContactOffset);

			Input.MinSizeSqr = MinSizeSqr;

			if (Result.Type == idcoli::ResultType_Check and not UserCallback)
			{
				if (bTestGrand)
				{
					for (idcoli::ObjGrand* GrandObj : idcoli::Manager::Get().GetGrandObjects())
					{
						if (GrandObj->TestCapsule(Result, Input))
						{
							return true;
						}
					}
				}

				if (bTestGrandChar)
				{
					for (idcoli::ObjGrandChar* GrandCharObj : idcoli::Manager::Get().GetGrandCharObjects())
					{
						if (GrandCharObj->TestCapsule(Result, Input))
						{
							return true;
						}
					}
				}

				if (bTestChar)
				{
					idcoli::SweepIterator Iter = InCharObj->SweeepIterStart(0, InContactOffset);

					while (idcoli::ObjChar* IterObj = InCharObj->SweepIterNext(Iter))
					{
						if (IterObj->TestCheckCapsule(Result, Input))
						{
							return true;
						}
					}
				}

				return false;
			}
			else
			{
				bool bAnyHit = false;

				if (bTestGrand)
				{
					for (idcoli::ObjGrand* GrandObj : idcoli::Manager::Get().GetGrandObjects())
					{
						Result.QueryObj = GrandObj;
						Result.QueryObjUserData = GrandObj->GetUserData();

						bAnyHit |= GrandObj->TestCapsule(Result, Input);
					}
				}

				if (bTestGrandChar)
				{
					for (idcoli::ObjGrandChar* GrandCharObj : idcoli::Manager::Get().GetGrandCharObjects())
					{
						Result.QueryObj = GrandCharObj->GetParentObj();
						Result.QueryObjUserData = GrandCharObj->GetParentObj()->GetUserData();

						bAnyHit |= GrandCharObj->TestCapsule(Result, Input);
					}
				}

				if (bTestChar)
				{
					idcoli::SweepIterator Iter = InCharObj->SweeepIterStart(0, InContactOffset);

					while (idcoli::ObjChar* IterObj = InCharObj->SweepIterNext(Iter))
					{
						Result.QueryObj = IterObj;
						Result.QueryObjUserData = IterObj->GetUserData();

						if (Result.Type == idcoli::ResultType_Check)
						{
							bAnyHit |= IterObj->TestCheckCapsule(Result, Input);
						}
						else
						{
							bAnyHit |= IterObj->TestResultCapsule(Result, Input);
						}
					}
				}

				if (bAnyHit and Result.Type == idcoli::ResultType_ResultOne and UserCallback)
				{
					UserCallback->HitResult(Result.HitUserData, Result.Hit);
				}

				return bAnyHit;
			}
		}
	}

	return false;
}

const idcoli::Hit& idcoli::Query::GetHit() const
{
	return Result.Hit;
}
