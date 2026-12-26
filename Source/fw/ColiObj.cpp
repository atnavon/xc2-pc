#include "ColiObj.h"

#include "ColiManager.h"
#include "ReferenceFrame.h"

#include "idcoli/Manager.h"
#include "idcoli/ObjBase.h"
#include "idcoli/ObjChar.h"
#include "idcoli/ObjGrand.h"
#include "idcoli/ObjPhantom.h"

fw::ColiObj* fw::ColiObj::CreateCharacter(const fw::ColiCharacterParams& InParams, fw::ReferenceFrame* InFrame)
{
	idcoli::ObjChar* IDObjChar = idcoli::Manager::Get().CreateCharacter();

	fw::ColiObj* ColiObj = mm::New<fw::ColiObj>(MM_TAG_ALLOC(fw::Mem_Proc));

	ColiObj->IDObj = IDObjChar;
	ColiObj->SetHitMaterialFlags(~(fw::ColiMaterialFlag_Water | fw::ColiMaterialFlag_Kill));

	fw::ColiManager::Get().RegisterColiObj(ColiObj);

	ColiObj->SetupCharacter(InParams, InFrame);

	return ColiObj;
}

fw::ColiObj* fw::ColiObj::CreatePhantom(const fw::ColiPhantomParams& InParams, fw::ReferenceFrame* InFrame)
{
	idcoli::ObjPhantom* IDObjPhantom = idcoli::Manager::Get().CreatePhantom();

	fw::ColiObj* ColiObj = mm::New<fw::ColiObj>(MM_TAG_ALLOC(fw::Mem_Proc));

	ColiObj->IDObj = IDObjPhantom;

	fw::ColiManager::Get().RegisterColiObj(ColiObj);

	ColiObj->SetupPhantom(InParams, InFrame);

	return ColiObj;
}

fw::ColiObj* fw::ColiObj::CreateGrand(const void* InBinData)
{
	idcoli::ObjGrand* IDObjGrand = idcoli::Manager::Get().CreateGrand(InBinData);

	fw::ColiObj* ColiObj = mm::New<fw::ColiObj>(MM_TAG_ALLOC(fw::Mem_Proc));

	ColiObj->IDObj = IDObjGrand;
	ColiObj->Shape.Type = fw::ColiShapeType_Grand;

	fw::ColiManager::Get().RegisterColiObj(ColiObj);

	return ColiObj;
}

fw::ColiObj::ColiObj()
	: mm::RefObj(fw::Mem_Proc)
{
}

fw::ColiObj::~ColiObj()
{
	mm::Release(IDObj);

	fw::ColiManager::Get().UnregisterColiObj(this);
}

void fw::ColiObj::Update()
{
}

void fw::ColiObj::PostUpdate()
{
	if (Type == fw::ColiObjType_Movable or Flags.Test(fw::ColiObjFlag_SyncMatrix))
	{
		if (Frame and IDObj)
		{
			Flags.Clear(fw::ColiObjFlag_SyncMatrix);

			SetMatrix(Frame->GetSyncedWorldMatrix());
		}
	}
}

void fw::ColiObj::Enter(const fw::ContactEnterInfo& InEnterInfo)
{
	if (ContactListener)
	{
		if (ContactListenerFlags.Test(fw::ContactListenerFlag_Enter))
		{
			ContactListener->IColiContactListener_Enter(InEnterInfo);
		}
	}
}

void fw::ColiObj::Contact(const fw::ContactEnterInfo& InContactInfo)
{
	if (ContactListener)
	{
		if (ContactListenerFlags.Test(fw::ContactListenerFlag_Contact))
		{
			ContactListener->IColiContactListener_Contact(InContactInfo);
		}
	}
}

void fw::ColiObj::Leave(const fw::ContactLeaveInfo& InLeaveInfo)
{
	if (ContactListener)
	{
		if (ContactListenerFlags.Test(fw::ContactListenerFlag_Leave))
		{
			ContactListener->IColiContactListener_Leave(InLeaveInfo);
		}
	}
}

idcoli::Obj* fw::ColiObj::GetIDObj() const
{
	return IDObj;
}

idcoli::ObjBase* fw::ColiObj::GetIDObjBase() const
{
	if (IDObj)
	{
		switch (IDObj->GetType())
		{
			case idcoli::ObjType_Character:
			case idcoli::ObjType_Phantom:
				return mm::BaseCast<idcoli::ObjBase>(IDObj);
		}
	}

	return nullptr;
}

idcoli::ObjChar* fw::ColiObj::GetIDObjChar() const
{
	if (IDObj and IDObj->GetType() == idcoli::ObjType_Character)
	{
		return mm::BaseCast<idcoli::ObjChar>(IDObj);
	}

	return nullptr;
}

idcoli::ObjPhantom* fw::ColiObj::GetIDObjPhantom() const
{
	if (IDObj and IDObj->GetType() == idcoli::ObjType_Phantom)
	{
		return mm::BaseCast<idcoli::ObjPhantom>(IDObj);
	}

	return nullptr;
}

idcoli::ObjGrand* fw::ColiObj::GetIDObjGrand() const
{
	if (IDObj and IDObj->GetType() == idcoli::ObjType_Grand)
	{
		return mm::BaseCast<idcoli::ObjGrand>(IDObj);
	}

	return nullptr;
}

void fw::ColiObj::SetupCharacter(const fw::ColiCharacterParams& InParams, fw::ReferenceFrame* InFrame)
{
	SetType(InParams.Type);
	SetPriority(InParams.Priority);
	SetHitMaterialFlags(InParams.HitMaterialFlags);
	SetMaterialFlags(InParams.MaterialFlags);
	SetUserData(InParams.UserData);
	SetContactListener(InParams.ContactListener, InParams.ContactListenerFlags);
	SetShapeMatrix(InParams.ShapeMatrix);
	SetScale(InParams.Scale);
	SetState(fw::ColiObjState_CollisionGround, InParams.bCollisionGround);
	SetState(fw::ColiObjState_CollisionChar, InParams.bCollisionChar);
	SetShape(InParams.Shape);
	SetFrame(InFrame);
}

void fw::ColiObj::SetupPhantom(const fw::ColiPhantomParams& InParams, fw::ReferenceFrame* InFrame)
{
	SetType(InParams.Type);
	SetHitMaterialFlags(InParams.HitMaterialFlags);
	SetMaterialFlags(InParams.MaterialFlags);
	SetUserData(InParams.UserData);
	SetShapeMatrix(InParams.ShapeMatrix);
	SetScale(InParams.Scale);
	SetShape(InParams.Shape);
	SetFrame(InFrame);
}

void fw::ColiObj::SetType(fw::ColiObjType InType)
{
	Type = InType;

	if (InType == fw::ColiObjType_Static)
	{
		Flags.Set(fw::ColiObjFlag_SyncMatrix);
	}
}

void fw::ColiObj::SetActivate(bool bInActivate)
{
	if (idcoli::ObjChar* IDObjChar = GetIDObjChar())
	{
		IDObjChar->SetState(idcoli::ObjState_Deactivate, not bInActivate);
	}
}

void fw::ColiObj::SetPriority(uint32 InPriority)
{
	if (idcoli::ObjChar* IDObjChar = GetIDObjChar())
	{
		IDObjChar->SetSweepPriority(InPriority);
	}
}

void fw::ColiObj::SetHandle(uint32 InHandle)
{
	IDUserData.SetHandle(InHandle);

	if (IDObj)
	{
		IDObj->SetUserData(&IDUserData);
	}
}

void fw::ColiObj::SetUserData(fw::ColiUserData* InUserData)
{
	UserData = InUserData;
}

void fw::ColiObj::SetContactListener(fw::IColiContactListener* InListener, fw::ContactListenerFlags InFlags)
{
	ContactListener = InListener;
	ContactListenerFlags = InFlags;
}

void fw::ColiObj::SetMaterialFlags(fw::ColiMaterialFlags InFlags)
{
	if (idcoli::ObjBase* IDObjBase = GetIDObjBase())
	{
		IDObjBase->SetMaterialPropertyBitmap(InFlags);
	}
}

void fw::ColiObj::SetHitMaterialFlags(fw::ColiMaterialFlags InFlags)
{
	if (idcoli::ObjBase* IDObjBase = GetIDObjBase())
	{
		IDObjBase->SetOffMaterialPropertyBitmap(~InFlags);
	}
}

void fw::ColiObj::SetMatrix(const mm::Mat44& InMatrix)
{
	Matrix = InMatrix;

	if (idcoli::ObjBase* IDObjBase = GetIDObjBase())
	{
		IDObjBase->SetMatrix(mm::Mat44::Mul(ShapeMatrix, mm::Mat44::Scale(InMatrix, mm::Vec3(Scale))));
	}
}

void fw::ColiObj::SetMatrixInstantly(const mm::Mat44& InMatrix)
{
	Matrix = InMatrix;

	if (idcoli::ObjBase* IDObjBase = GetIDObjBase())
	{
		IDObjBase->SetMatrixNow(mm::Mat44::Mul(ShapeMatrix, mm::Mat44::Scale(InMatrix, mm::Vec3(Scale))));
	}
}

void fw::ColiObj::SetScale(float InScale)
{
	Scale = InScale;
}

void fw::ColiObj::SetShape(const fw::ColiShape& InShape)
{
	Shape = InShape;

	switch (Shape.Type)
	{
		case fw::ColiShapeType_Sphere:
		{
			ResetSphere(Shape.Sphere.Radius);

			break;
		}
		case fw::ColiShapeType_Capsule:
		{
			ResetCapsule(Shape.Capsule.Height, Shape.Capsule.Radius, Shape.Capsule.bInvert);

			break;
		}
		case fw::ColiShapeType_Box:
		{
			ResetBox(Shape.Box.Size, Shape.Box.bInvert);

			break;
		}
		case fw::ColiShapeType_Char:
		{
			ResetCharacter(Shape.Char.Height, Shape.Char.Radius);

			break;
		}
		case fw::ColiShapeType_Data:
		{
			ResetData(Shape.Data.BinData);

			break;
		}
	}
}

void fw::ColiObj::SetShapeMatrix(const mm::Mat44& InMatrix)
{
	ShapeMatrix = InMatrix;
}

void fw::ColiObj::SetFrame(fw::ReferenceFrame* InFrame)
{
	Frame = InFrame;

	if (InFrame)
	{
		SetMatrixInstantly(InFrame->GetSyncedWorldMatrix());
	}
}

void fw::ColiObj::SetState(fw::ColiObjState InState, bool bInEnable)
{
	if (idcoli::ObjChar* IDObjChar = GetIDObjChar())
	{
		IDObjChar->SetState((idcoli::ObjState)InState, bInEnable);
	}
}

void fw::ColiObj::SetAdsorption(float InAdsorption)
{
	if (idcoli::ObjChar* IDObjChar = GetIDObjChar())
	{
		IDObjChar->SetAdsorption(InAdsorption);
	}
}

void fw::ColiObj::ResetSphere(float InRadius)
{
	if (Shape.Type == fw::ColiShapeType_Sphere)
	{
		Shape.Sphere.Radius = InRadius;

		if (idcoli::ObjChar* IDObjChar = GetIDObjChar())
		{
			IDObjChar->CreateSphere(InRadius);
		}
		else if (idcoli::ObjPhantom* IDObjPhantom = GetIDObjPhantom())
		{
			IDObjPhantom->CreateSphere(InRadius);
		}
	}
}

void fw::ColiObj::ResetCapsule(float InHeight, float InRadius, bool bInInvert)
{
	if (Shape.Type == fw::ColiShapeType_Capsule)
	{
		Shape.Capsule.Height = InHeight;
		Shape.Capsule.Radius = InRadius;

		if (idcoli::ObjChar* IDObjChar = GetIDObjChar())
		{
			IDObjChar->CreateCapsule(InHeight, InRadius, bInInvert);
		}
		else if (idcoli::ObjPhantom* IDObjPhantom = GetIDObjPhantom())
		{
			IDObjPhantom->CreateCapsule(InHeight, InRadius);
		}
	}
}

void fw::ColiObj::ResetBox(const mm::Vec3& InSize, bool bInInvert)
{
	if (Shape.Type == fw::ColiShapeType_Box)
	{
		Shape.Box.Size = InSize;
		Shape.Box.bInvert = bInInvert;

		if (idcoli::ObjChar* IDObjChar = GetIDObjChar())
		{
			IDObjChar->CreateBox(InSize, bInInvert);
		}
		else if (idcoli::ObjPhantom* IDObjPhantom = GetIDObjPhantom())
		{
			IDObjPhantom->CreateBox(InSize);
		}
	}
}

void fw::ColiObj::ResetCharacter(float InHeight, float InRadius)
{
	if (Shape.Type == fw::ColiShapeType_Char)
	{
		Shape.Char.Height = InHeight;
		Shape.Char.Radius = InRadius;

		if (idcoli::ObjChar* IDObjChar = GetIDObjChar())
		{
			IDObjChar->CreateCharacter(InHeight, InRadius);
		}
		else if (idcoli::ObjPhantom* IDObjPhantom = GetIDObjPhantom())
		{
			IDObjPhantom->CreateCharacter(InHeight, InRadius);
		}
	}
}

void fw::ColiObj::ResetData(const void* InBinData)
{
	if (Shape.Type == fw::ColiShapeType_Data)
	{
		Shape.Data.BinData = InBinData;

		if (idcoli::ObjChar* IDObjChar = GetIDObjChar())
		{
			IDObjChar->CreateData(Shape.Data.BinData);
		}
	}
}

bool fw::ColiObj::TestAttr(fw::ColiObjAttr InAttr) const
{
	if (idcoli::ObjChar* IDObjChar = GetIDObjChar())
	{
		return IDObjChar->IsAttr((idcoli::ObjAttr)InAttr);
	}

	return false;
}

bool fw::ColiObj::TestState(fw::ColiObjState InState) const
{
	if (idcoli::ObjChar* IDObjChar = GetIDObjChar())
	{
		return IDObjChar->IsState((idcoli::ObjState)InState);
	}

	return false;
}

fw::ColiObjType fw::ColiObj::GetType() const
{
	return Type;
}

uint32 fw::ColiObj::GetHandle() const
{
	return IDUserData.GetHandle();
}

fw::ColiUserData* fw::ColiObj::GetUserData() const
{
	return UserData;
}

const mm::Mat44& fw::ColiObj::GetMatrix() const
{
	return Matrix;
}

const fw::ColiShape& fw::ColiObj::GetShape() const
{
	return Shape;
}

fw::ColiMaterialFlags fw::ColiObj::GetHitMaterialFlags() const
{
	if (idcoli::ObjBase* IDObjBase = GetIDObjBase())
	{
		return fw::ColiMaterialFlags(~IDObjBase->GetOffMaterialPropertyBitmap());
	}

	return fw::ColiMaterialFlag_None;
}

bool fw::ColiObj::GetAABB(mm::Vec3& OutMin, mm::Vec3& OutMax) const
{
	if (idcoli::ObjBase* IDObjBase = GetIDObjBase())
	{
		OutMin = IDObjBase->GetAABB().Min;
		OutMax = IDObjBase->GetAABB().Max;

		return true;
	}
	else if (idcoli::ObjGrand* IDObjGrand = GetIDObjGrand())
	{
		idcoli::AABB AABB = IDObjGrand->GetAABB();

		OutMin = AABB.Min;
		OutMax = AABB.Max;

		return true;
	}

	return false;
}

uint32 fw::ColiObj::GetPriority() const
{
	if (idcoli::ObjChar* IDObjChar = GetIDObjChar())
	{
		return IDObjChar->GetSweepPriority();
	}

	return 0;
}

float fw::ColiObj::GetScale() const
{
	return Scale;
}

float fw::ColiObj::GetAdsorption() const
{
	if (idcoli::ObjChar* IDObjChar = GetIDObjChar())
	{
		return IDObjChar->GetAdsorption();
	}

	return 0.0f;
}

bool fw::ColiObj::IsActivate() const
{
	if (idcoli::ObjChar* IDObjChar = GetIDObjChar())
	{
		return not IDObjChar->IsState(idcoli::ObjState_Deactivate);
	}

	return true;
}

bool fw::ColiObj::IsCharacter() const
{
	return IDObj and IDObj->GetType() == idcoli::ObjType_Character;
}

bool fw::ColiObj::IsPhantom() const
{
	return IDObj and IDObj->GetType() == idcoli::ObjType_Phantom;
}

bool fw::ColiObj::IsGrand() const
{
	return IDObj and IDObj->GetType() == idcoli::ObjType_Grand;
}

bool fw::ColiObj::IsContactGround() const
{
	if (idcoli::ObjChar* IDObjChar = GetIDObjChar())
	{
		return IDObjChar->IsAttr(idcoli::ObjAttr_ContactGround);
	}

	return false;
}

bool fw::ColiObj::IsContactWall() const
{
	if (idcoli::ObjChar* IDObjChar = GetIDObjChar())
	{
		return IDObjChar->IsAttr(idcoli::ObjAttr_ContactWall);
	}

	return false;
}
