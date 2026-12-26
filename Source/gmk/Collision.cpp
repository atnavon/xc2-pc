#include "Collision.h"

#include "Obj.h"

#include "gf/GfComCollider.h"
#include "gf/GfComColliderUserData.h"
#include "gf/GfGameManager.h"

gmk::Collision::Collision()
{
}

gmk::Collision::~Collision()
{
	Dispose();
}

void gmk::Collision::IColiContactListener_Enter(const fw::ContactEnterInfo& InEnterInfo)
{
	if (GfComColliderUserData* UserData = mm::RTTI::Cast<GfComColliderUserData>(InEnterInfo.ContactColiObj->GetUserData()))
	{
		if (UserData->GetCollider()->GetObjHandle() == GfGameManager::GetPartyLeader())
		{
			bEnter = true;
			bInside = true;
		}
	}
}

void gmk::Collision::IColiContactListener_Leave(const fw::ContactLeaveInfo& InLeaveInfo)
{
	if (GfComColliderUserData* UserData = mm::RTTI::Cast<GfComColliderUserData>(InLeaveInfo.ContactColiObj->GetUserData()))
	{
		if (UserData->GetCollider()->GetObjHandle() == GfGameManager::GetPartyLeader())
		{
			bInside = false;
		}
	}
}

void gmk::Collision::Create(gmk::Obj* InObj, bool bInInvert)
{
	Dispose();

	fw::ColiCharacterParams ColiParams;

	ColiParams.Priority = GfColiPrio_Barrier;
	ColiParams.bCollisionGround = false;
	ColiParams.MaterialFlags = fw::ColiMaterialFlag_Barrier;
	ColiParams.UserData = this;
	ColiParams.ContactListener = this;
	ColiParams.ContactListenerFlags = fw::ContactListenerFlags(fw::ContactListenerFlag_Enter, fw::ContactListenerFlag_Leave);

	mm::Vec3 Scale = InObj->GetScale();

	switch (InObj->GetShapeType())
	{
		case gmk::ShapeType_Sphere:
		{
			ColiParams.Shape.Type = fw::ColiShapeType_Sphere;
			ColiParams.Shape.Sphere.Radius = Scale.X * 0.5f;

			break;
		}
		case gmk::ShapeType_Capsule:
		{
			ColiParams.Shape.Type = fw::ColiShapeType_Capsule;
			ColiParams.Shape.Capsule.Height = Scale.Y;
			ColiParams.Shape.Capsule.Radius = Scale.X * 0.5f;
			ColiParams.Shape.Capsule.bInvert = bInInvert;

			break;
		}
		case gmk::ShapeType_Box:
		{
			ColiParams.Shape.Type = fw::ColiShapeType_Box;
			ColiParams.Shape.Box.Size = Scale * 0.5f;
			ColiParams.Shape.Box.bInvert = bInInvert;

			break;
		}
		default:
		{
			return;
		}
	}

	ColiObj <<= fw::ColiObj::CreateCharacter(ColiParams, nullptr);
	ColiObj->SetMatrix(mm::Mat44::YawPitchRollTranslation(InObj->GetRotation(), InObj->GetPosition()));
}

void gmk::Collision::Dispose()
{
	if (ColiObj)
	{
		ColiObj->SetContactListener(nullptr, fw::ContactListenerFlags());
		ColiObj->SetUserData(nullptr);

		mm::SafeRelease(ColiObj);
	}
}

void gmk::Collision::Update()
{
	if (ColiObj)
	{
		bEnter = false;
	}
}

bool gmk::Collision::IsEnter() const
{
	return bEnter;
}

bool gmk::Collision::IsInside() const
{
	return bInside;
}

bool gmk::Collision::IsValid() const
{
	return ColiObj != nullptr;
}
