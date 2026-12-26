#include "ColiQuery.h"

#include "ColiManager.h"
#include "ColiObj.h"

#include "idcoli/Query.h"
#include "idcoli/QueryObj.h"
#include "idcoli/QueryPhantom.h"

class ColiQueryCallback : public idcoli::IQueryCallback
{
public:
	explicit ColiQueryCallback(fw::ColiQueryResult& InResult, bool bInReturnForce)
		: Result(InResult)
	{
		bReturnForce = bInReturnForce;
	}

	virtual void HitCheck(void* InUserData) override
	{
		if (Result.HitCount >= fw::COLI_QUERY_HIT_MAX)
		{
			return;
		}

		fw::ColiQueryHit& Hit = Result.Hits[Result.HitCount];

		Hit.Position = mm::Vec3::Zero;
		Hit.Normal = mm::Vec3::Zero;
		Hit.Force = mm::Vec3::Zero;
		Hit.Material = nullptr;
		Hit.UserData = mm::Cast<fw::ColiUserData>(InUserData);
		Hit.ColiObj = nullptr;

		if (fw::ColiObjUserData* ObjUserData = mm::RTTI::Cast<fw::ColiObjUserData>(Hit.UserData))
		{
			if (uint32 ColiObjHandle = ObjUserData->GetHandle())
			{
				Hit.ColiObj = fw::ColiManager::Get().GetColiObj(ColiObjHandle);
			}
		}

		Result.HitCount++;
	}

	virtual void HitResult(void* InUserData, const idcoli::Hit& InHit) override
	{
		if (Result.HitCount >= fw::COLI_QUERY_HIT_MAX)
		{
			return;
		}

		fw::ColiQueryHit& Hit = Result.Hits[Result.HitCount];

		Hit.Position = InHit.Position;
		Hit.Normal = InHit.Normal;
		Hit.Force = bReturnForce ? InHit.Force : mm::Vec3::Zero;
		Hit.Material = InHit.Material;
		Hit.UserData = mm::Cast<fw::ColiUserData>(InUserData);
		Hit.ColiObj = nullptr;

		if (fw::ColiObjUserData* ObjUserData = mm::RTTI::Cast<fw::ColiObjUserData>(Hit.UserData))
		{
			if (uint32 ColiObjHandle = ObjUserData->GetHandle())
			{
				Hit.ColiObj = fw::ColiManager::Get().GetColiObj(ColiObjHandle);
			}
		}

		Result.HitCount++;
	}

private:
	fw::ColiQueryResult& Result;
	bool bReturnForce = false;
};

class ColiQueryCharaImpl : public idcoli::Query
{
public:
	explicit ColiQueryCharaImpl(fw::ColiQueryResult& InResult, const fw::ColiQueryParams& InParams)
		: Callback(InResult, InParams.bReturnForce)
	{
		switch (InParams.Type)
		{
			case fw::ColiQueryType_Check:
				SetTestCheck();
				break;
			case fw::ColiQueryType_ResultOne:
				SetTestResultOne();
				break;
			case fw::ColiQueryType_ResultMany:
				SetTestResultMany();
				break;
		}

		SetTestGrand(InParams.Flags & fw::ColiQueryFlag_Grand);
		SetTestGrandChar(InParams.Flags & fw::ColiQueryFlag_GrandChar);
		SetTestChar(InParams.Flags & fw::ColiQueryFlag_Char);
		SetMinSize(InParams.MinSize);
		SetOffMaterialPropertyBitmap(~InParams.MaterialFlags);
		SetReturnForce(InParams.bReturnForce);
		SetUserCallback(&Callback);
	};

private:
	ColiQueryCallback Callback;
};

class ColiQueryPhantomImpl : public idcoli::QueryPhantom
{
public:
	explicit ColiQueryPhantomImpl(fw::ColiQueryResult& InResult, const fw::ColiQueryParams& InParams)
		: Callback(InResult, InParams.bReturnForce)
	{
		switch (InParams.Type)
		{
			case fw::ColiQueryType_Check:
				SetTestCheck();
				break;
			case fw::ColiQueryType_ResultOne:
				SetTestResultOne();
				break;
			case fw::ColiQueryType_ResultMany:
				SetTestResultMany();
				break;
		}

		SetMinSize(InParams.MinSize);
		SetOffMaterialPropertyBitmap(~InParams.MaterialFlags);
		SetUserCallback(&Callback);
	};

private:
	ColiQueryCallback Callback;
};

class ColiQueryObjImpl : public idcoli::QueryObj
{
public:
	explicit ColiQueryObjImpl(fw::ColiQueryResult& InResult, const fw::ColiQueryParams& InParams)
		: Callback(InResult, InParams.bReturnForce)
	{
		switch (InParams.Type)
		{
			case fw::ColiQueryType_Check:
				SetTestCheck();
				break;
			case fw::ColiQueryType_ResultOne:
				SetTestResultOne();
				break;
			case fw::ColiQueryType_ResultMany:
				SetTestResultMany();
				break;
		}

		SetMinSize(InParams.MinSize);
		SetOffMaterialPropertyBitmap(~InParams.MaterialFlags);
		SetUserCallback(&Callback);
	};

private:
	ColiQueryCallback Callback;
};

bool fw::ColiQuery::TestSphere(fw::ColiQueryResult& InResult, const mm::Vec3& InCenter, float InRadius, const fw::ColiQueryParams& InParams)
{
	InResult.bHit = false;
	InResult.HitCount = 0;

	if (InParams.Flags & (fw::ColiQueryFlag_Grand | fw::ColiQueryFlag_Char | fw::ColiQueryFlag_GrandChar))
	{
		ColiQueryCharaImpl Query(InResult, InParams);

		InResult.bHit |= Query.TestSphere(InCenter, InRadius);
	}

	if (InParams.Flags & fw::ColiQueryFlag_Phantom)
	{
		ColiQueryPhantomImpl Query(InResult, InParams);

		InResult.bHit |= Query.TestSphere(InCenter, InRadius);
	}

	return InResult.bHit;
}

bool fw::ColiQuery::TestSphereChar(fw::ColiQueryResult& InResult, const mm::Vec3& InCenter, float InRadius, const fw::ColiQueryParams& InParams)
{
	InResult.bHit = false;
	InResult.HitCount = 0;

	ColiQueryCharaImpl Query(InResult, InParams);

	InResult.bHit |= Query.TestSphere(InCenter, InRadius);

	return InResult.bHit;
}

bool fw::ColiQuery::TestSpherePhantom(fw::ColiQueryResult& InResult, const mm::Vec3& InCenter, float InRadius, const fw::ColiQueryParams& InParams)
{
	InResult.bHit = false;
	InResult.HitCount = 0;

	ColiQueryPhantomImpl Query(InResult, InParams);

	InResult.bHit |= Query.TestSphere(InCenter, InRadius);

	return InResult.bHit;
}

bool fw::ColiQuery::TestSphereObject(fw::ColiQueryResult& InResult, idcoli::Obj* InObj, const mm::Vec3& InCenter, float InRadius, const fw::ColiQueryParams& InParams)
{
	InResult.bHit = false;
	InResult.HitCount = 0;

	ColiQueryObjImpl Query(InResult, InParams);

	InResult.bHit |= Query.TestSphere(InObj, InCenter, InRadius);

	return InResult.bHit;
}

bool fw::ColiQuery::TestCapsule(fw::ColiQueryResult& InResult, const mm::Vec3& InBottom, const mm::Vec3& InTop, float InRadius, const fw::ColiQueryParams& InParams)
{
	InResult.bHit = false;
	InResult.HitCount = 0;

	if (InParams.Flags & (fw::ColiQueryFlag_Grand | fw::ColiQueryFlag_Char | fw::ColiQueryFlag_GrandChar))
	{
		ColiQueryCharaImpl Query(InResult, InParams);

		InResult.bHit |= Query.TestCapsule(InBottom, InTop, InRadius);
	}

	if (InParams.Flags & fw::ColiQueryFlag_Phantom)
	{
		ColiQueryPhantomImpl Query(InResult, InParams);

		InResult.bHit |= Query.TestCapsule(InBottom, InTop, InRadius);
	}

	return InResult.bHit;
}

bool fw::ColiQuery::TestCapsuleChar(fw::ColiQueryResult& InResult, const mm::Vec3& InBottom, const mm::Vec3& InTop, float InRadius, const fw::ColiQueryParams& InParams)
{
	InResult.bHit = false;
	InResult.HitCount = 0;

	ColiQueryCharaImpl Query(InResult, InParams);

	InResult.bHit |= Query.TestCapsule(InBottom, InTop, InRadius);

	return InResult.bHit;
}

bool fw::ColiQuery::TestCapsulePhantom(fw::ColiQueryResult& InResult, const mm::Vec3& InBottom, const mm::Vec3& InTop, float InRadius, const fw::ColiQueryParams& InParams)
{
	InResult.bHit = false;
	InResult.HitCount = 0;

	ColiQueryPhantomImpl Query(InResult, InParams);

	InResult.bHit |= Query.TestCapsule(InBottom, InTop, InRadius);

	return InResult.bHit;
}

bool fw::ColiQuery::TestCapsuleObject(fw::ColiQueryResult& InResult, idcoli::Obj* InObj, const mm::Vec3& InBottom, const mm::Vec3& InTop, float InRadius, const fw::ColiQueryParams& InParams)
{
	InResult.bHit = false;
	InResult.HitCount = 0;

	ColiQueryObjImpl Query(InResult, InParams);

	InResult.bHit |= Query.TestCapsule(InObj, InBottom, InTop, InRadius);

	return InResult.bHit;
}

bool fw::ColiQuery::TestLine(fw::ColiQueryResult& InResult, const mm::Vec3& InStart, const mm::Vec3& InEnd, const fw::ColiQueryParams& InParams)
{
	InResult.bHit = false;
	InResult.HitCount = 0;

	if (InParams.Flags & (fw::ColiQueryFlag_Grand | fw::ColiQueryFlag_Char | fw::ColiQueryFlag_GrandChar))
	{
		ColiQueryCharaImpl Query(InResult, InParams);

		InResult.bHit |= Query.TestLine(InStart, InEnd);
	}

	if (InParams.Flags & fw::ColiQueryFlag_Phantom)
	{
		ColiQueryPhantomImpl Query(InResult, InParams);

		InResult.bHit |= Query.TestLine(InStart, InEnd);
	}

	return InResult.bHit;
}

bool fw::ColiQuery::TestLineChar(fw::ColiQueryResult& InResult, const mm::Vec3& InStart, const mm::Vec3& InEnd, const fw::ColiQueryParams& InParams)
{
	InResult.bHit = false;
	InResult.HitCount = 0;

	ColiQueryCharaImpl Query(InResult, InParams);

	InResult.bHit |= Query.TestLine(InStart, InEnd);

	return InResult.bHit;
}

bool fw::ColiQuery::TestLinePhantom(fw::ColiQueryResult& InResult, const mm::Vec3& InStart, const mm::Vec3& InEnd, const fw::ColiQueryParams& InParams)
{
	InResult.bHit = false;
	InResult.HitCount = 0;

	ColiQueryPhantomImpl Query(InResult, InParams);

	InResult.bHit |= Query.TestLine(InStart, InEnd);

	return InResult.bHit;
}

bool fw::ColiQuery::TestLineObject(fw::ColiQueryResult& InResult, idcoli::Obj* InObj, const mm::Vec3& InStart, const mm::Vec3& InEnd, const fw::ColiQueryParams& InParams)
{
	InResult.bHit = false;
	InResult.HitCount = 0;

	ColiQueryObjImpl Query(InResult, InParams);

	InResult.bHit |= Query.TestLine(InObj, InStart, InEnd);

	return InResult.bHit;
}

bool fw::ColiQuery::TestObject(fw::ColiQueryResult& InResult, fw::ColiObj* InColiObj, const fw::ColiQueryParams& InParams)
{
	InResult.bHit = false;
	InResult.HitCount = 0;

	if (InColiObj->IsCharacter())
	{
		if (InParams.Flags & (fw::ColiQueryFlag_Grand | fw::ColiQueryFlag_Char | fw::ColiQueryFlag_GrandChar))
		{
			ColiQueryCharaImpl Query(InResult, InParams);

			InResult.bHit |= Query.TestChar(InColiObj->GetIDObjChar(), InParams.ContactOffset);
		}

		if (InParams.Flags & fw::ColiQueryFlag_Phantom)
		{
			ColiQueryPhantomImpl Query(InResult, InParams);

			InResult.bHit |= Query.TestChar(InColiObj->GetIDObjChar(), InParams.ContactOffset);
		}
	}
	else
	{
		if (InParams.Flags & fw::ColiQueryFlag_Char)
		{
			ColiQueryPhantomImpl Query(InResult, InParams);

			InResult.bHit |= Query.TestPhantom(InColiObj->GetIDObjPhantom(), InParams.ContactOffset);
		}
	}

	return InResult.bHit;
}

bool fw::ColiQuery::TestObjectChar(fw::ColiQueryResult& InResult, fw::ColiObj* InColiObj, const fw::ColiQueryParams& InParams)
{
	InResult.bHit = false;
	InResult.HitCount = 0;

	if (InColiObj->IsCharacter())
	{
		ColiQueryCharaImpl Query(InResult, InParams);

		InResult.bHit |= Query.TestChar(InColiObj->GetIDObjChar(), InParams.ContactOffset);
	}
	else if (InColiObj->IsPhantom())
	{
		ColiQueryPhantomImpl Query(InResult, InParams);

		InResult.bHit |= Query.TestPhantom(InColiObj->GetIDObjPhantom(), InParams.ContactOffset);
	}

	return InResult.bHit;
}

bool fw::ColiQuery::TestObjectPhantom(fw::ColiQueryResult& InResult, fw::ColiObj* InColiObj, const fw::ColiQueryParams& InParams)
{
	InResult.bHit = false;
	InResult.HitCount = 0;

	if (InColiObj->IsCharacter())
	{
		ColiQueryPhantomImpl Query(InResult, InParams);

		InResult.bHit |= Query.TestChar(InColiObj->GetIDObjChar(), InParams.ContactOffset);
	}

	return InResult.bHit;
}

bool fw::ColiQuery::GetSnapPos(mm::Vec3& OutPos, const mm::Vec3& InPos, float InRange, fw::ColiMaterialFlags InMaterialFlags)
{
	fw::ColiQueryResult Result;
	fw::ColiQueryParams Params;

	Params.Type = fw::ColiQueryType_ResultOne;
	Params.Flags = fw::ColiQueryFlag_Grand | fw::ColiQueryFlag_GrandChar;
	Params.MaterialFlags = InMaterialFlags;

	TestLine(Result, InPos, InPos - mm::Vec3(0.0f, InRange, 0.0f), Params);

	if (Result.bHit)
	{
		OutPos = Result.Hits[0].Position;

		return true;
	}
	else
	{
		OutPos = InPos;

		return false;
	}
}
