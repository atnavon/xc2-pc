#include "GfComCollider.h"

#include "GfComModel.h"
#include "GfComTransform.h"
#include "GfMessage.h"
#include "GfObj.h"

#include "fw/AnimationManager.h"
#include "fw/ColiMoveObj.h"

GfComCollider::GfComCollider()
	: ColliderUserData(this)
{
	ColiObjs.Initialize(GfMem_Program);
}

GfComCollider::~GfComCollider()
{
}

void GfComCollider::IColiContactListener_Contact(const fw::ContactEnterInfo& InContactInfo)
{
	if (GfComColliderUserData* UserData = mm::RTTI::Cast<GfComColliderUserData>(InContactInfo.ContactColiObj->GetUserData()))
	{
		GfMsgObjColiContact ColiContactMsg;

		ColiContactMsg.ContactObjHandle = UserData->GetCollider()->GetObjHandle();
		ColiContactMsg.Info = &InContactInfo;

		GetObj()->ReceiveMessage(ColiContactMsg);
	}
}

void GfComCollider::IColiContactListener_Enter(const fw::ContactEnterInfo& InEnterInfo)
{
	if (GfComColliderUserData* UserData = mm::RTTI::Cast<GfComColliderUserData>(InEnterInfo.ContactColiObj->GetUserData()))
	{
		GfMsgObjColiEnter ColiEnterMsg;

		ColiEnterMsg.ContactObjHandle = UserData->GetCollider()->GetObjHandle();
		ColiEnterMsg.Info = &InEnterInfo;

		GetObj()->ReceiveMessage(ColiEnterMsg);
	}
}

void GfComCollider::IColiContactListener_Leave(const fw::ContactLeaveInfo& InLeaveInfo)
{
	if (GfComColliderUserData* UserData = mm::RTTI::Cast<GfComColliderUserData>(InLeaveInfo.ContactColiObj->GetUserData()))
	{
		GfMsgObjColiLeave ColiLeaveMsg;

		ColiLeaveMsg.ContactObjHandle = UserData->GetCollider()->GetObjHandle();
		ColiLeaveMsg.Info = &InLeaveInfo;

		GetObj()->ReceiveMessage(ColiLeaveMsg);
	}
}

void GfComCollider::Cleanup()
{
	if (AnimModifier.IsBound())
	{
		if (fw::AnimationManager* AnimationManager = fw::AnimationManager::GetPtr())
		{
			AnimationManager->RemoveAfterModifier(GetLayerIndex(), &AnimModifier);
		}

		AnimModifier.Unbind();
	}

	for (uint32 i = 0; i < ColiObjs.GetSize(); ++i)
	{
		if (fw::ColiObj* ColiObj = ColiObjs[i])
		{
			ColiObj->SetContactListener(nullptr, fw::ContactListenerFlags());
			ColiObj->SetUserData(nullptr);
		}

		mm::SafeRelease(ColiObjs[i]);
	}

	ColiObjs.Clear();
}

void GfComCollider::Setup()
{
	ColiObjs.Resize(2);
}

void GfComCollider::CreateCharacterCollider(uint32 InIndex, const fw::ColiCharacterParams& InParams, fw::ReferenceFrame* InFrame, bool bInMove)
{
	if (not InFrame)
	{
		InFrame = GetObj()->GetTransformComponent()->GetFrame();
	}

	fw::ColiObj* ColiObj;

	if (bInMove)
	{
		ColiObj = fw::ColiMoveObj::CreateCharacter(InParams, InFrame);
	}
	else
	{
		ColiObj = fw::ColiObj::CreateCharacter(InParams, InFrame);
	}

	ColiObjs[InIndex] <<= ColiObj;

	ColiObj->SetContactListener(this, InParams.ContactListenerFlags);
	ColiObj->SetUserData(&ColliderUserData);

	if (InParams.Shape.Type == fw::ColiShapeType_Data)
	{
		if (GfComModel* ModelComponent = GetObj()->GetModelComponent())
		{
			AnimModifier.Bind(ModelComponent->GetModelObj(), ColiObj, GfMem_Program);

			if (fw::AnimationManager* AnimationManager = fw::AnimationManager::GetPtr())
			{
				AnimationManager->AddAfterModifier(GetLayerIndex(), &AnimModifier);
			}
		}
	}
}

void GfComCollider::SetColliderScale(uint32 InIndex, float InScale)
{
	if (fw::ColiObj* ColiObj = GetColiObj(InIndex))
	{
		ColiObj->SetScale(InScale);
	}
}

fw::ColiObj* GfComCollider::GetColiObj(uint32 InIndex) const
{
	return ColiObjs[InIndex];
}

uint32 GfComCollider::GetColiCount() const
{
	return ColiObjs.GetSize();
}
