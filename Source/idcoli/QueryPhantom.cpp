#include "QueryPhantom.h"

#include "InputUtil.h"
#include "Manager.h"
#include "ObjChar.h"
#include "ObjPhantom.h"
#include "Tree.h"

#include "mm/InlineVector.h"

idcoli::QueryPhantom::QueryPhantom()
{
}

idcoli::QueryPhantom::~QueryPhantom()
{
}

void idcoli::QueryPhantom::Reset()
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

void idcoli::QueryPhantom::SetTestCheck()
{
	Result.Type = idcoli::ResultType_Check;
}

void idcoli::QueryPhantom::SetTestResultOne()
{
	Result.Type = idcoli::ResultType_ResultOne;
}

void idcoli::QueryPhantom::SetTestResultMany(uint32 InBufferSize, mm::Vec3* InPositionBuffer, mm::Vec3* InNormalBuffer, mm::Vec3* InForceBuffer, const idcoli::Material** InMaterialBuffer, uint32* InHitEdgeBitmap)
{
	Result.Type = idcoli::ResultType_ResultMany;
	Result.HitBufferSize = InBufferSize;
	Result.HitPositionBuffer = InPositionBuffer;
	Result.HitNormalBuffer = InNormalBuffer;
	Result.HitForceBuffer = InForceBuffer;
	Result.HitMaterialBuffer = InMaterialBuffer;
	Result.HitEdgeBitmap = InHitEdgeBitmap;
}

void idcoli::QueryPhantom::SetMinSize(float InMinSize)
{
	MinSizeSqr = mm::Math::Sqr(InMinSize);
}

void idcoli::QueryPhantom::SetOffMaterialPropertyBitmap(uint32 InMask)
{
	Result.OffMaterialPropertyBitmap = InMask;
}

void idcoli::QueryPhantom::SetUserCallback(idcoli::IQueryCallback* InCallback)
{
	UserCallback = InCallback;
}

bool idcoli::QueryPhantom::TestSphere(const mm::Vec3& InCenter, float InRadius)
{
	idcoli::Input Input = idcoli::InputUtil::MakeSphere(InCenter, InRadius);

	Input.MinSizeSqr = MinSizeSqr;

	Reset();

	if (Result.Type == idcoli::ResultType_Check and not UserCallback)
	{
		idcoli::Tree* PhantomTree = idcoli::Manager::Get().GetPhantomTree();
		idcoli::TreeIterator Iter = PhantomTree->IterStart(Input.AABB);

		while (idcoli::ObjPhantom* IterObj = PhantomTree->IterNext<idcoli::ObjPhantom>(Iter))
		{
			if (IterObj->TestCheckSphere(Result, Input))
			{
				return true;
			}
		}

		return false;
	}
	else
	{
		bool bAnyHit = false;

		idcoli::Tree* PhantomTree = idcoli::Manager::Get().GetPhantomTree();
		idcoli::TreeIterator Iter = PhantomTree->IterStart(Input.AABB);

		while (idcoli::ObjPhantom* IterObj = PhantomTree->IterNext<idcoli::ObjPhantom>(Iter))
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

		if (bAnyHit and Result.Type == idcoli::ResultType_ResultOne and UserCallback)
		{
			UserCallback->HitResult(Result.HitUserData, Result.Hit);
		}

		return bAnyHit;
	}
}

bool idcoli::QueryPhantom::TestCapsule(const mm::Vec3& InBottom, const mm::Vec3& InTop, float InRadius)
{
	idcoli::Input Input = idcoli::InputUtil::MakeCapsule(InBottom, InTop, InRadius);

	Input.MinSizeSqr = MinSizeSqr;

	Reset();

	if (Result.Type == idcoli::ResultType_Check and not UserCallback)
	{
		idcoli::Tree* PhantomTree = idcoli::Manager::Get().GetPhantomTree();
		idcoli::TreeIterator Iter = PhantomTree->IterStart(Input.AABB);

		while (idcoli::ObjPhantom* IterObj = PhantomTree->IterNext<idcoli::ObjPhantom>(Iter))
		{
			if (IterObj->TestCheckCapsule(Result, Input))
			{
				return true;
			}
		}

		return false;
	}
	else
	{
		bool bAnyHit = false;

		idcoli::Tree* PhantomTree = idcoli::Manager::Get().GetPhantomTree();
		idcoli::TreeIterator Iter = PhantomTree->IterStart(Input.AABB);

		while (idcoli::ObjPhantom* IterObj = PhantomTree->IterNext<idcoli::ObjPhantom>(Iter))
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

		if (bAnyHit and Result.Type == idcoli::ResultType_ResultOne and UserCallback)
		{
			UserCallback->HitResult(Result.HitUserData, Result.Hit);
		}

		return bAnyHit;
	}
}

bool idcoli::QueryPhantom::TestLine(const mm::Vec3& InStart, const mm::Vec3& InEnd)
{
	idcoli::Input Input = idcoli::InputUtil::MakeLine(InStart, InEnd);

	Input.MinSizeSqr = MinSizeSqr;

	Reset();

	if (Result.Type == idcoli::ResultType_Check and not UserCallback)
	{
		idcoli::Tree* PhantomTree = idcoli::Manager::Get().GetPhantomTree();
		idcoli::TreeIterator Iter = PhantomTree->IterStart(Input.AABB);

		while (idcoli::ObjPhantom* IterObj = PhantomTree->IterNext<idcoli::ObjPhantom>(Iter))
		{
			if (IterObj->TestCheckLine(Result, Input))
			{
				return true;
			}
		}

		return false;
	}
	else
	{
		bool bAnyHit = false;

		idcoli::Tree* PhantomTree = idcoli::Manager::Get().GetPhantomTree();
		idcoli::TreeIterator Iter = PhantomTree->IterStart(Input.AABB);

		while (idcoli::ObjPhantom* IterObj = PhantomTree->IterNext<idcoli::ObjPhantom>(Iter))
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

		if (bAnyHit and Result.Type == idcoli::ResultType_ResultOne and UserCallback)
		{
			UserCallback->HitResult(Result.HitUserData, Result.Hit);
		}

		return bAnyHit;
	}
}

bool idcoli::QueryPhantom::TestChar(idcoli::ObjChar* InCharObj, float InContactOffset)
{
	idcoli::Input Input;

	Reset();

	switch (InCharObj->GetPrimitiveType())
	{
		case idcoli::PrimitiveType_Sphere:
		case idcoli::PrimitiveType_CharSphere:
		{
			const idcoli::PrimitiveSphere& Sphere = InCharObj->GetPrimitive().Sphere;

			Input = idcoli::InputUtil::MakeSphere(Sphere.Center, Sphere.Radius + InContactOffset);

			Input.MinSizeSqr = MinSizeSqr;

			if (not UserCallback)
			{
				idcoli::Tree* PhantomTree = idcoli::Manager::Get().GetPhantomTree();
				idcoli::TreeIterator Iter = PhantomTree->IterStart(Input.AABB);

				while (idcoli::ObjPhantom* IterObj = PhantomTree->IterNext<idcoli::ObjPhantom>(Iter))
				{
					if (IterObj->TestCheckSphere(Result, Input))
					{
						return true;
					}
				}

				return false;
			}
			else
			{
				bool bAnyHit = false;

				idcoli::Tree* PhantomTree = idcoli::Manager::Get().GetPhantomTree();
				idcoli::TreeIterator Iter = PhantomTree->IterStart(Input.AABB);

				while (idcoli::ObjPhantom* IterObj = PhantomTree->IterNext<idcoli::ObjPhantom>(Iter))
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

			if (not UserCallback)
			{
				idcoli::Tree* PhantomTree = idcoli::Manager::Get().GetPhantomTree();
				idcoli::TreeIterator Iter = PhantomTree->IterStart(Input.AABB);

				while (idcoli::ObjPhantom* IterObj = PhantomTree->IterNext<idcoli::ObjPhantom>(Iter))
				{
					if (IterObj->TestCheckCapsule(Result, Input))
					{
						return true;
					}
				}

				return false;
			}
			else
			{
				bool bAnyHit = false;

				idcoli::Tree* PhantomTree = idcoli::Manager::Get().GetPhantomTree();
				idcoli::TreeIterator Iter = PhantomTree->IterStart(Input.AABB);

				while (idcoli::ObjPhantom* IterObj = PhantomTree->IterNext<idcoli::ObjPhantom>(Iter))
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

bool idcoli::QueryPhantom::TestPhantom(idcoli::ObjPhantom* InPhantomObj, float InContactOffset)
{
	idcoli::Input Input;

	Reset();

	switch (InPhantomObj->GetPrimitiveType())
	{
		case idcoli::PrimitiveType_Sphere:
		case idcoli::PrimitiveType_CharSphere:
		{
			const idcoli::PrimitiveSphere& Sphere = InPhantomObj->GetPrimitive().Sphere;

			Input = idcoli::InputUtil::MakeSphere(Sphere.Center, Sphere.Radius + InContactOffset);

			Input.MinSizeSqr = MinSizeSqr;

			if (not UserCallback)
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

				return false;
			}
			else
			{
				bool bAnyHit = false;

				idcoli::Tree* CharacterTree = idcoli::Manager::Get().GetCharacterTree();
				idcoli::TreeIterator Iter = CharacterTree->IterStart(Input.AABB);

				while (idcoli::ObjChar* IterObj = CharacterTree->IterNext<idcoli::ObjChar>(Iter))
				{
					Result.QueryObj = IterObj;
					Result.QueryObjUserData = IterObj->GetUserData();

					bAnyHit |= IterObj->TestCheckSphere(Result, Input);
				}

				return bAnyHit;
			}
		}
		case idcoli::PrimitiveType_Box:
		{
			Input = idcoli::InputUtil::MakeBox(InPhantomObj->GetPrimitive().Box);

			Input.MinSizeSqr = MinSizeSqr;

			if (not UserCallback)
			{
				idcoli::Tree* CharacterTree = idcoli::Manager::Get().GetCharacterTree();
				idcoli::TreeIterator Iter = CharacterTree->IterStart(Input.AABB);

				while (idcoli::ObjChar* IterObj = CharacterTree->IterNext<idcoli::ObjChar>(Iter))
				{
					if (IterObj->TestCheckBox(Result, Input))
					{
						return true;
					}
				}

				return false;
			}
			else
			{
				bool bAnyHit = false;

				idcoli::Tree* CharacterTree = idcoli::Manager::Get().GetCharacterTree();
				idcoli::TreeIterator Iter = CharacterTree->IterStart(Input.AABB);

				while (idcoli::ObjChar* IterObj = CharacterTree->IterNext<idcoli::ObjChar>(Iter))
				{
					Result.QueryObj = IterObj;
					Result.QueryObjUserData = IterObj->GetUserData();

					bAnyHit |= IterObj->TestCheckBox(Result, Input);
				}

				return bAnyHit;
			}
		}
		case idcoli::PrimitiveType_Capsule:
		case idcoli::PrimitiveType_CharCapsule:
		{
			const idcoli::PrimitiveCapsule& Capsule = InPhantomObj->GetPrimitive().Capsule;

			Input = idcoli::InputUtil::MakeCapsule(Capsule.Bottom, Capsule.Top, Capsule.Radius + InContactOffset);

			Input.MinSizeSqr = MinSizeSqr;

			if (not UserCallback)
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

				return false;
			}
			else
			{
				bool bAnyHit = false;

				idcoli::Tree* CharacterTree = idcoli::Manager::Get().GetCharacterTree();
				idcoli::TreeIterator Iter = CharacterTree->IterStart(Input.AABB);

				while (idcoli::ObjChar* IterObj = CharacterTree->IterNext<idcoli::ObjChar>(Iter))
				{
					Result.QueryObj = IterObj;
					Result.QueryObjUserData = IterObj->GetUserData();

					bAnyHit |= IterObj->TestCheckCapsule(Result, Input);
				}

				return bAnyHit;
			}
		}
	}

	return false;
}
