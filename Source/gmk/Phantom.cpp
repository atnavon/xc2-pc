#include "Phantom.h"

#include "IPhantomEventListener.h"
#include "Obj.h"
#include "PhantomManager.h"

gmk::Phantom::Phantom()
{
	gmk::PhantomManager::Get().AddPhantom(this);
}

gmk::Phantom::~Phantom()
{
	gmk::PhantomManager::Get().RemovePhantom(this);

	Dispose();
}

void gmk::Phantom::Create(const gmk::PhantomParams& InParams)
{
	Dispose();

	Params = InParams;

	fw::ColiPhantomParams ColiParams;

	ColiParams.UserData = this;

	switch (InParams.Type)
	{
		case gmk::PhantomType_Sphere:
			ColiParams.Shape.Type = fw::ColiShapeType_Sphere;
			ColiParams.Shape.Sphere.Radius = InParams.Size.X;
			break;
		case gmk::PhantomType_Capsule:
			ColiParams.Shape.Type = fw::ColiShapeType_Capsule;
			ColiParams.Shape.Capsule.Height = InParams.Size.Y;
			ColiParams.Shape.Capsule.Radius = InParams.Size.X;
			break;
		case gmk::PhantomType_Box:
			ColiParams.Shape.Type = fw::ColiShapeType_Box;
			ColiParams.Shape.Box.Size = InParams.Size;
			break;
	}

	ColiObj <<= fw::ColiObj::CreatePhantom(ColiParams, nullptr);
	ColiObj->SetMatrix(mm::Mat44::YawPitchRollTranslation(InParams.Rotation, InParams.Position));
}

void gmk::Phantom::Create(gmk::Obj* InObj, gmk::IPhantomEventListener* InEventListener, bool bInParty)
{
	gmk::PhantomParams PhantomParams;

	switch (InObj->GetShapeType())
	{
		case gmk::ShapeType_Sphere:
		{
			PhantomParams.Type = gmk::PhantomType_Sphere;
			PhantomParams.Size.X = mm::Math::Abs(InObj->GetScale().X * 0.5f);

			break;
		}
		case gmk::ShapeType_Capsule:
		{
			PhantomParams.Type = gmk::PhantomType_Capsule;
			PhantomParams.Size.X = mm::Math::Abs(InObj->GetScale().X * 0.5f);
			PhantomParams.Size.Y = mm::Math::Abs(InObj->GetScale().Y);

			break;
		}
		case gmk::ShapeType_Box:
		{
			PhantomParams.Type = gmk::PhantomType_Box;
			PhantomParams.Size = mm::Vec3::Abs(InObj->GetScale() * 0.5f);

			break;
		}
		default:
		{
			return;
		}
	}

	PhantomParams.Position = InObj->GetPosition();
	PhantomParams.Rotation = InObj->GetRotation();
	PhantomParams.EventListener = InEventListener;
	PhantomParams.bParty = bInParty;

	Create(PhantomParams);

	Name = InObj->GetName();
}

void gmk::Phantom::Dispose()
{
	if (ColiObj)
	{
		ColiObj->SetUserData(nullptr);

		mm::SafeRelease(ColiObj);
	}

	bEnter = false;
	Name = nullptr;
}

void gmk::Phantom::Update(const fw::ColiQueryResult* InQueryResults)
{
	if (not ColiObj)
	{
		return;
	}

	uint32 ResultCount = Params.bParty ? GF_PARTY_ACTIVE_MAX : 1;
	uint32 ResultIndex = NO_INDEX;
	uint32 HitIndex = NO_INDEX;

	for (uint32 i = 0; i < ResultCount; ++i)
	{
		const fw::ColiQueryResult& Result = InQueryResults[i];

		for (uint32 j = 0; j < Result.HitCount; ++j)
		{
			if (Result.Hits[j].ColiObj->GetUserData() == this)
			{
				ResultIndex = i;
				HitIndex = j;

				break;
			}
		}

		if (ResultIndex != NO_INDEX)
		{
			break;
		}
	}

	bool bNewEnter = HitIndex != NO_INDEX;

	if (bEnter != bNewEnter)
	{
		bEnter = bNewEnter;

		if (Params.EventListener)
		{
			if (bEnter)
			{
				gmk::PhantomEnterInfo EnterInfo;

				EnterInfo.Phantom = this;
				EnterInfo.QueryResult = &InQueryResults[ResultIndex];
				EnterInfo.HitIndex = HitIndex;

				Params.EventListener->IPhantomEventListener_OnEnter(EnterInfo);
			}
			else
			{
				gmk::PhantomLeaveInfo LeaveInfo;

				LeaveInfo.Phantom = this;

				Params.EventListener->IPhantomEventListener_OnLeave(LeaveInfo);
			}
		}
	}
}

bool gmk::Phantom::IsEnter() const
{
	return bEnter;
}

bool gmk::Phantom::IsValid() const
{
	return ColiObj != nullptr;
}
