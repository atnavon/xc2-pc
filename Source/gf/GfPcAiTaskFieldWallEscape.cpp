#include "GfPcAiTaskFieldWallEscape.h"

#include "GfComPropertyPc.h"
#include "GfPcAiCommon.h"

GfPcAiTaskFieldWallEscape::GfPcAiTaskFieldWallEscape(const char* InName)
	: GfPcAiTaskField(InName)
{
}

GfPcAiTaskFieldWallEscape::~GfPcAiTaskFieldWallEscape()
{
}

bool GfPcAiTaskFieldWallEscape::TestCondition(const GfPcAiBlackboardField& InBlackboard)
{
	if (not InBlackboard.PropertyComponent->IsWall())
	{
		return false;
	}

	return InBlackboard.PropertyComponent->CalcParentPlayerPush(InBlackboard.PropertyComponent->GetTransform().Position, InBlackboard.PropertyComponent->GetAiWallParams()->EscapeRange, PushVector);
}

void GfPcAiTaskFieldWallEscape::Update(GfPcAiBlackboardField& InBlackboard)
{
	InBlackboard.PropertyComponent->SetInputY(mm::Math::Sign(mm::Vec3::Dot(PushVector, InBlackboard.PropertyComponent->GetWorldUpDir())));
	InBlackboard.PropertyComponent->SetInputX(mm::Math::Sign(mm::Vec3::Dot(PushVector, InBlackboard.PropertyComponent->GetWorldRightDir())));
}
