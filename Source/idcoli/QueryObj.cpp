#include "QueryObj.h"

#include "InputUtil.h"
#include "Manager.h"
#include "Obj.h"
#include "ObjChar.h"
#include "ObjGrand.h"
#include "ObjPhantom.h"

#include "mm/InlineVector.h"

idcoli::QueryObj::QueryObj()
{
}

idcoli::QueryObj::~QueryObj()
{
}

void idcoli::QueryObj::Reset()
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

void idcoli::QueryObj::SetTestCheck()
{
	Result.Type = idcoli::ResultType_Check;
}

void idcoli::QueryObj::SetTestResultOne()
{
	Result.Type = idcoli::ResultType_ResultOne;
}

void idcoli::QueryObj::SetTestResultMany(uint32 InBufferSize, mm::Vec3* InPositionBuffer, mm::Vec3* InNormalBuffer, mm::Vec3* InForceBuffer, const idcoli::Material** InMaterialBuffer, uint32* InHitEdgeBitmap)
{
	Result.Type = idcoli::ResultType_ResultMany;
	Result.HitBufferSize = InBufferSize;
	Result.HitPositionBuffer = InPositionBuffer;
	Result.HitNormalBuffer = InNormalBuffer;
	Result.HitForceBuffer = InForceBuffer;
	Result.HitMaterialBuffer = InMaterialBuffer;
	Result.HitEdgeBitmap = InHitEdgeBitmap;
}

void idcoli::QueryObj::SetMinSize(float InMinSize)
{
	MinSizeSqr = mm::Math::Sqr(InMinSize);
}

void idcoli::QueryObj::SetOffMaterialPropertyBitmap(uint32 InMask)
{
	Result.OffMaterialPropertyBitmap = InMask;
}

void idcoli::QueryObj::SetUserCallback(idcoli::IQueryCallback* InCallback)
{
	UserCallback = InCallback;
}

bool idcoli::QueryObj::TestSphere(idcoli::Obj* InObj, const mm::Vec3& InCenter, float InRadius)
{
	idcoli::Input Input = idcoli::InputUtil::MakeSphere(InCenter, InRadius);

	Input.MinSizeSqr = MinSizeSqr;

	Reset();

	bool bHit = false;

	switch (InObj->GetType())
	{
		case idcoli::ObjType_Character:
		{
			idcoli::ObjChar* CharObj = mm::BaseCast<idcoli::ObjChar>(InObj);

			if (Result.Type == idcoli::ResultType_Check)
			{
				bHit = CharObj->TestCheckSphere(Result, Input);
			}
			else
			{
				bHit = CharObj->TestResultSphere(Result, Input);
			}

			break;
		}
		case idcoli::ObjType_Phantom:
		{
			idcoli::ObjPhantom* PhantomObj = mm::BaseCast<idcoli::ObjPhantom>(InObj);

			if (Result.Type == idcoli::ResultType_Check)
			{
				bHit = PhantomObj->TestCheckSphere(Result, Input);
			}
			else
			{
				bHit = PhantomObj->TestResultSphere(Result, Input);
			}

			break;
		}
		case idcoli::ObjType_Grand:
		{
			idcoli::ObjGrand* GrandObj = mm::BaseCast<idcoli::ObjGrand>(InObj);

			bHit = GrandObj->TestSphere(Result, Input);

			break;
		}
	}

	if (bHit and Result.Type == idcoli::ResultType_ResultOne and UserCallback)
	{
		UserCallback->HitResult(Result.HitUserData, Result.Hit);
	}

	return bHit;
}

bool idcoli::QueryObj::TestCapsule(idcoli::Obj* InObj, const mm::Vec3& InBottom, const mm::Vec3& InTop, float InRadius)
{
	idcoli::Input Input = idcoli::InputUtil::MakeCapsule(InBottom, InTop, InRadius);

	Input.MinSizeSqr = MinSizeSqr;

	Reset();

	bool bHit = false;

	switch (InObj->GetType())
	{
		case idcoli::ObjType_Character:
		{
			idcoli::ObjChar* CharObj = mm::BaseCast<idcoli::ObjChar>(InObj);

			if (Result.Type == idcoli::ResultType_Check)
			{
				bHit = CharObj->TestCheckCapsule(Result, Input);
			}
			else
			{
				bHit = CharObj->TestResultCapsule(Result, Input);
			}

			break;
		}
		case idcoli::ObjType_Phantom:
		{
			idcoli::ObjPhantom* PhantomObj = mm::BaseCast<idcoli::ObjPhantom>(InObj);

			if (Result.Type == idcoli::ResultType_Check)
			{
				bHit = PhantomObj->TestCheckCapsule(Result, Input);
			}
			else
			{
				bHit = PhantomObj->TestResultCapsule(Result, Input);
			}

			break;
		}
		case idcoli::ObjType_Grand:
		{
			idcoli::ObjGrand* GrandObj = mm::BaseCast<idcoli::ObjGrand>(InObj);

			bHit = GrandObj->TestCapsule(Result, Input);

			break;
		}
	}

	if (bHit and Result.Type == idcoli::ResultType_ResultOne and UserCallback)
	{
		UserCallback->HitResult(Result.HitUserData, Result.Hit);
	}

	return bHit;
}

bool idcoli::QueryObj::TestLine(idcoli::Obj* InObj, const mm::Vec3& InStart, const mm::Vec3& InEnd)
{
	idcoli::Input Input = idcoli::InputUtil::MakeLine(InStart, InEnd);

	Input.MinSizeSqr = MinSizeSqr;

	Reset();

	bool bHit = false;

	switch (InObj->GetType())
	{
		case idcoli::ObjType_Character:
		{
			idcoli::ObjChar* CharObj = mm::BaseCast<idcoli::ObjChar>(InObj);

			if (Result.Type == idcoli::ResultType_Check)
			{
				bHit = CharObj->TestCheckLine(Result, Input);
			}
			else
			{
				bHit = CharObj->TestResultLine(Result, Input);
			}

			break;
		}
		case idcoli::ObjType_Phantom:
		{
			idcoli::ObjPhantom* PhantomObj = mm::BaseCast<idcoli::ObjPhantom>(InObj);

			if (Result.Type == idcoli::ResultType_Check)
			{
				bHit = PhantomObj->TestCheckLine(Result, Input);
			}
			else
			{
				bHit = PhantomObj->TestResultLine(Result, Input);
			}

			break;
		}
		case idcoli::ObjType_Grand:
		{
			idcoli::ObjGrand* GrandObj = mm::BaseCast<idcoli::ObjGrand>(InObj);

			bHit = GrandObj->TestLine(Result, Input);

			break;
		}
	}

	if (bHit and Result.Type == idcoli::ResultType_ResultOne and UserCallback)
	{
		UserCallback->HitResult(Result.HitUserData, Result.Hit);
	}

	return bHit;
}
