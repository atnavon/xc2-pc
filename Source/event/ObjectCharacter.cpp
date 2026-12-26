#include "ObjectCharacter.h"

#include "Chara.h"
#include "FrameManager.h"

event::ObjectCharacter::ObjectCharacter(const char* InName)
	: event::Object(event::ObjectType_Character, InName)
{
}

event::ObjectCharacter::~ObjectCharacter()
{
	mm::Delete(event::Mem_System, Character);
}

void event::ObjectCharacter::Clear()
{
	if (Character)
	{
		Character->Clear();
	}
}

void event::ObjectCharacter::Start()
{
	if (Character)
	{
		Character->Start();
	}
}

void event::ObjectCharacter::End()
{
	if (Character)
	{
		Character->End();
	}
}

void event::ObjectCharacter::Update()
{
	event::FrameInfo FrameInfo = event::FrameManager::Get().GetFrameInfo();

	if (Character)
	{
		Character->Update(FrameInfo);
	}
}

void event::ObjectCharacter::Tail()
{
	event::FrameInfo FrameInfo = event::FrameManager::Get().GetFrameInfo();

	if (Character)
	{
		Character->Tail(FrameInfo);
	}
}

bool event::ObjectCharacter::IsLoading() const
{
	return Character->IsLoading();
}

void event::ObjectCharacter::CreateGhost()
{
	Character = mm::New<event::Chara>(MM_TAG_ALLOC(event::Mem_System), Name);
	Character->CreateGhost();
}

void event::ObjectCharacter::CreateGameObj(GfObjHandle InGameObjHandle)
{
	Character = mm::New<event::Chara>(MM_TAG_ALLOC(event::Mem_System), Name);
	Character->CreateGameObj(InGameObjHandle);
}

void event::ObjectCharacter::CreateGameObj(event::CharaGameObjType InGameObjType, uint32 InGameObjId, uint32 InViewIndex, uint32 InBladeId)
{
	Character = mm::New<event::Chara>(MM_TAG_ALLOC(event::Mem_System), Name);
	Character->CreateGameObj(InGameObjType, InGameObjId, InViewIndex, InBladeId);
}

void event::ObjectCharacter::CreateModel(const char* InPath, uint32 InExtraPartsId, uint32 InViewIndex)
{
	Character = mm::New<event::Chara>(MM_TAG_ALLOC(event::Mem_System), Name);
	Character->CreateModel(InPath, InExtraPartsId, InViewIndex);
}

void event::ObjectCharacter::SetPosition(const event::PosAxis& InPosAxis)
{
	PosAxis = InPosAxis;

	Character->SetPosition(InPosAxis.CalcPos());
	Character->Unmount();
}

void event::ObjectCharacter::SetRotation(const event::RotAxis& InRotAxis)
{
	RotAxis = InRotAxis;

	Character->SetRotation(InRotAxis.CalcRot(Character->GetPositionTo()));
	Character->Unmount();
}

void event::ObjectCharacter::LinearPosition(const event::PosAxis& InPosAxis, bool bInAlignToGround, float InDuration, event::Curve InCurve)
{
	PosAxis = InPosAxis;

	Character->LinearPosition(InPosAxis.CalcPos(), bInAlignToGround, InDuration, InCurve);
	Character->Unmount();
}

void event::ObjectCharacter::LinearRotation(const event::RotAxis& InRotAxis, float InDuration, event::Curve InCurve)
{
	RotAxis = InRotAxis;

	Character->LinearRotation(InRotAxis.CalcRot(Character->GetPositionTo()), InDuration, InCurve);
	Character->Unmount();
}

void event::ObjectCharacter::WalkPosition(const event::PosAxis& InPosAxis, event::CharaWalkType InType, bool bInAlignToGround)
{
	PosAxis = InPosAxis;

	Character->WalkPosition(InPosAxis.CalcPos(), InType, bInAlignToGround);
	Character->Unmount();
}

void event::ObjectCharacter::TurnRotation(const event::RotAxis& InRotAxis, event::CharaTurnType InType, float InSpeed)
{
	RotAxis = InRotAxis;

	Character->TurnRotation(InRotAxis.CalcRot(Character->GetPositionTo()), InType, InSpeed);
	Character->Unmount();
}

void event::ObjectCharacter::SetTarget(const event::TarAxis& InTarAxis, float InDuration, event::CharaTargetType InType, event::CharaAimType InAimType, float InBlendInDuration, float InBlendOutDuration)
{
	TarAxis = InTarAxis;

	Character->SetTarget(InTarAxis, InDuration, InType, InAimType, InBlendInDuration, InBlendOutDuration);
}

void event::ObjectCharacter::ResetTarget()
{
	Character->ResetTarget();
}

event::Chara* event::ObjectCharacter::GetCharacter()
{
	return Character;
}

GfObjHandle event::ObjectCharacter::GetGameObjHandle() const
{
	return Character->GetGameObjHandle();
}

float event::ObjectCharacter::GetEyeOffset() const
{
	return Character->GetEyeOffset();
}

mm::Vec3 event::ObjectCharacter::GetEyePosition() const
{
	return Character->GetEyePosition();
}

mm::Vec3 event::ObjectCharacter::GetTarget() const
{
	return Character->GetTarget();
}

bool event::ObjectCharacter::IsTarget() const
{
	return Character->IsTarget();
}
