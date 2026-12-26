#include "GfPcAiTaskFieldIdle.h"

#include "GfComPropertyPc.h"

GfPcAiTaskFieldIdle::GfPcAiTaskFieldIdle(const char* InName)
	: GfPcAiTaskField(InName)
{
}

GfPcAiTaskFieldIdle::~GfPcAiTaskFieldIdle()
{
}

void GfPcAiTaskFieldIdle::Update(GfPcAiBlackboardField& InBlackboard)
{
	InBlackboard.PropertyComponent->SetInputAiIdle();

	if (InBlackboard.PropertyComponent->IsIdle())
	{
		InBlackboard.Flags.Clear(GfPcAiBlackboardFieldFlag_Follow);
	}
}
